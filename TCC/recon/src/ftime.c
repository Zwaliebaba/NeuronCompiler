/* ftime.c - file time stamp for dependency records (TCC.EXE code segment 1eda).
 * Reconstructed from the binary; compiles with TCC 2.0 to the same code bytes. */

#include "tcc.h"

long get_file_timestamp(char *path)
{
    struct ffblk ff;

    if (findfirst(path, &ff, 0) == 0)
        return *(long *)&ff.ff_ftime;     /* ff_ftime, ff_fdate: DOS packed time and date */
    return 0;
}
