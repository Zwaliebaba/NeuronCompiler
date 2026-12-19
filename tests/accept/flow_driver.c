/* flow_driver.c — compiled by cl.exe: calls the ncc-compiled functions of flow.c and compares each
 * result, and the sequence of calls each makes to Tick and Note, with a cl.exe copy of the same function
 * (Design/14). */
#include <stdio.h>

int Tick(int v);
void Note(int v);
int SumTo(int n);
int Collatz(unsigned n);
unsigned Gcd(unsigned a, unsigned b);
long long Fib(int n);
int Swaps(int a, int b, int n);
int Classify(int v);
int NoDefault(unsigned v);
int GotoCount(int n);
int AndOr(int a, int b);
int Pick(int a);
void Announce(int a);
int Digits(unsigned v);
int CountPrimes(int n);
long long Power(long long base, int e);
int FirstSquareAbove(int x);
int CallLoop(int n);
int Compare64(long long a, long long b);
int UnsignedOrder(unsigned a, unsigned b);
int StateMachine(int n);
int Pressure(int n);

enum
{
  LOG_CAPACITY = 64
};

static int g_log[LOG_CAPACITY];
static int g_logCount;
static int g_failures;

/* Records every call, so that a side effect evaluated when it should not be, or skipped, is seen. */
int Tick(int v)
{
  if (g_logCount < LOG_CAPACITY)
  {
    g_log[g_logCount] = v;
  }
  g_logCount++;
  return v * 3 + 1;
}

void Note(int v)
{
  if (g_logCount < LOG_CAPACITY)
  {
    g_log[g_logCount] = -1000000 - v;
  }
  g_logCount++;
}

static int RefSumTo(int n)
{
  int s = 0;
  for (int i = 1; i <= n; i++)
  {
    s += i;
  }
  return s;
}

static int RefCollatz(unsigned n)
{
  int steps = 0;
  while (n > 1u && steps < 1000)
  {
    if (n % 2u == 0)
      n /= 2u;
    else
      n = 3u * n + 1u;
    steps++;
  }
  return steps;
}

static unsigned RefGcd(unsigned a, unsigned b)
{
  while (b != 0)
  {
    unsigned t = a % b;
    a = b;
    b = t;
  }
  return a;
}

static long long RefFib(int n)
{
  long long a = 0;
  long long b = 1;
  while (n > 0)
  {
    long long next = a + b;
    a = b;
    b = next;
    n--;
  }
  return a;
}

static int RefSwaps(int a, int b, int n)
{
  do
  {
    int t = a;
    a = b;
    b = t;
  } while (--n > 0);
  return a * 10 + b;
}

static int RefClassify(int v)
{
  int r = 0;
  switch (v)
  {
  case 0:
    r = 100;
    break;
  case 1:
  case 2:
    r = 200 + v;
    break;
  case 7:
    r = 7;
  case 8:
    r += 80;
    break;
  case -3:
    return -3;
  default:
    r = v * 2;
  }
  return r;
}

static int RefNoDefault(unsigned v)
{
  int r = 5;
  switch (v & 3u)
  {
  case 1u:
    r = 11;
    break;
  case 3u:
    r = 33;
  }
  return r;
}

static int RefGotoCount(int n)
{
  int i = 0;
  int s = 0;
again:
  if (i >= n)
    goto done;
  s += i * i;
  i++;
  goto again;
done:
  return s;
}

static int RefAndOr(int a, int b)
{
  int x = a && Tick(b);
  int y = a || Tick(b + 1);
  int z = !(a > 2 && Tick(a) > 7) || (b < 0 && Tick(-b));
  return x + 2 * y + 4 * z;
}

static int RefPick(int a)
{
  return a > 0 ? Tick(a) : -Tick(-a);
}

static void RefAnnounce(int a)
{
  a % 2 == 0 ? Note(a) : Note(-a);
  if (a > 5)
    Note(a * 100);
}

static int RefDigits(unsigned v)
{
  int count = 0;
  do
  {
    v /= 10u;
    count++;
  } while (v != 0);
  return count;
}

static int RefCountPrimes(int n)
{
  int count = 0;
  for (int i = 2; i <= n; i++)
  {
    int prime = 1;
    for (int d = 2; d * d <= i; d++)
    {
      if (i % d != 0)
        continue;
      prime = 0;
      break;
    }
    if (!prime)
      continue;
    count++;
  }
  return count;
}

static long long RefPower(long long base, int e)
{
  long long result = 1;
  while (e > 0)
  {
    if (e & 1)
      result *= base;
    base *= base;
    e >>= 1;
  }
  return result;
}

static int RefFirstSquareAbove(int x)
{
  int k = 0;
  for (;;)
  {
    if (k * k > x)
      break;
    k++;
  }
  return k;
}

static int RefCallLoop(int n)
{
  int s = 0;
  for (int i = 0; i < n; i++)
    s += Tick(i) - i;
  return s;
}

static int RefCompare64(long long a, long long b)
{
  if (a < b)
    return -1;
  if (a > b)
    return 1;
  return 0;
}

static int RefUnsignedOrder(unsigned a, unsigned b)
{
  int r = 0;
  if (a < b)
    r |= 1;
  if (a <= b)
    r |= 2;
  if (a > b)
    r |= 4;
  if (a >= b)
    r |= 8;
  if (a == b)
    r |= 16;
  if (a != b)
    r |= 32;
  if (!a)
    r |= 64;
  return r;
}

