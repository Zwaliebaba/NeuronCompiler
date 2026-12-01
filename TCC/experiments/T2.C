struct bf { int a:3; int b:5; int c:8; int d; } s = { 1, 2, 3, 0x1234 };
struct pad { char c; int i; } p = { 'x', 7 };
int g;
static int sv = 5;
char *str = "hello";
char *str2 = "hello";
int f(int x) { static int k; static int m = 9; k++; if (x) return m + k; return; }
int loop(int n) { int i, t = 0; for (i = 0; i < n; i++) t += i; return t; }
long lmul(long a, long b) { return a * b; }
double fd(double x) { return x * 2.0; }
int sw(int x) { switch (x) { case 1: return 10; case 2: return 20; case 3: return 30; case 4: return 40; default: return 0; } }
int sw2(int x) { switch (x) { case 1: return 10; case 100: return 20; case 1000: return 30; } return 0; }
void __cli__(void);
void regs(void) { _AX = 1; __cli__(); }
int far fcall(int a) { return a; }
int pascal pfun(int a, int b) { return a - b; }
void interrupt isr(void) { g++; }
int callboth(void) { return fcall(1) + pfun(2, 3); }
