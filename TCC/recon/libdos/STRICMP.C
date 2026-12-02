/* stricmp.c - (TCC.EXE private library, 33D8:0003). Pascal. */
int tolower(int ch);

int stricmp(char *s1, char *s2)
{
    char c1;
    char c2;

    while (*s1) {
        c1 = tolower(*s1);
        c2 = tolower(*s2);
        if (c1 < c2)
            return -1;
        if (c1 > c2)
            return 1;
        s1++;
        s2++;
    }
    if (*s2 > 0)
        return -1;
    if (*s2 < 0)
        return 1;
    return 0;
}
