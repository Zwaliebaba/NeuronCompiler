/* ops_driver.c — compiled by cl.exe: calls the ncc-compiled functions of ops.c and compares each
 * result with a reference copy of the same function compiled by cl.exe (compiler_prompt.md). */
#include <stdio.h>

unsigned Scramble(unsigned seed, unsigned salt, unsigned pepper);
int Polynomial(int x, int c0, int c1, int c2);
long long Widen(int a, unsigned b, long long c);
unsigned long long Rotate(unsigned long long v, unsigned n);
int Classify(int a, int b);
int Clamp(int v, int lo, int hi);
int DivMod(int a, int b);
unsigned UDivMod(unsigned a, unsigned b);
short Narrow(int v);
unsigned char Byte(unsigned v, int shift);
signed char SignedByte(signed char a, signed char b);
int Many(int a, int b, int c, int d, int e, int f, int g, int h, int i, long long j, int k);
int Logic(int a, int b, int c);
long long Mixed(long long a, unsigned short s, signed char c, _Bool flag);
int Shifts(int a, unsigned b, int n);
unsigned Counter(unsigned x);
int Comma(int a, int b);
unsigned long long BigConst(unsigned long long x);
int Negatives(int a);
unsigned long long Unsigned64(unsigned long long a, unsigned long long b);
int Truth(long long a, unsigned char b);

static unsigned RefScramble(unsigned seed, unsigned salt, unsigned pepper)
{
  return seed * 2654435761u + (salt ^ pepper) - (pepper >> 3);
}

static int RefPolynomial(int x, int c0, int c1, int c2)
{
  int acc = c2;
  acc = acc * x + c1;
  acc = acc * x + c0;
  return acc;
}

static long long RefWiden(int a, unsigned b, long long c)
{
  return a * c + b;
}

static unsigned long long RefRotate(unsigned long long v, unsigned n)
{
  return v << (n & 63u) | v >> ((64u - n) & 63u);
}

static int RefClassify(int a, int b)
{
  return (a < b) + (a == b) * 2 + (a > b) * 4 + ((unsigned)a < (unsigned)b) * 8 + (a <= b) * 16 + (a >= b) * 32 + (a != b) * 64;
}

static int RefClamp(int v, int lo, int hi)
{
  int t = v < lo ? lo : v;
  return t > hi ? hi : t;
}

static int RefDivMod(int a, int b)
{
  return a / b * 1000 + a % b;
}

static unsigned RefUDivMod(unsigned a, unsigned b)
{
  return a / b + a % b * 7u;
}

static short RefNarrow(int v)
{
  return v;
}

static unsigned char RefByte(unsigned v, int shift)
{
  return v >> shift;
}

static signed char RefSignedByte(signed char a, signed char b)
{
  return a + b;
}

static int RefMany(int a, int b, int c, int d, int e, int f, int g, int h, int i, long long j, int k)
{
  return a - b + c - d + e - f + g - h + i * 3 - (int)(j >> 33) + k;
}

static int RefLogic(int a, int b, int c)
{
  return a && b || !c;
}

static long long RefMixed(long long a, unsigned short s, signed char c, _Bool flag)
{
  a += s;
  a -= c;
  a ^= flag ? 0x5A5A : 0;
  return a;
}

static int RefShifts(int a, unsigned b, int n)
{
  return (a >> n) + (int)(b >> n) + (int)((unsigned)a << 2);
}

static unsigned RefCounter(unsigned x)
{
  unsigned y = x++;
  ++x;
  x += y--;
  return x * y;
}

static int RefComma(int a, int b)
{
  return (a += 3, b -= a, a * b);
}

static unsigned long long RefBigConst(unsigned long long x)
{
  return x * 0x9E3779B97F4A7C15ull ^ 0xFFFF0000FFFF0000ull;
}

static int RefNegatives(int a)
{
  return a * -3 + -100000 - ~a;
}

static unsigned long long RefUnsigned64(unsigned long long a, unsigned long long b)
{
  return a / (b | 1u) + a % (b | 1u) + (a > b) - (a < 77u);
}

static int RefTruth(long long a, unsigned char b)
{
  _Bool x = a;
  _Bool y = b;
  return x * 2 + y + !a;
}

static int g_failures;

static void Check(const char* _name, unsigned long long _got, unsigned long long _expected, long long _input)
{
  if (_got != _expected)
  {
    printf("%s(%lld): got 0x%llx, expected 0x%llx\n", _name, _input, _got, _expected);
    g_failures++;
  }
}

#define CHECK(name, ...) Check(#name, (unsigned long long)name(__VA_ARGS__), (unsigned long long)Ref##name(__VA_ARGS__), (long long)i)

static const int SMALL[] = {0, 1, -1, 2, -2, 3, 7, -7, 10, 99, -100, 1000, -12345, 32767, -32768, 46340};
static const unsigned WIDE[] = {0u,      1u,      2u,      3u,          0x7fu,       0x80u,       0xffu,       0x100u,
                                0x7fffu, 0x8000u, 0xffffu, 0x12345678u, 0x7fffffffu, 0x80000000u, 0xfffffffeu, 0xffffffffu};
static const long long LARGE[] = {0,
                                  1,
                                  -1,
                                  0x7fffffffLL,
                                  -0x80000000LL,
                                  0x123456789abLL,
                                  -0x123456789abLL,
                                  0x7fffffffffffffffLL,
                                  -0x7fffffffffffffffLL - 1,
                                  0x5555555555555555LL,
                                  42,
                                  -42,
                                  1LL << 40,
                                  -(1LL << 40),
                                  0x100000000LL,
                                  77};

int main(void)
{
  enum
  {
    N = 16
  };
  for (int i = 0; i < N; i++)
  {
    int s = SMALL[i];
    int t = SMALL[(i * 7 + 3) % N];
    int u = SMALL[(i * 5 + 1) % N];
    unsigned w = WIDE[i];
    unsigned x = WIDE[(i * 3 + 5) % N];
    unsigned z = WIDE[(i * 11 + 2) % N];
    long long l = LARGE[i];
    long long m = LARGE[(i * 9 + 4) % N];
    CHECK(Scramble, w, x, z);
    CHECK(Polynomial, s % 50, t, u, s % 13);
    CHECK(Widen, s, w, m % 1000000000LL);
    CHECK(Rotate, (unsigned long long)l, x);
    CHECK(Classify, s, t);
    CHECK(Classify, s, s);
    CHECK(Clamp, s, -100, 1000);
    CHECK(Clamp, t, u < s ? u : s, u < s ? s : u);
    if (t != 0)
    {
      CHECK(DivMod, s, t);
    }
    CHECK(UDivMod, w, x | 1u);
    CHECK(Narrow, (int)w);
    CHECK(Byte, w, i % 32);
    CHECK(SignedByte, (signed char)(s / 4), (signed char)(t / 4));
    CHECK(Many, s, t, u, s, t, u, s, t, u, l, t);
    CHECK(Logic, s, t, u);
    CHECK(Logic, 0, t, 0);
    CHECK(Mixed, m / 4, (unsigned short)w, (signed char)x, (_Bool)(i & 1));
    CHECK(Shifts, s, w, i % 32);
    CHECK(Counter, w);
    CHECK(Comma, s % 1000, t % 1000);
    CHECK(BigConst, (unsigned long long)l);
    CHECK(Negatives, s);
    CHECK(Unsigned64, (unsigned long long)l, (unsigned long long)m);
    CHECK(Truth, l, (unsigned char)w);
  }
  printf("ops: %d failures\n", g_failures);
  return g_failures != 0;
}