static int RefStateMachine(int n)
{
  int state = 0;
  int out = 0;
  for (int i = 0; i < n; i++)
  {
    switch (state)
    {
    case 0:
      state = i % 3 == 0 ? 1 : 2;
      continue;
    case 1:
      out += i;
      state = 2;
      break;
    default:
      if (i > 20)
        return out * 1000 + i;
      state = 0;
      out -= 1;
      break;
    }
    out *= 2;
  }
  return out;
}

static int RefPressure(int n)
{
  int a = 1;
  int b = 2;
  int c = 3;
  int d = 4;
  int e = 5;
  int f = 6;
  int g = 7;
  int h = 8;
  int i = 9;
  int j = 10;
  int k = 11;
  int l = 12;
  int m = 13;
  int o = 14;
  int p = 15;
  int q = 16;
  int r = 17;
  int s = 18;
  int t = 19;
  int u = 20;
  int v = 21;
  int w = 22;
  int x = 23;
  int y = 24;
  int z = 25;
  int aa = 26;
  int bb = 27;
  int cc = 28;
  int dd = 29;
  int ee = 30;
  while (n-- > 0)
  {
    a += b;
    b ^= c;
    c += d;
    d -= e;
    e += f;
    f ^= g;
    g += h;
    h -= i;
    i += j;
    j ^= k;
    k += l;
    l -= m;
    m += o;
    o ^= p;
    p += q;
    q -= r;
    r += s;
    s ^= t;
    t += u;
    u -= v;
    v += w;
    w ^= x;
    x += y;
    y -= z;
    z += aa;
    aa ^= bb;
    bb += cc;
    cc -= dd;
    dd += ee;
    ee ^= a;
    if (Tick(n) < 0)
      break;
  }
  return a + b + c + d + e + f + g + h + i + j + k + l + m + o + p + q + r + s + t + u + v + w + x + y + z + aa + bb + cc + dd + ee;
}

typedef struct Trace
{
  long long result;
  int count;
  int log[LOG_CAPACITY];
} Trace;

static void Begin(void)
{
  g_logCount = 0;
}

static void End(Trace* _trace, long long _result)
{
  _trace->result = _result;
  _trace->count = g_logCount;
  for (int i = 0; i < LOG_CAPACITY; i++)
  {
    _trace->log[i] = i < g_logCount ? g_log[i] : 0;
  }
}

static void Compare(const char* _name, long long _input, const Trace* _got, const Trace* _expected)
{
  int same = _got->result == _expected->result && _got->count == _expected->count;
  for (int i = 0; same && i < LOG_CAPACITY; i++)
  {
    same = _got->log[i] == _expected->log[i];
  }
  if (!same)
  {
    printf("%s(%lld): got %lld after %d calls, expected %lld after %d calls\n", _name, _input, _got->result, _got->count, _expected->result,
           _expected->count);
    g_failures++;
  }
}

/* Runs the ncc function and its reference with the same arguments and compares result and calls. */
#define CHECK(name, ...)                               \
  do                                                   \
  {                                                    \
    Trace got;                                         \
    Trace expected;                                    \
    Begin();                                           \
    End(&got, (long long)name(__VA_ARGS__));           \
    Begin();                                           \
    End(&expected, (long long)Ref##name(__VA_ARGS__)); \
    Compare(#name, (long long)input, &got, &expected); \
  } while (0)

#define CHECK_VOID(name, ...)                          \
  do                                                   \
  {                                                    \
    Trace got;                                         \
    Trace expected;                                    \
    Begin();                                           \
    name(__VA_ARGS__);                                 \
    End(&got, 0);                                      \
    Begin();                                           \
    Ref##name(__VA_ARGS__);                            \
    End(&expected, 0);                                 \
    Compare(#name, (long long)input, &got, &expected); \
  } while (0)

static const int INPUTS[] = {0, 1, 2, 3, 5, 7, 8, -1, -3, -7, 10, 13, 27, 31, 97, 100, 1000, -1000, 65535, 2147483647};

int main(void)
{
  int count = (int)(sizeof INPUTS / sizeof INPUTS[0]);
  for (int n = 0; n < count; n++)
  {
    int input = INPUTS[n];
    int other = INPUTS[(n * 7 + 3) % count];
    int small = input % 40;
    CHECK(SumTo, small);
    CHECK(Collatz, (unsigned)input);
    CHECK(Gcd, (unsigned)input, (unsigned)other);
    CHECK(Fib, small + 50);
    CHECK(Swaps, small, other % 10, n % 5);
    CHECK(Classify, small - 4);
    CHECK(Classify, input);
    CHECK(NoDefault, (unsigned)input);
    CHECK(GotoCount, small);
    CHECK(AndOr, small - 2, other % 9);
    CHECK(AndOr, 0, other % 9);
    CHECK(Pick, small - 20);
    CHECK_VOID(Announce, small);
    CHECK(Digits, (unsigned)input);
    CHECK(CountPrimes, small * 3);
    CHECK(Power, (long long)(small - 20), n % 10); /* |base| < 60, so base^9 fits */
    CHECK(FirstSquareAbove, input < 0 ? -input % 10000 : input % 10000);
    CHECK(CallLoop, small);
    CHECK(Compare64, (long long)input * 3000000000LL, (long long)other * 3000000000LL);
    CHECK(UnsignedOrder, (unsigned)input, (unsigned)other);
    CHECK(UnsignedOrder, (unsigned)input, (unsigned)input);
    CHECK(StateMachine, small);
    CHECK(Pressure, n % 7);
  }
  if (g_failures == 0)
  {
    printf("flow: all checks passed\n");
  }
  return g_failures == 0 ? 0 : 1;
}
