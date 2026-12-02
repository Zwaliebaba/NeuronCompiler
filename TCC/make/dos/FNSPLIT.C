#include "make.h"

static void CopyIt(char *dst, char *src, unsigned maxlen)
{
	if (dst) {
		strncpy(dst, src, maxlen - 1);
		dst[maxlen - 1] = 0;
	}
	*src = 0;
}

int cdecl fnsplit(char *path, char *drive, char *dir, char *name, char *ext)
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

void cdecl fnmerge(char *path, char *drive, char *dir, char *name, char *ext)
{
	if (drive && *drive) {
		*path++ = *drive++;
		*path++ = ':';
	}
	if (dir && *dir) {
		path = stpcpy(path, dir);
		if (*(path - 1) != '\\' && *(path - 1) != '/')
			*path++ = '\\';
	}
	if (name)
		path = stpcpy(path, name);
	if (ext)
		path = stpcpy(path, ext);
	*path = 0;
}
