/* exec.c - file ages, the time of day, and running commands (MAKE 2.0), reconstructed.
 * Code 1000:106A-1576, data 15B4:057E-0696. */
#include "make.h"

char cmdbuf[128];		/* 15B4:16FE */
int shell;			/* 15B4:177E */
char pathbuf[80];		/* 15B4:1780 */

static char *findpath(char *name);
static int exists(char *name);
static void strapp(unsigned max, char *dst, char *src);

long getage(char *name)
{
	struct ffblk ff;

	if (findfirst(name, &ff, 0) < 0)
		return 0;
	if (debug)
		print("age of %s is %x:%x\n", name, ff.ff_fdate, ff.ff_ftime);
	return ((long)ff.ff_fdate << 16) + ff.ff_ftime;
}

unsigned long curtime(void)
{
	struct ftime ft;
	struct date d;
	struct time t;

	getdate(&d);
	gettime(&t);
	ft.ft_tsec = t.ti_sec >> 1;
	ft.ft_min = t.ti_min;
	ft.ft_hour = t.ti_hour;
	ft.ft_day = d.da_day;
	ft.ft_month = d.da_mon;
	ft.ft_year = d.da_year - 1980;
	return *(unsigned long *)&ft;
}

int execute(char *prog, char *args)
{
	char *path;
	char *argv[3];
	int r;

	shell = 0;
	path = findpath(prog);
	if (shell) {
		path = getenv("COMSPEC");
		cmdbuf[0] = getswitchar();
		cmdbuf[1] = 'c';
		cmdbuf[2] = ' ';
		cmdbuf[3] = 0;
		strapp(128, cmdbuf, prog);
		strapp(128, cmdbuf, " ");
		strapp(128, cmdbuf, args);
		args = cmdbuf;
		if (debug)
			print("s = %s cmd = %s\n", path, args);
	}
	if (path == 0)
		fatal(unable_to_execute, prog);
	argv[0] = path;
	argv[1] = args;
	argv[2] = NULL;
	r = spawnve(0, path, argv, env);
	if (r == -1)
		fatal(unable_to_execute, prog);
	if ((r & 0xff00) == 0x100 || (r & 0xff00) == 0x200)
		_exit(1);
	return r;
}

static char *findpath(char *name)
{
	register char *q;
	register char *p;

	strcpy(pathbuf, name);
	if (exists(pathbuf))
		goto found;
	p = getenv("PATH");
	if (p != 0) {
		do {
			for (q = p; *q != 0 && *q != ';'; q++)
				;
			movmem(p, pathbuf, q - p);
			pathbuf[q - p] = 0;
			p = q + 1;
			q = pathbuf + strlen(pathbuf) - 1;
			if (q > pathbuf && *q != ':' && *q != '/' && *q != '\\')
				strapp(64, pathbuf, "\\");
			strapp(79, pathbuf, name);
			if (exists(pathbuf))
				goto found;
		} while (*p);
	}
	return 0;
found:
	return pathbuf;
}

static char *builtins[] = {
	"break", "cd", "chdir", "cls", "copy", "ctty", "date", "del", "dir", "echo", "erase", "md",
	"mkdir", "path", "prompt", "rem", "ren", "rename", "set", "time", "type", "ver", "verify", "vol"
};

static int cdecl cmpname(char *key, char **elem)
{
	return strcmp(key, *elem);
}

static int exists(char *name)
{
	char *p;

	for (p = name + strlen(name) - 1; p >= name && *p != '.'; p--)
		if (*p == '\\' || *p == '/')
			break;
	if (*p == '.')
		return _chmod(name, 0, 0) != -1;
	if (bsearch(name, builtins, 24, 4, cmpname)) {
		shell = 1;
		return 1;
	}
	p = name + strlen(name);
	strcpy(p, ".com");
	if (_chmod(name, 0, 0) != -1)
		return 1;
	strcpy(p, ".exe");
	if (_chmod(name, 0, 0) != -1)
		return 1;
	strcpy(p, ".bat");
	if (_chmod(name, 0, 0) != -1) {
		shell = 1;
		*p = 0;
		return 1;
	}
	*p = 0;
	return 0;
}

void env_defines(void)
{
	char **p;

	for (p = env; *p; p++)
		define_option(*p);
}

static void strapp(unsigned max, char *dst, char *src)
{
	if (strlen(dst) + strlen(src) >= max)
		fatal(args_too_long);
	strcat(dst, src);
}
