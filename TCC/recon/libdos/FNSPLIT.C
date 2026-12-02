/* fnsplit.c - fnsplit, _stpcpy, fnmerge (TCC.EXE private library, segment 332e).
 * The same source as MAKE.EXE's older fnsplit.c, but CopyIt copies maxlen characters. */

#define WILDCARDS 0x01
#define EXTENSION 0x02
#define FILENAME  0x04
#define DIRECTORY 0x08
#define DRIVE     0x10

#define MAXPATH   80
#define MAXDRIVE  3
#define MAXDIR    66
#define MAXFILE   9
#define MAXEXT    5

char *strncpy(char *dest, char *src, int maxlen);
unsigned strlen(char *s);

static void near CopyIt(char *dst, char *src, int maxlen)
{
	if (dst) {
		strncpy(dst, src, maxlen);
		dst[maxlen] = 0;
	}
	*src = 0;
}

int fnsplit(char *path, char *drive, char *dir, char *name, char *ext)
{
	register int wrk;
	register int ret = 0;
	char *pB;
	char buf[MAXPATH + 2];

	if (drive)
		*drive = 0;
	if (dir)
		*dir = 0;
	if (name)
		*name = 0;
	if (ext)
		*ext = 0;

	pB = buf;
	while (*path == ' ')
		path++;
	if ((wrk = strlen(path)) > MAXPATH)
		wrk = MAXPATH;
	*pB++ = 0;
	strncpy(pB, path, wrk);
	*(pB += wrk) = 0;

	wrk = 0;
	for (;;) {
		switch (*--pB) {
		case '.':
			if (!wrk && !(ret & EXTENSION)) {
				ret |= EXTENSION;
				CopyIt(ext, pB, MAXEXT);
			}
			continue;
		case 0:
		case ':':
			if (wrk) {
				pB++;
				if (*pB)
					ret |= DIRECTORY;
				CopyIt(dir, pB, MAXDIR);
				pB--;
				break;
			}
		case '/':
		case '\\':
			if (!wrk) {
				wrk++;
				pB++;
				if (*pB)
					ret |= FILENAME;
				CopyIt(name, pB, MAXFILE);
				pB--;
				if (*pB == ':' || *pB == 0)
					break;
			}
			continue;
		case '*':
		case '?':
			if (!wrk)
				ret |= WILDCARDS;
			continue;
		default:
			continue;
		}
		break;
	}

	if (*pB == ':') {
		if (buf[1])
			ret |= DRIVE;
		CopyIt(drive, &buf[1], MAXDRIVE);
	}
	return ret;
}

char *_stpcpy(char *dest, char *src)
{
	while ((*dest = *src++) != 0)
		dest++;
	return dest;
}

void fnmerge(char *path, char *drive, char *dir, char *name, char *ext)
{
	if (drive && *drive) {
		*path++ = *drive++;
		*path++ = ':';
	}
	if (dir && *dir) {
		path = _stpcpy(path, dir);
		if (*(path - 1) != '\\' && *(path - 1) != '/')
			*path++ = '\\';
	}
	if (name)
		path = _stpcpy(path, name);
	if (ext)
		path = _stpcpy(path, ext);
	*path = 0;
}
