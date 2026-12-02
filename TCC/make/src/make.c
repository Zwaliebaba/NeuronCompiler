/* make.c - the make engine of MAKE.EXE: bring a target up to date (code 1000:31E2, data 15b4:0A24).
 * Reconstructed from the binary; compiles with TCC 2.0 (tcc -c -mc -p -O -Z -d) to the same bytes. */

#include "make.h"

static void near run(char *dep, Cmd *c, char *target);
static unsigned long near srctime(char *name, char *dir, Suffix *src);
static unsigned long near objtime(char *name);
static int near readrec(int fd, unsigned char *rec);

unsigned long make(Target *t)
{
    unsigned long tt;
    unsigned long newest;
    unsigned long x;
    Dep *d;
    Rule *r;

    if (debug)
        print("make(%s)\n", t->name);
    if (t->time != 0)
        return t->time;
    if (t->deps != 0) {
        newest = 0;
        for (d = t->deps; d != 0; d = d->next) {
            if (d->target == t)
                break;
            tt = make(d->target);
            if (tt > newest) {
                if (debug)
                    print("%s is newest\n", d->target->name);
                newest = tt;
            }
        }
    } else if (t->cmds != 0)
        newest = curtime();
    else
        newest = 0;
    if (t->cmds != 0) {
        tt = t->time != 0 ? t->time : getage(t->name);
        if (deps && newest <= tt && !strcmp(t->suffix->name, "obj")) {
            x = objtime(t->name);
            if (x > newest)
                newest = x;
        }
        if (newest > tt) {
            run(t->name, t->cmds, t->name);
            return t->time = curtime();
        }
        return t->time = tt;
    }
    if (t->suffix != 0) {
        for (r = t->suffix->rules; r != 0; r = r->next) {
            tt = srctime(t->name, t->dir, r->src);
            if (tt != 0) {
                if (tt > newest)
                    newest = tt;
                tt = t->time != 0 ? t->time : getage(t->name);
                if (debug)
                    print("aging %s %lx ? %lx\n", t->name, tt, newest);
                if (deps && newest <= tt && !strcmp(t->suffix->name, "obj")) {
                    x = objtime(t->name);
                    if (x > newest)
                        newest = x;
                }
                if (newest > tt) {
                    if (debug)
                        print("rebuilding %s\n", t->name);
                    run(Tokenbuf, r->cmds, t->name);
                    return t->time = curtime();
                }
                return t->time = tt;
            }
        }
    }
    tt = t->time != 0 ? t->time : getage(t->name);
    if (tt == 0) {
        if (t->deps != 0)
            return curtime();
        fatal(dont_know_how, t->name);
    }
    return t->time = tt;
}

static void near run(char *dep, Cmd *c, char *target)
{
    char *p;
    char *args;
    char *q;
    char *prog;
    char depbuf[80];
    int quiet;
    int cutoff;
    int rc;

    strcpy(depbuf, dep);
    do {
        expand_command(c->text, depbuf);
        if (noexec) {
            print("\t%s\n", Expbuf);
            continue;
        }
        for (p = Expbuf; *p == ' '; p++)
            ;
        quiet = silent;
        cutoff = 0;
        if (*p == '@') {
            p++;
            quiet = 1;
        }
        if (*p == '-') {
            p++;
            if (isdigit(*p))
                for (; isdigit(*p); p++)
                    cutoff = cutoff * 10 + *p - '0';
            else
                cutoff = 0x7fff;
            for (; *p == ' '; p++)
                ;
        }
        if (*p == '@') {
            p++;
            quiet = 1;
        }
        for (; *p == ' '; p++)
            ;
        prog = p;
        for (; *p != 0 && *p != ' '; p++)
            ;
        args = p;
        for (; *p == ' '; p++)
            ;
        if (!quiet)
            print("\t%s\n", Expbuf);
        for (q = p; *q != 0; q++)
            if (*q == '<' || *q == '>')
                fatal(no_redirection);
        *args = 0;
        if (strlen(p) > 127)
            fatal(args_too_long);
        rc = execute(prog, p);
        if (debug)
            print("exit code = %d cutoff = %d\n", rc, cutoff);
        if (rc < 0 || rc > cutoff) {
            unlink(target);
            print("\n** error %d ** deleting %s\n", rc, target);
            _exit(1);
        }
    } while ((c = c->next) != 0);
}

static unsigned long near srctime(char *name, char *dir, Suffix *src)
{
    char fname[9];
    char drive[3];
    char ddir[66];

    fnsplit(name, drive, ddir, fname, 0);
    if (*dir)
        fnmerge(Tokenbuf, "", dir, fname, ".");
    else
        fnmerge(Tokenbuf, drive, ddir, fname, ".");
    strcat(Tokenbuf, src->name);
    return getage(Tokenbuf);
}

static unsigned long near objtime(char *name)
{
    unsigned long t;
    unsigned char rec[128];
    char dep[80];
    int fd;
    int c;

    fd = _open(name, 0);
    if (fd < 0)
        return 0;
    c = readrec(fd, rec);
    if (c == 0x80)
        goto next;
    goto done;
    do {
        if (rec[4] == 0xe9) {
            if (rec[1] == 3)
                break;
            movmem(rec + 10, dep, rec[9]);
            dep[rec[9]] = 0;
            t = getage(dep);
            if (t != *(unsigned long *)(rec + 5)) {
                _close(fd);
                return -1;
            }
        }
next:   ;
    } while ((c = readrec(fd, rec)) == 0x88);
done:
    _close(fd);
    return 0;
}

static int near readrec(int fd, unsigned char *rec)
{
    int len;

    if (_read(fd, rec, 3) == 3 && (rec[0] == 0x80 || rec[0] == 0x88)) {
        len = *(int *)(rec + 1);
        if (len > 0x7d) {
            if (_read(fd, rec + 3, 0x7d) == 0x7d && lseek(fd, (long)(len - 0x7d), 1) >= 0)
                return rec[0];
        } else if (_read(fd, rec + 3, len) == len)
            goto ok;
    }
    return 0;
ok:
    return rec[0];
}

char *parse_options(int argc, char **argv)
{
    argc--;
    argv++;
    while (argc > 0 && **argv == '-') {
        option(*argv + 1);
        argv++;
        argc--;
    }
    return *argv;
}
