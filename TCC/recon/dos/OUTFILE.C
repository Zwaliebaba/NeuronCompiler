/* outfile.c - buffered output file for the -S/-c writers (TCC.EXE code segment 2c33).
 * Reconstructed from the binary; compiles with TCC 2.0 to the same code bytes. */

#include "tcc.h"

int out_handle = -1;                    /* 49A0 */

/* _BSS 3420:752C-752D, laid out by TCC in identifier-hash order */
char near *out_ptr;                      /* 752C */

int out_create(char *path)
{
    out_handle = _creat(path, 0);
    out_ptr = outblock;
    return out_handle;     /* -Z: AX still holds out_handle, so this emits nothing */
}

void out_putc(char c)
{
    *out_ptr++ = c;
    if (out_ptr >= (char near *)(outblock + OUT_BUF_SIZE)) {
        if (_write(out_handle, outblock, OUT_BUF_SIZE) != OUT_BUF_SIZE)
            fatal(7);
        out_ptr = outblock;
    }
}

void out_close(void)
{
    if (_write(out_handle, outblock, out_ptr - outblock) != out_ptr - outblock)
        fatal(7);
    _close(out_handle);
    out_handle = -1;
}

void out_abort(void)
{
    if (out_handle >= 0) {
        _close(out_handle);
        out_handle = -1;
        unlink(out_file_name);
    }
}
