/* test_a64.c — the encoder and the listing against golden data from LLVM 18: each row's word was
 * assembled by llvm-mc and its text is llvm-objdump's disassembly of that word (Design/06 §5, Design/14). */
#include "test.h"

#include "../../src/core/buf.h"
#include "../../src/target/arm64/a64.h"

#include <string.h>

typedef struct TestA64Case
{
  A64Op op;
  u32 rd;
  u32 rn;
  u32 rm;
  u32 ra;
  u32 imm;
  u8 hw;
  u8 immr;
  u8 imms;
  u8 cond;
  u32 word;
  const char* text;
} TestA64Case;

enum
{
  ZR = A64_REG_ZR
};

// clang-format off
static const TestA64Case TEST_A64_CASES[] = {
  {A64OpADDWrs, 0, 1, 2, ZR, 0x0, 0, 0, 0, 0, 0x0b020020, "add\tw0, w1, w2"},
  {A64OpADDXrs, 0, 1, 2, ZR, 0x0, 0, 0, 0, 0, 0x8b020020, "add\tx0, x1, x2"},
  {A64OpSUBWrs, 0, 1, 2, ZR, 0x0, 0, 0, 0, 0, 0x4b020020, "sub\tw0, w1, w2"},
  {A64OpSUBWrs, 0, ZR, 2, ZR, 0x0, 0, 0, 0, 0, 0x4b0203e0, "neg\tw0, w2"},
  {A64OpSUBXrs, 3, ZR, 4, ZR, 0x0, 0, 0, 0, 0, 0xcb0403e3, "neg\tx3, x4"},
  {A64OpSUBSWrs, ZR, 1, 2, ZR, 0x0, 0, 0, 0, 0, 0x6b02003f, "cmp\tw1, w2"},
  {A64OpSUBSXrs, ZR, 1, 2, ZR, 0x0, 0, 0, 0, 0, 0xeb02003f, "cmp\tx1, x2"},
  {A64OpANDWrs, 0, 1, 2, ZR, 0x0, 0, 0, 0, 0, 0x0a020020, "and\tw0, w1, w2"},
  {A64OpANDXrs, 5, 6, 7, ZR, 0x0, 0, 0, 0, 0, 0x8a0700c5, "and\tx5, x6, x7"},
  {A64OpORRWrs, 0, 1, 2, ZR, 0x0, 0, 0, 0, 0, 0x2a020020, "orr\tw0, w1, w2"},
  {A64OpORRWrs, 0, ZR, 2, ZR, 0x0, 0, 0, 0, 0, 0x2a0203e0, "mov\tw0, w2"},
  {A64OpORRXrs, 0, ZR, 2, ZR, 0x0, 0, 0, 0, 0, 0xaa0203e0, "mov\tx0, x2"},
  {A64OpORRWrs, 0, ZR, ZR, ZR, 0x0, 0, 0, 0, 0, 0x2a1f03e0, "mov\tw0, wzr"},
  {A64OpEORWrs, 0, 1, 2, ZR, 0x0, 0, 0, 0, 0, 0x4a020020, "eor\tw0, w1, w2"},
  {A64OpEORXrs, 9, 10, 11, ZR, 0x0, 0, 0, 0, 0, 0xca0b0149, "eor\tx9, x10, x11"},
  {A64OpORNWrs, 0, ZR, 2, ZR, 0x0, 0, 0, 0, 0, 0x2a2203e0, "mvn\tw0, w2"},
  {A64OpORNXrs, 0, 1, 2, ZR, 0x0, 0, 0, 0, 0, 0xaa220020, "orn\tx0, x1, x2"},
  {A64OpUDIVWr, 0, 1, 2, ZR, 0x0, 0, 0, 0, 0, 0x1ac20820, "udiv\tw0, w1, w2"},
  {A64OpUDIVXr, 0, 1, 2, ZR, 0x0, 0, 0, 0, 0, 0x9ac20820, "udiv\tx0, x1, x2"},
  {A64OpSDIVWr, 0, 1, 2, ZR, 0x0, 0, 0, 0, 0, 0x1ac20c20, "sdiv\tw0, w1, w2"},
  {A64OpSDIVXr, 0, 1, 2, ZR, 0x0, 0, 0, 0, 0, 0x9ac20c20, "sdiv\tx0, x1, x2"},
  {A64OpLSLVWr, 0, 1, 2, ZR, 0x0, 0, 0, 0, 0, 0x1ac22020, "lsl\tw0, w1, w2"},
  {A64OpLSLVXr, 0, 1, 2, ZR, 0x0, 0, 0, 0, 0, 0x9ac22020, "lsl\tx0, x1, x2"},
  {A64OpLSRVWr, 0, 1, 2, ZR, 0x0, 0, 0, 0, 0, 0x1ac22420, "lsr\tw0, w1, w2"},
  {A64OpLSRVXr, 0, 1, 2, ZR, 0x0, 0, 0, 0, 0, 0x9ac22420, "lsr\tx0, x1, x2"},
  {A64OpASRVWr, 0, 1, 2, ZR, 0x0, 0, 0, 0, 0, 0x1ac22820, "asr\tw0, w1, w2"},
  {A64OpASRVXr, 0, 1, 2, ZR, 0x0, 0, 0, 0, 0, 0x9ac22820, "asr\tx0, x1, x2"},
  {A64OpMADDWrrr, 0, 0, 1, 2, 0x0, 0, 0, 0, 0, 0x1b010800, "madd\tw0, w0, w1, w2"},
  {A64OpMADDWrrr, 0, 1, 2, ZR, 0x0, 0, 0, 0, 0, 0x1b027c20, "mul\tw0, w1, w2"},
  {A64OpMADDXrrr, 15, 14, 13, 12, 0x0, 0, 0, 0, 0, 0x9b0d31cf, "madd\tx15, x14, x13, x12"},
  {A64OpMSUBWrrr, 0, 1, 2, 3, 0x0, 0, 0, 0, 0, 0x1b028c20, "msub\tw0, w1, w2, w3"},
  {A64OpMSUBWrrr, 0, 1, 2, ZR, 0x0, 0, 0, 0, 0, 0x1b02fc20, "mneg\tw0, w1, w2"},
  {A64OpMSUBXrrr, 0, 1, 2, 3, 0x0, 0, 0, 0, 0, 0x9b028c20, "msub\tx0, x1, x2, x3"},
  {A64OpADDWri, 0, 1, ZR, ZR, 0xfff, 0, 0, 0, 0, 0x113ffc20, "add\tw0, w1, #0xfff"},
  {A64OpADDXri, 2, 3, ZR, ZR, 0x1, 0, 0, 0, 0, 0x91000462, "add\tx2, x3, #0x1"},
  {A64OpSUBWri, 0, 1, ZR, ZR, 0x1, 0, 0, 0, 0, 0x51000420, "sub\tw0, w1, #0x1"},
  {A64OpSUBXri, 0, 1, ZR, ZR, 0x123, 0, 0, 0, 0, 0xd1048c20, "sub\tx0, x1, #0x123"},
  {A64OpSUBSWri, ZR, 1, ZR, ZR, 0x0, 0, 0, 0, 0, 0x7100003f, "cmp\tw1, #0x0"},
  {A64OpSUBSWri, ZR, 1, ZR, ZR, 0x5, 0, 0, 0, 0, 0x7100143f, "cmp\tw1, #0x5"},
  {A64OpSUBSXri, ZR, 7, ZR, ZR, 0xfff, 0, 0, 0, 0, 0xf13ffcff, "cmp\tx7, #0xfff"},
  {A64OpCSELWr, 0, 1, 2, ZR, 0x0, 0, 0, 0, 1, 0x1a821020, "csel\tw0, w1, w2, ne"},
  {A64OpCSELWr, 0, ZR, 2, ZR, 0x0, 0, 0, 0, 1, 0x1a8213e0, "csel\tw0, wzr, w2, ne"},
  {A64OpCSELXr, 0, 1, 2, ZR, 0x0, 0, 0, 0, 11, 0x9a82b020, "csel\tx0, x1, x2, lt"},
  {A64OpCSINCWr, 0, ZR, ZR, ZR, 0x0, 0, 0, 0, 1, 0x1a9f17e0, "cset\tw0, eq"},
  {A64OpCSINCWr, 0, ZR, ZR, ZR, 0x0, 0, 0, 0, 3, 0x1a9f37e0, "cset\tw0, hs"},
  {A64OpCSINCWr, 4, ZR, ZR, ZR, 0x0, 0, 0, 0, 12, 0x1a9fc7e4, "cset\tw4, le"},
  {A64OpCSINCXr, 0, 1, 2, ZR, 0x0, 0, 0, 0, 0, 0x9a820420, "csinc\tx0, x1, x2, eq"},
  {A64OpMOVZWi, 0, ZR, ZR, ZR, 0x0, 0, 0, 0, 0, 0x52800000, "mov\tw0, #0x0"},
  {A64OpMOVZWi, 0, ZR, ZR, ZR, 0x2a, 0, 0, 0, 0, 0x52800540, "mov\tw0, #0x2a"},
  {A64OpMOVZWi, 0, ZR, ZR, ZR, 0x0, 1, 0, 0, 0, 0x52a00000, "movz\tw0, #0x0, lsl #16"},
  {A64OpMOVZWi, 0, ZR, ZR, ZR, 0x1, 1, 0, 0, 0, 0x52a00020, "mov\tw0, #0x10000"},
  {A64OpMOVZXi, 0, ZR, ZR, ZR, 0x1, 3, 0, 0, 0, 0xd2e00020, "mov\tx0, #0x1000000000000"},
  {A64OpMOVZXi, 0, ZR, ZR, ZR, 0xffff, 0, 0, 0, 0, 0xd29fffe0, "mov\tx0, #0xffff"},
  {A64OpMOVNWi, 0, ZR, ZR, ZR, 0x0, 0, 0, 0, 0, 0x12800000, "mov\tw0, #-0x1"},
  {A64OpMOVNWi, 0, ZR, ZR, ZR, 0xffff, 0, 0, 0, 0, 0x129fffe0, "movn\tw0, #0xffff"},
  {A64OpMOVNWi, 0, ZR, ZR, ZR, 0xffff, 1, 0, 0, 0, 0x12bfffe0, "movn\tw0, #0xffff, lsl #16"},
  {A64OpMOVNWi, 0, ZR, ZR, ZR, 0x5, 0, 0, 0, 0, 0x128000a0, "mov\tw0, #-0x6"},
  {A64OpMOVNWi, 0, ZR, ZR, ZR, 0x0, 1, 0, 0, 0, 0x12a00000, "movn\tw0, #0x0, lsl #16"},
  {A64OpMOVNXi, 0, ZR, ZR, ZR, 0x0, 0, 0, 0, 0, 0x92800000, "mov\tx0, #-0x1"},
  {A64OpMOVNXi, 0, ZR, ZR, ZR, 0x8000, 3, 0, 0, 0, 0x92f00000, "mov\tx0, #0x7fffffffffffffff"},
  {A64OpMOVNXi, 1, ZR, ZR, ZR, 0x1234, 1, 0, 0, 0, 0x92a24681, "mov\tx1, #-0x12340001"},
  {A64OpMOVKWi, 0, ZR, ZR, ZR, 0xbeef, 1, 0, 0, 0, 0x72b7dde0, "movk\tw0, #0xbeef, lsl #16"},
  {A64OpMOVKXi, 0, ZR, ZR, ZR, 0x1, 2, 0, 0, 0, 0xf2c00020, "movk\tx0, #0x1, lsl #32"},
  {A64OpMOVKXi, 0, ZR, ZR, ZR, 0x1, 0, 0, 0, 0, 0xf2800020, "movk\tx0, #0x1"},
  {A64OpSBFMWri, 0, 1, ZR, ZR, 0x0, 0, 0, 7, 0, 0x13001c20, "sxtb\tw0, w1"},
  {A64OpSBFMWri, 0, 1, ZR, ZR, 0x0, 0, 0, 15, 0, 0x13003c20, "sxth\tw0, w1"},
  {A64OpSBFMXri, 0, 1, ZR, ZR, 0x0, 0, 0, 31, 0, 0x93407c20, "sxtw\tx0, w1"},
  {A64OpSBFMXri, 0, 1, ZR, ZR, 0x0, 0, 0, 7, 0, 0x93401c20, "sxtb\tx0, w1"},
  {A64OpSBFMXri, 0, 1, ZR, ZR, 0x0, 0, 0, 15, 0, 0x93403c20, "sxth\tx0, w1"},
  {A64OpSBFMWri, 0, 1, ZR, ZR, 0x0, 0, 3, 31, 0, 0x13037c20, "asr\tw0, w1, #3"},
  {A64OpSBFMXri, 0, 1, ZR, ZR, 0x0, 0, 3, 63, 0, 0x9343fc20, "asr\tx0, x1, #3"},
  {A64OpSBFMWri, 0, 1, ZR, ZR, 0x0, 0, 0, 0, 0, 0x13000020, "sbfx\tw0, w1, #0, #1"},
  {A64OpSBFMWri, 0, 1, ZR, ZR, 0x0, 0, 0, 30, 0, 0x13007820, "sbfx\tw0, w1, #0, #31"},
  {A64OpSBFMXri, 0, 1, ZR, ZR, 0x0, 0, 0, 47, 0, 0x9340bc20, "sbfx\tx0, x1, #0, #48"},
  {A64OpUBFMWri, 0, 1, ZR, ZR, 0x0, 0, 0, 7, 0, 0x53001c20, "uxtb\tw0, w1"},
  {A64OpUBFMWri, 0, 1, ZR, ZR, 0x0, 0, 0, 15, 0, 0x53003c20, "uxth\tw0, w1"},
  {A64OpUBFMWri, 0, 1, ZR, ZR, 0x0, 0, 0, 0, 0, 0x53000020, "ubfx\tw0, w1, #0, #1"},
  {A64OpUBFMWri, 0, 1, ZR, ZR, 0x0, 0, 0, 30, 0, 0x53007820, "ubfx\tw0, w1, #0, #31"},
  {A64OpUBFMXri, 0, 1, ZR, ZR, 0x0, 0, 0, 31, 0, 0xd3407c20, "ubfx\tx0, x1, #0, #32"},
  {A64OpUBFMXri, 0, 1, ZR, ZR, 0x0, 0, 0, 47, 0, 0xd340bc20, "ubfx\tx0, x1, #0, #48"},
  {A64OpUBFMXri, 0, 1, ZR, ZR, 0x0, 0, 0, 7, 0, 0xd3401c20, "ubfx\tx0, x1, #0, #8"},
  {A64OpUBFMWri, 0, 1, ZR, ZR, 0x0, 0, 3, 31, 0, 0x53037c20, "lsr\tw0, w1, #3"},
  {A64OpUBFMWri, 0, 1, ZR, ZR, 0x0, 0, 29, 28, 0, 0x531d7020, "lsl\tw0, w1, #3"},
  {A64OpUBFMXri, 0, 1, ZR, ZR, 0x0, 0, 61, 60, 0, 0xd37df020, "lsl\tx0, x1, #3"},
  {A64OpUBFMXri, 0, 1, ZR, ZR, 0x0, 0, 3, 63, 0, 0xd343fc20, "lsr\tx0, x1, #3"},
  {A64OpUBFMWri, 0, 1, ZR, ZR, 0x0, 0, 0, 31, 0, 0x53007c20, "lsr\tw0, w1, #0"},
  {A64OpUBFMWri, 0, 1, ZR, ZR, 0x0, 0, 1, 0, 0, 0x53010020, "lsl\tw0, w1, #31"},
  {A64OpLDRWui, 0, ZR, ZR, ZR, 0x0, 0, 0, 0, 0, 0xb94003e0, "ldr\tw0, [sp]"},
  {A64OpLDRWui, 9, ZR, ZR, ZR, 0x2, 0, 0, 0, 0, 0xb9400be9, "ldr\tw9, [sp, #0x8]"},
  {A64OpLDRXui, 9, ZR, ZR, ZR, 0x2, 0, 0, 0, 0, 0xf9400be9, "ldr\tx9, [sp, #0x10]"},
  {A64OpLDRXui, 15, ZR, ZR, ZR, 0xfff, 0, 0, 0, 0, 0xf97fffef, "ldr\tx15, [sp, #0x7ff8]"},
  {A64OpSTRWui, 0, ZR, ZR, ZR, 0x0, 0, 0, 0, 0, 0xb90003e0, "str\tw0, [sp]"},
  {A64OpSTRWui, 9, ZR, ZR, ZR, 0x2, 0, 0, 0, 0, 0xb9000be9, "str\tw9, [sp, #0x8]"},
  {A64OpSTRWui, ZR, ZR, ZR, ZR, 0x1, 0, 0, 0, 0, 0xb90007ff, "str\twzr, [sp, #0x4]"},
  {A64OpSTRXui, 9, ZR, ZR, ZR, 0x2, 0, 0, 0, 0, 0xf9000be9, "str\tx9, [sp, #0x10]"},
  {A64OpSTRXui, 23, ZR, ZR, ZR, 0x4, 0, 0, 0, 0, 0xf90013f7, "str\tx23, [sp, #0x20]"},
  {A64OpSTRXui, 15, 29, ZR, ZR, 0xfff, 0, 0, 0, 0, 0xf93fffaf, "str\tx15, [x29, #0x7ff8]"},
  {A64OpLDRXui, 9, 29, ZR, ZR, 0x2, 0, 0, 0, 0, 0xf9400ba9, "ldr\tx9, [x29, #0x10]"},
  {A64OpSTPXpre, 19, ZR, 20, ZR, 0xfffffffa, 0, 0, 0, 0, 0xa9bd53f3, "stp\tx19, x20, [sp, #-0x30]!"},
  {A64OpSTPXpre, 29, ZR, 30, ZR, 0xffffffc2, 0, 0, 0, 0, 0xa9a17bfd, "stp\tx29, x30, [sp, #-0x1f0]!"},
  {A64OpSTPXpre, 29, ZR, 30, ZR, 0xffffffc0, 0, 0, 0, 0, 0xa9a07bfd, "stp\tx29, x30, [sp, #-0x200]!"},
  {A64OpSTPXi, 21, ZR, 22, ZR, 0x2, 0, 0, 0, 0, 0xa9015bf5, "stp\tx21, x22, [sp, #0x10]"},
  {A64OpSTPXi, 29, ZR, 30, ZR, 0x0, 0, 0, 0, 0, 0xa9007bfd, "stp\tx29, x30, [sp]"},
  {A64OpLDPXpost, 29, ZR, 30, ZR, 0x3e, 0, 0, 0, 0, 0xa8df7bfd, "ldp\tx29, x30, [sp], #0x1f0"},
  {A64OpLDPXpost, 19, ZR, 20, ZR, 0x6, 0, 0, 0, 0, 0xa8c353f3, "ldp\tx19, x20, [sp], #0x30"},
  {A64OpLDPXi, 21, ZR, 22, ZR, 0x2, 0, 0, 0, 0, 0xa9415bf5, "ldp\tx21, x22, [sp, #0x10]"},
  {A64OpLDPXi, 29, ZR, 30, ZR, 0x0, 0, 0, 0, 0, 0xa9407bfd, "ldp\tx29, x30, [sp]"},
  {A64OpSTRXpre, 19, ZR, ZR, ZR, 0xfffffff0, 0, 0, 0, 0, 0xf81f0ff3, "str\tx19, [sp, #-0x10]!"},
  {A64OpLDRXpost, 19, ZR, ZR, ZR, 0x10, 0, 0, 0, 0, 0xf84107f3, "ldr\tx19, [sp], #0x10"},
  {A64OpADDXri, 29, ZR, ZR, ZR, 0x0, 0, 0, 0, 0, 0x910003fd, "mov\tx29, sp"},
  {A64OpADDXri, ZR, 29, ZR, ZR, 0x0, 0, 0, 0, 0, 0x910003bf, "mov\tsp, x29"},
  {A64OpSUBXri, ZR, ZR, ZR, ZR, 0x20, 0, 0, 0, 0, 0xd10083ff, "sub\tsp, sp, #0x20"},
  {A64OpADDXri, ZR, ZR, ZR, ZR, 0x210, 0, 0, 0, 0, 0x910843ff, "add\tsp, sp, #0x210"},
  {A64OpSUBXri, ZR, ZR, ZR, ZR, 0xff0, 0, 0, 0, 0, 0xd13fc3ff, "sub\tsp, sp, #0xff0"},
  /* llvm-objdump prints a bl's relocated target; the listing names the callee (Design/06 §5). */
  {A64OpBL, ZR, ZR, ZR, ZR, 0x0, 0, 0, 0, 0, 0x94000000, "bl\tg"},
  {A64OpRET, ZR, ZR, ZR, ZR, 0x0, 0, 0, 0, 0, 0xd65f03c0, "ret"},
  /* Branches: llvm-objdump prints the target address, the listing the target block's label. The words
   * are llvm-mc's for b .+8, b .-12, b.eq .+16, b.ne .-4, b.lt .+0x400, b.hs .+8, b.gt .-0x100000,
   * cbz w3, .+8, cbnz w4, .-8, cbz x5, .+12, cbnz x19, .+4 and cbz w0, .+0xffffc. */
  {A64OpB, ZR, ZR, ZR, ZR, 0x2, 0, 0, 0, 0, 0x14000002, "b\t.LBB0_0"},
  {A64OpB, ZR, ZR, ZR, ZR, 0xfffffffd, 0, 0, 0, 0, 0x17fffffd, "b\t.LBB0_0"},
  {A64OpBcc, ZR, ZR, ZR, ZR, 0x4, 0, 0, 0, A64CondEq, 0x54000080, "b.eq\t.LBB0_0"},
  {A64OpBcc, ZR, ZR, ZR, ZR, 0xffffffff, 0, 0, 0, A64CondNe, 0x54ffffe1, "b.ne\t.LBB0_0"},
  {A64OpBcc, ZR, ZR, ZR, ZR, 0x100, 0, 0, 0, A64CondLt, 0x5400200b, "b.lt\t.LBB0_0"},
  {A64OpBcc, ZR, ZR, ZR, ZR, 0x2, 0, 0, 0, A64CondHs, 0x54000042, "b.hs\t.LBB0_0"},
  {A64OpBcc, ZR, ZR, ZR, ZR, 0xfffc0000, 0, 0, 0, A64CondGt, 0x5480000c, "b.gt\t.LBB0_0"},
  {A64OpCBZW, ZR, 3, ZR, ZR, 0x2, 0, 0, 0, 0, 0x34000043, "cbz\tw3, .LBB0_0"},
  {A64OpCBNZW, ZR, 4, ZR, ZR, 0xfffffffe, 0, 0, 0, 0, 0x35ffffc4, "cbnz\tw4, .LBB0_0"},
  {A64OpCBZX, ZR, 5, ZR, ZR, 0x3, 0, 0, 0, 0, 0xb4000065, "cbz\tx5, .LBB0_0"},
  {A64OpCBNZX, ZR, 19, ZR, ZR, 0x1, 0, 0, 0, 0, 0xb5000033, "cbnz\tx19, .LBB0_0"},
  {A64OpCBZW, ZR, 0, ZR, ZR, 0x3ffff, 0, 0, 0, 0, 0x347fffe0, "cbz\tw0, .LBB0_0"},
};
// clang-format on

void TestA64(void)
{
  static const NirCallee CALLEES[] = {{"g"}};
  A64Func func;
  A64FuncInit(&func);
  func.callees = CALLEES;
  for (size_t i = 0; i < sizeof TEST_A64_CASES / sizeof TEST_A64_CASES[0]; i++)
  {
    const TestA64Case* c = &TEST_A64_CASES[i];
    A64Insn insn;
    memset(&insn, 0, sizeof insn);
    insn.op = (u16)c->op;
    insn.rd = c->rd;
    insn.rn = c->rn;
    insn.rm = c->rm;
    insn.ra = c->ra;
    insn.imm = c->imm;
    insn.hw = c->hw;
    insn.immr = c->immr;
    insn.imms = c->imms;
    insn.cond = c->cond;
    TEST_EQ(A64Encode(&insn), c->word);
    Buf text = {0};
    A64Print(&func, &insn, &text);
    TEST_EQ_TEXT(BufText(&text), c->text);
    BufFree(&text);
  }
  A64FuncFree(&func);
}
