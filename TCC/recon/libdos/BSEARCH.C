/* bsearch.c - bsearch (TCC.EXE private library, segment 3359) */

void *bsearch(void *key, void *base, int nelem, int width, int (*fcmp)(void *, void *))
{
	char *b;
	char *p;
	int c;
	int half;

	b = base;
	while (nelem > 0) {
		half = nelem >> 1;
		p = b + half * width;
		if ((c = (*fcmp)(key, p)) == 0)
			return p;
		if (c < 0)
			nelem = half;
		else {
			b = p + width;
			nelem = nelem - half - 1;
		}
	}
	return 0;
}
