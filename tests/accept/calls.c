/* calls.c — compiled by ncc: calls between ncc and cl.exe code in both directions, stack arguments,
 * values kept across calls in callee-saved registers and spill slots, narrow and void results, and frames
 * that the system unwinder walks (Design/07, Design/09). calls_driver.c checks every result. */
int Ext(int v);
long long Wide10(int a, int b, int c, int d, int e, int f, int g, int h, int i, long long j);
short Narrow(int v);
unsigned char NarrowU(int v);
void Note(int v);
int Probe(int a);

static int Twice(int v);

int CallTwice(int v)
{
  return Twice(v) + Twice(v + 1);
}

static int Twice(int v)
{
  return v + v;
}

long long CallWide(int a, long long j)
{
  return Wide10(a, a + 1, a + 2, a + 3, a + 4, a + 5, a + 6, a + 7, a + 8, j) + 1;
}

long long NccWide(int a, int b, int c, int d, int e, int f, int g, int h, int i, long long j)
{
  return a + 2 * b + 3 * c + 4 * d + 5 * e + 6 * f + 7 * g + 8 * h + 9 * i + 10 * j;
}

long long NccWideRelay(int a, int b, int c, int d, int e, int f, int g, int h, int i, long long j)
{
  return Wide10(i, h, g, f, e, d, c, b, a, j - 1);
}

int KeepAcross(int a, int b, int c)
{
  int x = Ext(a);
  int y = Ext(b);
  return x * c + y * a + b;
}

int SpillAcross(int a)
{
  int t0 = a + 1;
  int t1 = a + 2;
  int t2 = a + 3;
  int t3 = a + 4;
  int t4 = a + 5;
  int t5 = a + 6;
  int t6 = a + 7;
  int t7 = a + 8;
  int t8 = a + 9;
  int t9 = a + 10;
  int t10 = a + 11;
  int t11 = a + 12;
  int t12 = a + 13;
  int t13 = a + 14;
  int t14 = a + 15;
  int t15 = a + 16;
  int r = Ext(a);
  return r + t0 + t1 + t2 + t3 + t4 + t5 + t6 + t7 + t8 + t9 + t10 + t11 + t12 + t13 + t14 + t15;
}

int SpillLeaf(int a)
{
  int t0 = a + 1;
  int t1 = a + 2;
  int t2 = a + 3;
  int t3 = a + 4;
  int t4 = a + 5;
  int t5 = a + 6;
  int t6 = a + 7;
  int t7 = a + 8;
  int t8 = a + 9;
  int t9 = a + 10;
  int t10 = a + 11;
  int t11 = a + 12;
  int t12 = a + 13;
  int t13 = a + 14;
  int t14 = a + 15;
  int t15 = a + 16;
  int t16 = a + 17;
  int t17 = a + 18;
  int t18 = a + 19;
  int t19 = a + 20;
  int t20 = a + 21;
  int t21 = a + 22;
  int t22 = a + 23;
  int t23 = a + 24;
  int t24 = a + 25;
  int t25 = a + 26;
  int t26 = a + 27;
  int t27 = a + 28;
  int t28 = a + 29;
  int t29 = a + 30;
  return t0 + t1 + t2 + t3 + t4 + t5 + t6 + t7 + t8 + t9 + t10 + t11 + t12 + t13 + t14 + t15 + t16 + t17 + t18 + t19 + t20 + t21 + t22 +
         t23 + t24 + t25 + t26 + t27 + t28 + t29;
}

int UseNarrow(int v)
{
  return Narrow(v) + NarrowU(v);
}

short NccNarrow(int v)
{
  return v;
}

unsigned char NccNarrowU(int v)
{
  return v;
}

int NoteTwice(int a)
{
  Note(a);
  Note(a + 1);
  return a;
}

void NccVoid(int a)
{
  Note(a * 3);
}

int ProbeInner(int a)
{
  return Probe(a) + 1;
}

int ProbeOuter(int a)
{
  return ProbeInner(a + 1) + a;
}
