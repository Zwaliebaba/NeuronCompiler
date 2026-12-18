/* ops.c — compiled by ncc; ops_driver.c, compiled by cl.exe, checks each function against a copy of
 * itself on many inputs. Names, constants and shapes vary so that no case can be special-cased
 * (compiler_prompt.md). Inputs avoid signed overflow and division by zero. */

unsigned Scramble(unsigned seed, unsigned salt, unsigned pepper)
{
  return seed * 2654435761u + (salt ^ pepper) - (pepper >> 3);
}

int Polynomial(int x, int c0, int c1, int c2)
{
  int acc = c2;
  acc = acc * x + c1;
  acc = acc * x + c0;
  return acc;
}

long long Widen(int a, unsigned b, long long c)
{
  return a * c + b;
}

unsigned long long Rotate(unsigned long long v, unsigned n)
{
  return v << (n & 63u) | v >> ((64u - n) & 63u);
}

int Classify(int a, int b)
{
  return (a < b) + (a == b) * 2 + (a > b) * 4 + ((unsigned)a < (unsigned)b) * 8 + (a <= b) * 16 + (a >= b) * 32 + (a != b) * 64;
}

int Clamp(int v, int lo, int hi)
{
  int t = v < lo ? lo : v;
  return t > hi ? hi : t;
}

int DivMod(int a, int b)
{
  return a / b * 1000 + a % b;
}

unsigned UDivMod(unsigned a, unsigned b)
{
  return a / b + a % b * 7u;
}

short Narrow(int v)
{
  return v;
}

unsigned char Byte(unsigned v, int shift)
{
  return v >> shift;
}

signed char SignedByte(signed char a, signed char b)
{
  return a + b;
}

int Many(int a, int b, int c, int d, int e, int f, int g, int h, int i, long long j, int k)
{
  return a - b + c - d + e - f + g - h + i * 3 - (int)(j >> 33) + k;
}

int Logic(int a, int b, int c)
{
  return a && b || !c;
}

long long Mixed(long long a, unsigned short s, signed char c, _Bool flag)
{
  a += s;
  a -= c;
  a ^= flag ? 0x5A5A : 0;
  return a;
}

int Shifts(int a, unsigned b, int n)
{
  return (a >> n) + (int)(b >> n) + (int)((unsigned)a << 2);
}

unsigned Counter(unsigned x)
{
  unsigned y = x++;
  ++x;
  x += y--;
  return x * y;
}

int Comma(int a, int b)
{
  return (a += 3, b -= a, a * b);
}

unsigned long long BigConst(unsigned long long x)
{
  return x * 0x9E3779B97F4A7C15ull ^ 0xFFFF0000FFFF0000ull;
}

int Negatives(int a)
{
  return a * -3 + -100000 - ~a;
}

unsigned long long Unsigned64(unsigned long long a, unsigned long long b)
{
  return a / (b | 1u) + a % (b | 1u) + (a > b) - (a < 77u);
}

int Truth(long long a, unsigned char b)
{
  _Bool x = a;
  _Bool y = b;
  return x * 2 + y + !a;
}
