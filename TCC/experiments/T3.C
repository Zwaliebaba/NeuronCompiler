#include "hdr.h"
int y = 3;
#define y (y + 1)
#define sq(a) ((a) * (a))
char d[] = __DATE__;
char t[] = __TIME__;
char f[] = __FILE__;
int l = __LINE__;
int self(void) { return y; }
int v = FROM_HDR + sq(3);
#line 100 "other.c"
int l2 = __LINE__;
#if defined(__SMALL__) && __TURBOC__ >= 0x200
int small = 1;
#endif
#ifdef __HUGE__
int is_huge = 1;
#endif
int far *fp;
char *s1 = "same", *s2 = "same";
