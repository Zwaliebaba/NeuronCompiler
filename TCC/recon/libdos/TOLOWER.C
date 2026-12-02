/* tolower.c - tolower, toupper (TCC.EXE private library, 33E0:0009). Pascal. */
extern char cdecl _ctype[];

int tolower(int ch)
{
    return (_ctype[(unsigned char)ch + 1] & 4) ? (unsigned char)ch + ('a' - 'A') : (unsigned char)ch;
}

int toupper(int ch)
{
    return (_ctype[(unsigned char)ch + 1] & 8) ? (unsigned char)ch - ('a' - 'A') : (unsigned char)ch;
}
