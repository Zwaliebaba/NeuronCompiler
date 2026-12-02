/* unlink.c - (TCC.EXE private library, 33E5:0001). Pascal. */
int bdosptr(int dosfun, void *argument, unsigned dosal);

int unlink(char *path)
{
    int r;

    r = bdosptr(0x41, path, 0);
    if (r != -1)
        r = 0;
    return r;
}
