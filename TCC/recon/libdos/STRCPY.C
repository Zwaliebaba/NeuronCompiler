/* strcpy.c - strcpy, strncpy (TCC.EXE private library, 33D0:0004). Pascal. */
void movmem(void *src, void *dest, unsigned length);
void *setmem(void *dest, unsigned length, int value);
unsigned strlen(char *s);

char *strcpy(char *dest, char *src)
{
    movmem(src, dest, strlen(src) + 1);
    return dest;
}

char *strncpy(char *dest, char *src, int maxlen)
{
    int len;

    len = strlen(src);
    if (len > maxlen)
        len = maxlen;
    movmem(src, dest, len);
    if (len < maxlen)
        setmem(dest + len, maxlen - len, 0);
    return dest;
}
