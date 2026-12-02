/* searchp.c - searchpath (TCC.EXE private library, segment 33a7) */

char *getenv(char *name);
void movmem(void *src, void *dest, unsigned length);
unsigned strlen(char *s);
char *strcat(char *dest, char *src);
char *strcpy(char *dest, char *src);
int cdecl _chmod(char *path, int func, ...);

static char buf[128];

char *searchpath(char *file)
{
	register char *p;
	register char *env;

	if (_chmod(file, 0) != -1)
		goto found;
	env = getenv("PATH");
	if (env == 0)
		return 0;
	do {
		p = env;
		while (*p != 0 && *p != ';')
			p++;
		movmem(env, buf, p - env);
		buf[p - env] = 0;
		env = p + 1;
		p = buf + strlen(buf) - 1;
		if (p > buf && *p != ':' && *p != '/' && *p != '\\')
			strcat(buf, "/");
		strcat(buf, file);
		if (_chmod(buf, 0) != -1)
			return buf;
	} while (*env != 0);
	return 0;
found:
	strcpy(buf, file);
	return buf;
}
