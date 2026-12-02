/* atol.c - atol, atoi (TCC.EXE private library, segment 331b) */

long atol(char *s)
{
	long n;
	register int neg;

	while (*s == ' ' || *s == '\t')
		s++;
	if (*s == '-') {
		neg = 1;
		s++;
	}
	else
		neg = 0;
	n = 0;
	while (*s >= '0' && *s <= '9') {
		n = n * 10 + *s - '0';
		s++;
	}
	if (neg)
		n = -n;
	return n;
}

int atoi(char *s)
{
	return (int)atol(s);
}
