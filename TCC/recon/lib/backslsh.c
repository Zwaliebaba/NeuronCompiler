/* backslsh.c - path_add_backslash (TCC.EXE private library, segment 3326) */

char *strupr(char *s);
unsigned strlen(char *s);

void path_add_backslash(char *path)
{
	char *p;
	int len;

	strupr(path);
	len = strlen(path);
	p = path + len - 1;
	if (len > 0 && *p != '\\' && *p != '/' && *p != ':') {
		*++p = '\\';
		*++p = 0;
	}
}
