/* getenv.c - getenv (TCC.EXE private library, segment 3375) */

#define MK_FP(seg,ofs)	((void far *)(((unsigned long)(seg) << 16) | (unsigned)(ofs)))

extern unsigned cdecl _envseg;

static char buf[128];

char *getenv(char *name)
{
	char *e;
	char *n;
	register char near *d;

	e = MK_FP(_envseg, 0);
	while (*e) {
		n = name;
		while (*n == *e) {
			n++;
			e++;
		}
		if (*n == 0 && *e == '=') {
			e++;
			d = buf;
			while (*e) {
				*d = *e;
				e++;
				d++;
			}
			*d = 0;
			return buf;
		}
		while (*e)
			e++;
		e++;
	}
	return 0;
}
