/* flow.c — compiled by ncc: loops, switch, goto, break and continue, short-circuit operators and ?:
 * whose operands have side effects, phis that swap, and enough live values in a loop with a call that
 * some are spilled (Design/05 §4, Design/06 §3–§4). flow_driver.c compares every result, and the calls
 * made to Tick and Note, with a cl.exe copy of the same function. */
int Tick(int v);
void Note(int v);

int SumTo(int n)
{
  int s = 0;
  for (int i = 1; i <= n; i++)
  {
    s += i;
  }
  return s;
}

int Collatz(unsigned n)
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

unsigned Gcd(unsigned a, unsigned b)
{
  while (b != 0)
  {
    unsigned t = a % b;
    a = b;
    b = t;
  }
  return a;
}

long long Fib(int n)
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

int Swaps(int a, int b, int n)
{
  do
  {
    int t = a;
    a = b;
    b = t;
  } while (--n > 0);
  return a * 10 + b;
}

int Classify(int v)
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

int NoDefault(unsigned v)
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

int GotoCount(int n)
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

int AndOr(int a, int b)
{
  int x = a && Tick(b);
  int y = a || Tick(b + 1);
  int z = !(a > 2 && Tick(a) > 7) || (b < 0 && Tick(-b));
  return x + 2 * y + 4 * z;
}

int Pick(int a)
{
  return a > 0 ? Tick(a) : -Tick(-a);
}

void Announce(int a)
{
  a % 2 == 0 ? Note(a) : Note(-a);
  if (a > 5)
    Note(a * 100);
}

int Digits(unsigned v)
{
  int count = 0;
  do
  {
    v /= 10u;
    count++;
  } while (v != 0);
  return count;
}

int CountPrimes(int n)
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

long long Power(long long base, int e)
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

int FirstSquareAbove(int x)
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

int CallLoop(int n)
{
  int s = 0;
  for (int i = 0; i < n; i++)
    s += Tick(i) - i;
  return s;
}

int Compare64(long long a, long long b)
{
  if (a < b)
    return -1;
  if (a > b)
    return 1;
  return 0;
}

int UnsignedOrder(unsigned a, unsigned b)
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

int StateMachine(int n)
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

int Pressure(int n)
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
