/* calls_driver.c — compiled by cl.exe: calls the ncc-compiled functions of calls.c, provides the functions
 * they call, and compares every result with a reference computed here (Design/07, Design/09). Probe walks
 * the stack with the system unwinder, so a wrong .pdata or .xdata record in calls.obj fails it. */
#include <stdio.h>
#include <string.h>

/* Declared by hand rather than through windows.h: kernel32 exports both (Design/09 §5). */
typedef struct RuntimeFunction
{
  unsigned beginAddress;
  unsigned unwindData;
} RuntimeFunction;
__declspec(dllimport) unsigned short __stdcall RtlCaptureStackBackTrace(unsigned long framesToSkip, unsigned long framesToCapture,
                                                                        void** backTrace, unsigned long* backTraceHash);
__declspec(dllimport)
RuntimeFunction* __stdcall RtlLookupFunctionEntry(unsigned long long controlPc, unsigned long long* imageBase, void* historyTable);

int CallTwice(int v);
long long CallWide(int a, long long j);
long long NccWide(int a, int b, int c, int d, int e, int f, int g, int h, int i, long long j);
long long NccWideRelay(int a, int b, int c, int d, int e, int f, int g, int h, int i, long long j);
int KeepAcross(int a, int b, int c);
int SpillAcross(int a);
int SpillLeaf(int a);
int UseNarrow(int v);
short NccNarrow(int v);
unsigned char NccNarrowU(int v);
int NoteTwice(int a);
void NccVoid(int a);
int ProbeInner(int a);
int ProbeOuter(int a);
int main(void);

static int g_failures;
static int g_notes[8];
static int g_noteCount;

static void Check(int ok, const char* what)
{
  if (!ok)
  {
    printf("calls: %s FAILED\n", what);
    g_failures++;
  }
}

/* Formats through the CRT so that the caller-saved registers really are clobbered. */
int Ext(int v)
{
  char text[32];
  snprintf(text, sizeof text, "%d", v);
  return (int)strlen(text) + v * 3;
}

long long Wide10(int a, int b, int c, int d, int e, int f, int g, int h, int i, long long j)
{
  return a + 2 * b + 3 * c + 4 * d + 5 * e + 6 * f + 7 * g + 8 * h + 9 * i + 10 * j;
}

/* Built so that the bits above the result are not those of a sign or zero extension. */
short Narrow(int v)
{
  return (short)(v * 65536 + v);
}

unsigned char NarrowU(int v)
{
  return (unsigned char)(v * 256 + v);
}

void Note(int v)
{
  if (g_noteCount < 8)
  {
    g_notes[g_noteCount] = v;
  }
  g_noteCount++;
}

/* The function whose .pdata entry covers the code address `_pc`, or 0. */
static unsigned long long FunctionOf(void* _pc)
{
  unsigned long long imageBase = 0;
  RuntimeFunction* entry = RtlLookupFunctionEntry((unsigned long long)_pc, &imageBase, NULL);
  return entry == NULL ? 0 : imageBase + entry->beginAddress;
}

/* Called from ProbeInner, called from ProbeOuter, called from main: the walk must find all three, in order. */
int Probe(int a)
{
  void* frames[16];
  unsigned short count = RtlCaptureStackBackTrace(0, 16, frames, NULL);
  unsigned long long expected[3] = {(unsigned long long)&ProbeInner, (unsigned long long)&ProbeOuter, (unsigned long long)&main};
  int found = 0;
  for (unsigned short i = 0; i < count && found < 3; i++)
  {
    if (FunctionOf(frames[i]) == expected[found])
    {
      found++;
    }
  }
  return found * 100 + a;
}

static long long RefWide(int a, long long j)
{
  return Wide10(a, a + 1, a + 2, a + 3, a + 4, a + 5, a + 6, a + 7, a + 8, j) + 1;
}

static int RefSpillAcross(int a)
{
  int sum = Ext(a);
  for (int k = 1; k <= 16; k++)
  {
    sum += a + k;
  }
  return sum;
}

static int RefSpillLeaf(int a)
{
  int sum = 0;
  for (int k = 1; k <= 30; k++)
  {
    sum += a + k;
  }
  return sum;
}

int main(void)
{
  /* Small enough that no expression here or in calls.c overflows. */
  static const int INPUTS[] = {0, 1, -1, 7, -13, 300, 1000, -1000};
  for (int n = 0; n < (int)(sizeof INPUTS / sizeof INPUTS[0]); n++)
  {
    int v = INPUTS[n];
    Check(CallTwice(v) == 4 * v + 2, "CallTwice");
    Check(CallWide(v, 5000000000ll + v) == RefWide(v, 5000000000ll + v), "CallWide");
    Check(NccWide(v, v - 1, v + 2, -v, 3, v * 2, 9, -7, v + 11, -6000000000ll) ==
            Wide10(v, v - 1, v + 2, -v, 3, v * 2, 9, -7, v + 11, -6000000000ll),
          "NccWide");
    Check(NccWideRelay(v, 2, 3, 4, 5, 6, 7, 8, v + 9, 7000000000ll) == Wide10(v + 9, 8, 7, 6, 5, 4, 3, 2, v, 7000000000ll - 1),
          "NccWideRelay");
    Check(KeepAcross(v, v + 3, 5) == Ext(v) * 5 + Ext(v + 3) * v + v + 3, "KeepAcross");
    Check(SpillAcross(v) == RefSpillAcross(v), "SpillAcross");
    Check(SpillLeaf(v) == RefSpillLeaf(v), "SpillLeaf");
    Check(UseNarrow(v) == (short)v + (unsigned char)v, "UseNarrow");
    Check(NccNarrow(v * 65536 + v) == (short)v, "NccNarrow");
    Check(NccNarrowU(v * 256 + v) == (unsigned char)v, "NccNarrowU");
    g_noteCount = 0;
    Check(NoteTwice(v) == v && g_noteCount == 2 && g_notes[0] == v && g_notes[1] == v + 1, "NoteTwice");
    g_noteCount = 0;
    NccVoid(v);
    Check(g_noteCount == 1 && g_notes[0] == v * 3, "NccVoid");
  }
  Check(ProbeOuter(4) == 300 + 5 + 1 + 4, "the stack walk through ProbeInner and ProbeOuter");
  if (g_failures == 0)
  {
    printf("calls: all checks passed\n");
  }
  return g_failures != 0;
}
