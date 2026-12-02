/* strcat.c - strcat, strncat (TCC.EXE private library, 33BC:000C). Pascal. */
void movmem(void *src, void *dest, unsigned length);
unsigned strlen(char *s);

char *strcat(char *dest, char *src)
{
    movmem(src, dest + strlen(dest), strlen(src) + 1);
    return dest;
}

char *strncat(char *dest, char *src, int maxlen)
{
    int dlen;
    int slen;

    dlen = strlen(dest);
    slen = strlen(src);
    if (slen > maxlen)
        slen = maxlen;
    movmem(src, dest + dlen, slen);
    dest[dlen + slen] = 0;
    return dest;
}
