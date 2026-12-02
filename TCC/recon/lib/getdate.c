/* getdate.c - getdate, gettime (TCC.EXE private library, segment 3372) */

struct date { int da_year; char da_day; char da_mon; };
struct time { unsigned char ti_min, ti_hour, ti_hund, ti_sec; };

void cdecl __int__(int interruptnum);
#define geninterrupt(i) __int__(i)

void getdate(struct date *datep)
{
	_AH = 0x2a;
	geninterrupt(0x21);
	((int *)datep)[0] = _CX;
	((int *)datep)[1] = _DX;
}

void gettime(struct time *timep)
{
	_AH = 0x2c;
	geninterrupt(0x21);
	((int *)timep)[0] = _CX;
	((int *)timep)[1] = _DX;
}
