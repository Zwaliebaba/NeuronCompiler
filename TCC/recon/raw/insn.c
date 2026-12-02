/* insn.c - module in code segment 104e of TCC.EXE (raw Ghidra output) */

#include "../src/tcc.h"

/* ---- regtrack_reset @ 104e:0008  [] ---- */
/* Clears the 12 register descriptors (3420:0034..0124, 20 bytes each). */

/* Clears the 12 register descriptors (3420:0034..0124, 20 bytes each). */

void __cdecl16far regtrack_reset(void)

{
  uint local_6;
  
  for (local_6 = 0x34; local_6 < 0x125; local_6 = local_6 + 0x14) {
    *(undefined2 *)(local_6 + 4) = 0;
    *(undefined2 *)(local_6 + 0xc) = 0;
  }
  return;
}


/* ---- regtrack_forget_location @ 104e:003b  [inferred] ---- */
/* A store to the current location (3420:4CCE) invalidates registers and cached values that held it. */

/* A store to the current location (3420:4CCE) invalidates registers and cached values that held it.
    */

void __stdcall16far regtrack_forget_location(int a1)

{
  RegTrack *pRVar1;
  Node **ppNVar2;
  RegLoc *pRVar3;
  bool bVar4;
  int iVar5;
  RegTrack *pRVar6;
  RegTrack *pRVar7;
  Node **ppNVar8;
  Node **ppNVar9;
  RegLoc *pRVar10;
  bool bVar11;
  
  if ((a1 < 3) && (regtrack_key.kind != 2)) {
    bVar4 = true;
    regtrack_key.aux = regtrack_key.aux - 1;
  }
  else {
    bVar4 = false;
  }
  do {
    if ((((regtrack_key.kind == regtrack[9].loc1.kind) && (regtrack_key.aux == regtrack[9].loc1.aux)
         ) && (regtrack_key.node._2_2_ == regtrack[9].loc1.node._2_2_)) &&
       ((Node *)regtrack_key.node == (Node *)regtrack[9].loc1.node)) {
      regtrack[9].loc1.kind = 0;
    }
    if (((regtrack_key.kind == regtrack[9].loc2.kind) && (regtrack_key.aux == regtrack[9].loc2.aux))
       && ((regtrack_key.node._2_2_ == regtrack[9].loc2.node._2_2_ &&
           ((Node *)regtrack_key.node == (Node *)regtrack[9].loc2.node)))) {
      regtrack[9].loc2.kind = 0;
    }
    bVar11 = true;
    pRVar6 = (RegTrack *)&regtrack[0].loc1;
    do {
      pRVar10 = (RegLoc *)&regtrack_key;
      iVar5 = 4;
      pRVar7 = pRVar6;
      do {
        if (iVar5 == 0) break;
        iVar5 = iVar5 + -1;
        pRVar3 = pRVar10;
        pRVar10 = (RegLoc *)&pRVar10->aux;
        pRVar1 = pRVar7;
        pRVar7 = (RegTrack *)((int)&pRVar7->unused + 2);
        bVar11 = (word)pRVar1->unused == pRVar3->kind;
      } while (bVar11);
      if (bVar11) {
        *(undefined1 *)&pRVar6->unused = 0;
      }
      ppNVar8 = &(pRVar6->loc1).node;
      bVar11 = ppNVar8 == (Node **)0x0;
      pRVar10 = (RegLoc *)&regtrack_key;
      iVar5 = 4;
      ppNVar9 = ppNVar8;
      do {
        if (iVar5 == 0) break;
        iVar5 = iVar5 + -1;
        pRVar3 = pRVar10;
        pRVar10 = (RegLoc *)&pRVar10->aux;
        ppNVar2 = ppNVar9;
        ppNVar9 = (Node **)((int)ppNVar9 + 2);
        bVar11 = *(word *)ppNVar2 == pRVar3->kind;
      } while (bVar11);
      if (bVar11) {
        *(undefined1 *)ppNVar8 = 0;
      }
      pRVar6 = pRVar6 + 1;
      bVar11 = pRVar6 == (RegTrack *)(regtrack + 6);
    } while (pRVar6 < (RegTrack *)(regtrack + 6));
    if (!bVar4) {
      return;
    }
    bVar4 = false;
    regtrack_key.aux = regtrack_key.aux + 1;
  } while( true );
}


/* ---- regtrack_find_location @ 104e:0107  [verified] ---- */
/* Index of the register whose tracked contents equal the current location (table 3420:0038, 20 bytes each), 0 if none. */

/* Index of the register whose tracked contents equal the current location (table 3420:0038, 20
   bytes each), 0 if none. */

int __cdecl16near regtrack_find_location(void)

{
  RegTrack *pRVar1;
  Node **ppNVar2;
  RegLoc *pRVar3;
  int iVar4;
  int iVar5;
  RegTrack *pRVar6;
  RegTrack *pRVar7;
  Node **ppNVar8;
  RegLoc *pRVar9;
  undefined1 in_ZF;
  bool bVar10;
  
  iVar5 = 1;
  pRVar6 = (RegTrack *)&regtrack[0].loc1;
  do {
    pRVar9 = (RegLoc *)&regtrack_key;
    iVar4 = 4;
    pRVar7 = pRVar6;
    do {
      if (iVar4 == 0) break;
      iVar4 = iVar4 + -1;
      pRVar3 = pRVar9;
      pRVar9 = (RegLoc *)&pRVar9->aux;
      pRVar1 = pRVar7;
      pRVar7 = (RegTrack *)((int)&pRVar7->unused + 2);
      in_ZF = (word)pRVar1->unused == pRVar3->kind;
    } while ((bool)in_ZF);
    if ((bool)in_ZF) {
      return iVar5;
    }
    ppNVar8 = &(pRVar6->loc1).node;
    bVar10 = ppNVar8 == (Node **)0x0;
    pRVar9 = (RegLoc *)&regtrack_key;
    iVar4 = 4;
    do {
      if (iVar4 == 0) break;
      iVar4 = iVar4 + -1;
      pRVar3 = pRVar9;
      pRVar9 = (RegLoc *)&pRVar9->aux;
      ppNVar2 = ppNVar8;
      ppNVar8 = (Node **)((int)ppNVar8 + 2);
      bVar10 = *(word *)ppNVar2 == pRVar3->kind;
    } while (bVar10);
    if (bVar10) {
      return iVar5;
    }
    iVar5 = iVar5 + 1;
    pRVar6 = pRVar6 + 1;
    in_ZF = pRVar6 == (RegTrack *)(regtrack + 6);
    if ((RegTrack *)(regtrack + 6) <= pRVar6) {
      return 0;
    }
  } while( true );
}


/* ---- regtrack_forget_flags @ 104e:0149  [] ---- */
/* Resets the 3420:4CCE tracking state to 2 and revalidates. */

/* Resets the 3420:4CCE tracking state to 2 and revalidates. */

int __cdecl16far regtrack_forget_flags(void)

{
  int iVar1;
  
  regtrack_key.aux = 0;
  regtrack_key.node._2_2_ = 0;
  regtrack_key.node._0_2_ = (Node *)0x0;
  regtrack_key.kind = 2;
  iVar1 = regtrack_find_location();
  return iVar1;
}


/* ---- gen_insn @ 104e:0165  [verified] ---- */
/* Central x86 instruction generator. form = [mode:2][dst:3][src:3]. mode 0xC0: insn is an Insn index; otherwise insn is a Node* whose op picks the mnemonic from 3420:14AC (mode 0x40/0x00/0x80 variants). dst kinds: 8 node register, 0x10/0x18 low/high half via regalloc, 0x20 literal register. src kinds: 1 node register, 2/3 low/high half, 4 constant, 5 literal register, 7 memory operand. Tracks register contents (3420:4CCE..) for peephole reuse. */

/* Central x86 instruction generator. form = [mode:2][dst:3][src:3]. mode 0xC0: insn is an Insn
   index; otherwise insn is a Node* whose op picks the mnemonic from 3420:14AC (mode 0x40/0x00/0x80
   variants). dst kinds: 8 node register, 0x10/0x18 low/high half via regalloc, 0x20 literal
   register. src kinds: 1 node register, 2/3 low/high half, 4 constant, 5 literal register, 7 memory
   operand. Tracks register contents (3420:4CCE..) for peephole reuse. */

void __stdcall16far gen_insn(uint form,long insn,long dst,long src)

{
  Node *pNVar1;
  uint uVar2;
  int iVar3;
  int iVar4;
  uint a1;
  undefined2 uVar6;
  undefined2 uVar5;
  undefined2 uVar7;
  Node *pNVar8;
  int local_12;
  uint local_e;
  int local_c;
  int local_a;
  
  uVar7 = 0x104e;
  uVar2 = form & 0xc0;
  local_e = form & 0x38;
  a1 = form & 7;
  local_a = 5;
  iVar3 = (int)dst;
  uVar5 = (undefined2)((ulong)dst >> 0x10);
  uVar6 = (undefined2)((ulong)src >> 0x10);
  if (uVar2 == 0xc0) {
    local_12 = (int)insn;
    if (local_e < 0x19) {
      local_a = (int)*(char *)(iVar3 + 1);
      if (((int)insn == 0x23) && ((*(byte *)(iVar3 + 3) & 8) != 0)) {
        local_a = 0x13;
      }
      else if (((int)insn == 0x44) && (*(char *)(iVar3 + 1) == '\v')) {
        local_a = 0xc;
      }
    }
    else if (a1 < 4) {
      local_a = (int)*(char *)((int)src + 1);
    }
  }
  else {
    if (*(char *)((int)insn + 1) < '\x03') {
      local_a = 1;
    }
    iVar4 = (*(char *)insn + -0xd) * 4;
    if (uVar2 == 0x40) {
      local_12 = (int)*(char *)(iVar4 + 0x14ac);
    }
    else if (uVar2 == 0) {
      local_12 = (int)*(char *)(iVar4 + 0x14ad);
    }
    else {
      local_12 = (int)*(char *)(iVar4 + 0x14ae);
    }
  }
  local_c = 0;
  if (local_e != 0) {
    if (local_e < 0x19) {
      if (((*(char *)dst == '\x04') || (*(char *)dst == '\x05')) || (*(char *)dst == '\x06')) {
        local_c = *(int *)(iVar3 + 10);
        if (local_e == 8) {
          dst = (long)*(uint *)(iVar3 + 10);
        }
        else if (local_e == 0x18) {
          uVar7 = 0x21ab;
          pNVar8 = reg_hi_half((Node *)dst);
          dst = (long)(int)(Node *)pNVar8;
        }
        else if (local_e == 0x10) {
          uVar7 = 0x21ab;
          pNVar8 = reg_lo_half((Node *)dst);
          dst = (long)(int)(Node *)pNVar8;
        }
        local_e = 0x20;
        if (((int)dst < 7) || ((int)dst == 10)) goto LAB_104e_02d8;
      }
    }
    else if (local_e == 0x20) {
LAB_104e_02d8:
      local_c = (int)dst;
    }
  }
  if (a1 != 0) {
    if ((a1 == 3) && (*(char *)src == ',')) {
      a1 = 7;
      src = *(long *)((int)src + 6);
    }
    if (a1 == 7) {
      uVar7 = 0x14f5;
      iVar3 = symbol_is_near((Node *)src);
      if (iVar3 == 0) {
        a1 = 5;
        if (*(char *)((int)src + 1) == '\x11') {
          src = 0xc;
        }
        else {
          src = 0xb;
        }
      }
    }
    else if (a1 < 4) {
      if (((*(char *)src == '\x04') || (*(char *)src == '\x05')) || (*(char *)src == '\x06')) {
        if (a1 == 1) {
          src = (long)*(uint *)((int)src + 10);
        }
        else if (a1 == 3) {
          uVar7 = 0x21ab;
          pNVar8 = reg_hi_half((Node *)src);
          src = (long)(int)(Node *)pNVar8;
        }
        else if (a1 == 2) {
          uVar7 = 0x21ab;
          pNVar8 = reg_lo_half((Node *)src);
          src = (long)(int)(Node *)pNVar8;
        }
        a1 = 5;
      }
      else if (*(char *)src == '\x02') {
        if (a1 == 3) {
          src = (long)*(int *)((int)src + 8);
        }
        else if (a1 != 4) {
          src = (long)*(int *)((int)src + 6);
        }
        a1 = 4;
      }
    }
  }
  if (opt_reg_reuse != 0) {
    if (2 < local_a) {
      if (local_12 == 0x33) {
override_jmp_104e_0406_case_8:
        iVar3 = regtrack_set_location(local_e,(Node *)dst);
        if ((iVar3 != 0) && (iVar3 = regtrack_find_location(), iVar3 != 0)) {
          local_e = 0x20;
          dst = (long)iVar3;
        }
        goto override_jmp_104e_0406_case_0;
      }
      if (local_12 < 0x34) {
        if (local_12 - 0x24U < 0xf) {
                    /* WARNING: Switch is manually overridden */
          uVar7 = 0x1000;
          switch((undefined4)*(undefined2 *)((local_12 - 0x24U) * 2 + 0x40b)) {
          case 0x10a2b:
            goto override_jmp_104e_0406_case_8;
          case 0x10a51:
            goto override_jmp_104e_0406_case_0;
          }
        }
      }
      else if (local_12 == 0x41) {
        if ((int)dst == 7) {
          dst = 3;
        }
        else if ((int)dst == 9) {
          dst = 5;
        }
        else if ((int)dst == 8) {
          dst = 6;
        }
        iVar3 = regtrack_set_location(3,(Node *)src);
        if ((iVar3 != 0) &&
           ((((regtrack_key.kind == regtrack[9].loc1.kind &&
              (regtrack_key.aux == regtrack[9].loc1.aux)) &&
             ((regtrack_key.node._2_2_ == regtrack[9].loc1.node._2_2_ &&
              ((Node *)regtrack_key.node == (Node *)regtrack[9].loc1.node)))) ||
            (((regtrack_key.kind == regtrack[9].loc2.kind &&
              (regtrack_key.aux == regtrack[9].loc2.aux)) &&
             ((regtrack_key.node._2_2_ == regtrack[9].loc2.node._2_2_ &&
              ((Node *)regtrack_key.node == (Node *)regtrack[9].loc2.node)))))))) {
          local_12 = 0x24;
          goto override_jmp_104e_0406_case_0;
        }
        regtrack[9].loc2.kind = 0;
        regtrack[9].loc1.kind = regtrack_key.kind;
        regtrack[9].loc1.aux = regtrack_key.aux;
        regtrack[9].loc1.node._2_2_ = regtrack_key.node._2_2_;
        regtrack[9].loc1.node._0_2_ = (Node *)regtrack_key.node;
        regtrack_set_location(a1,(Node *)src);
        iVar3 = (int)dst * 0x14;
        *(undefined2 *)(iVar3 + 0x2c) = 0;
        *(word *)(iVar3 + 0x24) = regtrack_key.kind;
        *(word *)(iVar3 + 0x26) = regtrack_key.aux;
        pNVar1 = (Node *)regtrack_key.node;
        *(undefined2 *)(iVar3 + 0x2a) = regtrack_key.node._2_2_;
        *(undefined2 *)(iVar3 + 0x28) = pNVar1;
      }
      else if (local_12 < 0x42) {
        if ((local_12 == 0x38) || (local_12 == 0x3a)) {
override_jmp_104e_0406_case_0:
          iVar3 = regtrack_set_location(a1,(Node *)src);
          if ((iVar3 != 0) && (iVar3 = regtrack_find_location(), iVar3 != 0)) {
            a1 = 5;
            src = (long)iVar3;
          }
        }
        else if (local_12 == 0x3c) goto override_jmp_104e_0406_case_8;
      }
      else if ((local_12 == 0x53) || (local_12 == 0x54)) goto override_jmp_104e_0406_case_0;
    }
    if (local_12 - 8U < 0x4d) {
                    /* WARNING: Switch is manually overridden */
      uVar7 = 0x1000;
      switch((undefined4)*(undefined2 *)((local_12 - 8U) * 2 + 0x5aa)) {
      case 0x10b24:
        regtrack_reset();
        break;
      case 0x10b2b:
        regtrack[1].loc1.kind = 0;
        regtrack[1].loc2.kind = 0;
        break;
      case 0x10b3a:
        regtrack[1].loc1.kind = 0;
        regtrack[1].loc2.kind = 0;
      case 0x10b46:
        regtrack[0].loc1.kind = 0;
        regtrack[0].loc2.kind = 0;
        break;
      case 0x10b55:
        iVar3 = regtrack_set_location(local_e,(Node *)dst);
        if (iVar3 != 0) {
          regtrack_forget_block(8);
        }
        break;
      case 0x10b72:
        iVar3 = regtrack_set_location(local_e,(Node *)dst);
        if (iVar3 != 0) {
          regtrack_forget_block(4);
        }
        break;
      case 0x10b8f:
        iVar3 = regtrack_set_location(local_e,(Node *)dst);
        if (iVar3 != 0) {
          regtrack_forget_block(10);
        }
        break;
      case 0x10bac:
        if (local_e == 0x20) {
          if (((a1 == 5) && (dst._2_2_ == src._2_2_)) && ((int)dst == (int)src)) {
            return;
          }
          local_c = local_c * 0x14;
          *(undefined2 *)(local_c + 0x24) = 0;
          *(undefined2 *)(local_c + 0x2c) = 0;
          *(undefined2 *)(*(int *)(local_c + 0x20) + 4) = 0;
          *(undefined2 *)(*(int *)(local_c + 0x20) + 0xc) = 0;
          *(undefined2 *)(*(int *)(local_c + 0x22) + 4) = 0;
          *(undefined2 *)(*(int *)(local_c + 0x22) + 0xc) = 0;
          if (local_a != 1) {
            if (a1 == 5) {
              *(undefined2 *)(local_c + 0x24) = *(undefined2 *)((int)src * 0x14 + 0x24);
              *(undefined2 *)(local_c + 0x26) = *(undefined2 *)((int)src * 0x14 + 0x26);
              uVar5 = *(undefined2 *)((int)src * 0x14 + 0x28);
              *(undefined2 *)(local_c + 0x2a) = *(undefined2 *)((int)src * 0x14 + 0x2a);
              *(undefined2 *)(local_c + 0x28) = uVar5;
              *(undefined2 *)(local_c + 0x2c) = *(undefined2 *)((int)src * 0x14 + 0x2c);
              *(undefined2 *)(local_c + 0x2e) = *(undefined2 *)((int)src * 0x14 + 0x2e);
              uVar5 = *(undefined2 *)((int)src * 0x14 + 0x30);
              *(undefined2 *)(local_c + 0x32) = *(undefined2 *)((int)src * 0x14 + 0x32);
              *(undefined2 *)(local_c + 0x30) = uVar5;
            }
            else {
              regtrack_set_location(a1,(Node *)src);
              *(word *)(local_c + 0x24) = regtrack_key.kind;
              *(word *)(local_c + 0x26) = regtrack_key.aux;
              pNVar1 = (Node *)regtrack_key.node;
              *(undefined2 *)(local_c + 0x2a) = regtrack_key.node._2_2_;
              *(undefined2 *)(local_c + 0x28) = pNVar1;
            }
          }
        }
        else {
          iVar3 = regtrack_set_location(local_e,(Node *)dst);
          if (iVar3 != 0) {
            if (a1 != 5) goto LAB_104e_08b0;
            iVar3 = (int)src * 0x14;
            if ((((*(word *)(iVar3 + 0x24) == regtrack_key.kind) &&
                 (*(word *)(iVar3 + 0x26) == regtrack_key.aux)) &&
                (*(int *)(iVar3 + 0x2a) == regtrack_key.node._2_2_)) &&
               ((Node *)*(int *)(iVar3 + 0x28) == (Node *)regtrack_key.node)) {
              return;
            }
            if (((*(word *)(iVar3 + 0x2c) == regtrack_key.kind) &&
                (*(word *)(iVar3 + 0x2e) == regtrack_key.aux)) &&
               ((*(int *)(iVar3 + 0x32) == regtrack_key.node._2_2_ &&
                ((Node *)*(int *)(iVar3 + 0x30) == (Node *)regtrack_key.node)))) {
              return;
            }
            regtrack_forget_location(local_a);
            *(word *)(iVar3 + 0x2c) = regtrack_key.kind;
            *(word *)(iVar3 + 0x2e) = regtrack_key.aux;
            pNVar1 = (Node *)regtrack_key.node;
            *(undefined2 *)(iVar3 + 0x32) = regtrack_key.node._2_2_;
            *(undefined2 *)(iVar3 + 0x30) = pNVar1;
          }
        }
        break;
      case 0x10d7a:
        if (local_e == 0x20) {
          local_c = local_c * 0x14;
          *(undefined2 *)(local_c + 0x24) = 0;
          *(undefined2 *)(local_c + 0x2c) = 0;
          *(undefined2 *)(*(int *)(local_c + 0x20) + 4) = 0;
          *(undefined2 *)(*(int *)(local_c + 0x20) + 0xc) = 0;
          *(undefined2 *)(*(int *)(local_c + 0x22) + 4) = 0;
          *(undefined2 *)(*(int *)(local_c + 0x22) + 0xc) = 0;
        }
        else {
          iVar3 = regtrack_set_location(local_e,(Node *)dst);
          if (iVar3 != 0) {
LAB_104e_08b0:
            regtrack_forget_location(local_a);
          }
        }
      }
    }
  }
  if (local_12 == 0x50) {
    local_a = 1;
    local_12 = 0x33;
override_jmp_104e_0908_case_15:
    if (((local_e == 0x20) && (a1 == 4)) && ((int)src == 0 && src._2_2_ == 0)) {
      local_12 = 0x32;
      a1 = 5;
      src = dst;
    }
    goto override_jmp_104e_0908_case_1;
  }
  if (0x50 < local_12) {
    if (4 < local_12 - 0x51U) goto override_jmp_104e_0908_case_1;
                    /* WARNING: Switch is manually overridden */
    uVar7 = 0x1000;
    switch((undefined4)*(undefined2 *)((local_12 - 0x51U) * 2 + 0x941)) {
    case 0x10e75:
      local_a = 1;
      local_12 = 0x24;
      goto override_jmp_104e_0908_case_0;
    case 0x10ed6:
      local_a = 1;
      local_12 = 0x34;
      break;
    case 0x10ee3:
      local_a = 1;
      local_12 = 0x3c;
      break;
    case 0x10fd3:
      local_12 = 0x2f;
      break;
    case 0x10fda:
      local_12 = 0x30;
    }
    goto override_jmp_104e_0908_case_1;
  }
  if (0xf < local_12 - 0x24U) goto override_jmp_104e_0908_case_1;
                    /* WARNING: Switch is manually overridden */
  uVar7 = 0x1000;
  switch((undefined4)*(undefined2 *)((local_12 - 0x24U) * 2 + 0x90d)) {
  case 0x10e2b:
    sp_offset = sp_offset - 2;
    break;
  case 0x10e33:
    sp_offset = sp_offset + 2;
    break;
  case 0x10e45:
    goto override_jmp_104e_0908_case_15;
  case 0x10e7f:
override_jmp_104e_0908_case_0:
    uVar7 = 0x1000;
    if ((((local_e == 0x20) && (a1 == 5)) && (dst._2_2_ == src._2_2_)) && ((int)dst == (int)src)) {
      return;
    }
    if (((local_e == 0x20) && (a1 == 4)) && ((local_a != 1 && ((int)src == 0 && src._2_2_ == 0)))) {
      local_12 = 0x34;
      src = dst;
      a1 = 5;
    }
    break;
  case 0x10ef0:
    if (a1 != 4) break;
    if ((int)src != 1) {
      if ((((int)src == 2) && (local_e == 0x20)) &&
         (((dst._2_2_ != 0 || ((int)dst != 0x19)) && (2 < local_a)))) {
        insn_operand_effects(0x4cd6,0x20,(Node *)dst);
        insn_src.kind = 0;
        (*(void *)backend.emit_insn)(0x1000,local_a,0x2e);
        (*(void *)backend.emit_insn)(0x1000,local_a,0x2e);
        return;
      }
      if ((int)src != -1) break;
LAB_104e_0a96:
      a1 = 0;
      local_12 = 0x2d;
      break;
    }
    goto LAB_104e_0a1e;
  case 0x10f5f:
    if ((local_12 != 0x30) || (a1 != 4)) break;
    if ((int)src == 1) goto LAB_104e_0a96;
    if (((((int)src == 2) && (local_e == 0x20)) && ((dst._2_2_ != 0 || ((int)dst != 0x19)))) &&
       (2 < local_a)) {
      insn_operand_effects(0x4cd6,0x20,(Node *)dst);
      insn_src.kind = 0;
      (*(void *)backend.emit_insn)(0x1000,local_a,0x2d);
      (*(void *)backend.emit_insn)(0x1000,local_a,0x2d);
      return;
    }
    if ((int)src != -1) break;
LAB_104e_0a1e:
    a1 = 0;
    local_12 = 0x2e;
  }
override_jmp_104e_0908_case_1:
  insn_operand_effects(0x4cd6,local_e,(Node *)dst);
  insn_operand_effects(0x4ce0,a1,(Node *)src);
  (*(void *)backend.emit_insn)(uVar7,local_a,local_12);
  return;
}


/* ---- regtrack_forget_block @ 104e:0b2f  [inferred] ---- */
/* Invalidates a block word by word. */

/* Invalidates a block word by word. */

void regtrack_forget_block(int a1)

{
  do {
    regtrack_forget_location(5);
    a1 = a1 + -2;
    regtrack_key.aux = regtrack_key.aux + 2;
  } while (0 < a1);
  return;
}


/* ---- insn_operand_effects @ 104e:0b4e  [inferred] ---- */
/* Fills a 10-byte descriptor of the registers an instruction reads/writes (switch table 3420:0B7E). */

/* Fills a 10-byte descriptor of the registers an instruction reads/writes (switch table 3420:0B7E).
    */

void insn_operand_effects(int a1,int a2,Node *n)

{
  char cVar1;
  NodeOp NVar2;
  undefined2 uVar3;
  undefined2 uVar4;
  
  setmem((void *)CONCAT22(0x3420,a1),10,'\0');
  if (0x1f < a2 - 1U) {
    return;
  }
                    /* WARNING: Switch is manually overridden */
  uVar3 = (undefined2)((ulong)n >> 0x10);
  switch((undefined4)*(undefined2 *)((a2 - 1U) * 2 + 0xb7e)) {
  case 0x1109e:
    *(undefined1 *)a1 = 1;
    *(undefined1 *)(a1 + 3) = n._0_1_;
    break;
  case 0x110aa:
    *(undefined1 *)a1 = 4;
    *(undefined2 *)(a1 + 4) = (Node *)n;
    break;
  case 0x110b6:
    *(undefined1 *)a1 = 2;
    *(undefined2 *)(a1 + 4) = *(undefined2 *)&((Node *)n)->right;
    goto LAB_104e_0ca5;
  case 0x110c6:
    *(undefined1 *)a1 = 3;
LAB_104e_0ca5:
    uVar4 = (undefined2)((ulong)n >> 0x10);
    uVar3 = *(undefined2 *)&((Node *)n)->left;
    *(undefined2 *)(a1 + 8) = *(undefined2 *)((int)&((Node *)n)->left + 2);
    *(undefined2 *)(a1 + 6) = uVar3;
    break;
  case 0x110cc:
    *(undefined2 *)(a1 + 4) = 2;
  case 0x110d1:
    cVar1 = *(char *)((int)&((Node *)n)->type + 2);
    if ((cVar1 != '\0') && (cVar1 != '\v')) {
      *(char *)(a1 + 1) = cVar1;
    }
    NVar2 = n->op;
    if (NVar2 == OP_08) {
LAB_104e_0c7a:
      *(int *)(a1 + 4) = *(int *)(a1 + 4) + *(int *)&((Node *)n)->right;
      *(undefined1 *)(a1 + 3) = 0x18;
      *(undefined1 *)(a1 + 1) = 0;
    }
    else if ((char)NVar2 < '\t') {
      if (NVar2 == OP_GLOBAL) {
        uVar4 = *(undefined2 *)&((Node *)n)->left;
        *(undefined2 *)(a1 + 8) = *(undefined2 *)((int)&((Node *)n)->left + 2);
        *(undefined2 *)(a1 + 6) = uVar4;
        *(int *)(a1 + 4) = *(int *)(a1 + 4) + *(int *)&((Node *)n)->right;
      }
      else {
        if (NVar2 == OP_ICONST) {
          *(undefined1 *)a1 = 4;
          if ((a2 == 3) || (a2 == 0x18)) {
            *(undefined2 *)(a1 + 4) = *(undefined2 *)((int)&((Node *)n)->left + 2);
            return;
          }
          *(undefined2 *)(a1 + 4) = *(undefined2 *)&((Node *)n)->left;
          return;
        }
        if (NVar2 == OP_AUTO) goto LAB_104e_0c7a;
      }
    }
    else if (NVar2 == OP_DEREF) {
                    /* WARNING: Load size is inaccurate */
      operand_collect_regs
                (a1,(Node *)CONCAT22(*(undefined2 *)((int)&((Node *)n)->left + 2),((Node *)n)->left)
                );
    }
    else if (NVar2 == OP_ADDR) {
      *(undefined1 *)a1 = 2;
      n = ((Node *)n)->left;
      *(int *)(a1 + 4) = *(int *)(a1 + 4) + *(int *)&((Node *)n)->right;
      goto LAB_104e_0ca5;
    }
    *(undefined1 *)a1 = 5;
  }
  return;
}


/* ---- operand_collect_regs @ 104e:0cd2  [inferred] ---- */
/* Recursive: registers used by an operand tree. */

/* Recursive: registers used by an operand tree. */

void operand_collect_regs(int a1,Node *n)

{
  NodeOp NVar1;
  undefined2 uVar2;
  Node *pNVar3;
  uint uVar4;
  Node *pNVar5;
  undefined2 uVar6;
  
  NVar1 = n->op;
  pNVar5 = (Node *)n;
  uVar6 = (undefined2)((ulong)n >> 0x10);
  if (NVar1 != OP_LABEL) {
    if ('\x05' < (char)NVar1) {
      if (NVar1 == OP_ADD) {
                    /* WARNING: Load size is inaccurate */
        operand_collect_regs
                  (a1,(Node *)CONCAT22(*(undefined2 *)((int)&pNVar5->left + 2),pNVar5->left));
                    /* WARNING: Load size is inaccurate */
        operand_collect_regs
                  (a1,(Node *)CONCAT22(*(undefined2 *)((int)&pNVar5->right + 2),pNVar5->right));
        return;
      }
      if (NVar1 != OP_ADDR) {
        return;
      }
      pNVar3 = pNVar5->left;
      uVar6 = (undefined2)((ulong)pNVar3 >> 0x10);
      pNVar5 = (Node *)pNVar3;
      *(int *)(a1 + 4) = *(int *)(a1 + 4) + *(int *)&pNVar5->right;
      if (pNVar3->op == OP_GLOBAL) {
        uVar2 = *(undefined2 *)&pNVar5->left;
        *(undefined2 *)(a1 + 8) = *(undefined2 *)((int)&pNVar5->left + 2);
        *(undefined2 *)(a1 + 6) = uVar2;
        return;
      }
      *(undefined1 *)(a1 + 3) = 0x18;
      return;
    }
    if (NVar1 == OP_ICONST) {
      *(int *)(a1 + 4) = *(int *)(a1 + 4) + *(int *)&pNVar5->left;
      return;
    }
    if (NVar1 != OP_REGVAR) {
      return;
    }
  }
  uVar4 = *(int *)&pNVar5->right - 3;
  if (uVar4 < 7) {
                    /* WARNING: Switch is manually overridden */
    switch((undefined4)*(undefined2 *)(uVar4 * 2 + 0xd2c)) {
    case 0x1121a:
      *(undefined1 *)(a1 + 3) = 3;
      break;
    case 0x11220:
      *(undefined1 *)(a1 + 2) = 5;
      break;
    case 0x11226:
      *(undefined1 *)(a1 + 2) = 6;
    }
  }
  return;
}


/* ---- regtrack_set_location @ 104e:0d9f  [verified] ---- */
/* Sets the current location descriptor from an operand (global/auto/label), or clears it. */

/* Sets the current location descriptor from an operand (global/auto/label), or clears it. */

int regtrack_set_location(int a1,Node *n)

{
  undefined2 uVar1;
  
  if (a1 != 6) {
    if (a1 < 7) {
      if (a1 == 0) {
        regtrack_key.kind = 0;
        return 0;
      }
      if (a1 == 4) {
        regtrack_key.kind = 2;
        regtrack_key.aux = (word)(Node *)n;
        regtrack_key.node._0_2_ = (Node *)0x0;
        regtrack_key.node._2_2_ = 0;
        return 1;
      }
      if (a1 == 5) {
        regtrack_key.kind = 0;
        return 0;
      }
    }
    else {
      if (a1 == 7) {
        regtrack_key.kind = 0;
        return 0;
      }
      if (a1 == 0x20) {
        regtrack_key.kind = 0;
        return 0;
      }
    }
    uVar1 = (undefined2)((ulong)n >> 0x10);
    if (((*(byte *)((int)&((Node *)n)->type + 1) & 0x80) == 0) &&
       (((regtrack_key.kind = (word)(char)n->op, regtrack_key.kind == 1 || (regtrack_key.kind == 7))
        || (regtrack_key.kind == 8)))) {
      regtrack_key.aux = *(word *)&((Node *)n)->right;
      if ((a1 == 3) || (a1 == 0x18)) {
        regtrack_key.aux = regtrack_key.aux + 2;
      }
      regtrack_key.node._0_2_ = (Node *)((Node *)n)->left;
      regtrack_key.node._2_2_ = (int)((ulong)((Node *)n)->left >> 0x10);
      return 1;
    }
  }
  regtrack_key.kind = 0;
  return 0;
}


/* ---- gen_op @ 104e:0e53  [verified] ---- */
/* gen_insn wrapper, form C0. */

/* gen_insn wrapper, form C0. */

void __stdcall16far gen_op(Insn insn)

{
  gen_insn(0xc0,(long)(int)insn,0,0);
  return;
}


/* ---- gen_op_r @ 104e:0e6e  [verified] ---- */
/* gen_insn wrapper, form E0. */

/* gen_insn wrapper, form E0. */

void __stdcall16far gen_op_r(Insn insn,int reg)

{
  gen_insn(0xe0,(long)(int)insn,(long)reg,0);
  return;
}


/* ---- gen_op_n @ 104e:0e8d  [verified] ---- */
/* gen_insn wrapper, form C8. */

/* gen_insn wrapper, form C8. */

void __stdcall16far gen_op_n(Insn insn,Node *dst)

{
  gen_insn(200,(long)(int)insn,(long)dst,0);
  return;
}


/* ---- gen_op_r_r @ 104e:0eac  [verified] ---- */
/* gen_insn wrapper, form E5. */

/* gen_insn wrapper, form E5. */

void __stdcall16far gen_op_r_r(Insn insn,int dst,int src)

{
  gen_insn(0xe5,(long)(int)insn,(long)dst,(long)src);
  return;
}


/* ---- gen_op_r_n @ 104e:0ecd  [verified] ---- */
/* gen_insn wrapper, form E1. */

/* gen_insn wrapper, form E1. */

void __stdcall16far gen_op_r_n(Insn insn,int dst,Node *src)

{
  gen_insn(0xe1,(long)(int)insn,(long)dst,(long)src);
  return;
}


/* ---- gen_op_r_nhi @ 104e:0eee  [verified] ---- */
/* gen_insn wrapper, form E3. */

/* gen_insn wrapper, form E3. */

void __stdcall16far gen_op_r_nhi(Insn insn,int dst,Node *src)

{
  gen_insn(0xe3,(long)(int)insn,(long)dst,(long)src);
  return;
}


/* ---- gen_op_nlo_nlo @ 104e:0f0f  [verified] ---- */
/* gen_insn wrapper, form D2. */

/* gen_insn wrapper, form D2. */

void __stdcall16far gen_op_nlo_nlo(Insn insn,Node *dst,Node *src)

{
  gen_insn(0xd2,(long)(int)insn,(long)dst,(long)src);
  return;
}


/* ---- gen_op_nlo @ 104e:0f30  [verified] ---- */
/* gen_insn wrapper, form D0. */

/* gen_insn wrapper, form D0. */

void __stdcall16far gen_op_nlo(Insn insn,Node *dst)

{
  gen_insn(0xd0,(long)(int)insn,(long)dst,0);
  return;
}


/* ---- gen_op_nhi @ 104e:0f4f  [verified] ---- */
/* gen_insn wrapper, form D8. */

/* gen_insn wrapper, form D8. */

void __stdcall16far gen_op_nhi(Insn insn,Node *dst)

{
  gen_insn(0xd8,(long)(int)insn,(long)dst,0);
  return;
}


/* ---- gen_op_nhi_nhi @ 104e:0f6e  [verified] ---- */
/* gen_insn wrapper, form DB. */

/* gen_insn wrapper, form DB. */

void __stdcall16far gen_op_nhi_nhi(Insn insn,Node *dst,Node *src)

{
  gen_insn(0xdb,(long)(int)insn,(long)dst,(long)src);
  return;
}


/* ---- gen_arith @ 104e:0f8f  [verified] ---- */
/* gen_insn wrapper, form 49: mnemonic chosen from the operator node. */

/* gen_insn wrapper, form 49: mnemonic chosen from the operator node. */

void __stdcall16far gen_arith(Node *opnode,Node *dst,Node *src)

{
  gen_insn(0x49,(long)opnode,(long)dst,(long)src);
  return;
}


/* ---- gen_op_r_nlo @ 104e:0fb0  [verified] ---- */
/* gen_insn wrapper, form E2. */

/* gen_insn wrapper, form E2. */

void __stdcall16far gen_op_r_nlo(Insn insn,int dst,Node *src)

{
  gen_insn(0xe2,(long)(int)insn,(long)dst,(long)src);
  return;
}


/* ---- gen_op_r_i @ 104e:0fd1  [verified] ---- */
/* gen_insn wrapper, form E4. */

/* gen_insn wrapper, form E4. */

void __stdcall16far gen_op_r_i(Insn insn,int dst,int imm)

{
  gen_insn(0xe4,(long)(int)insn,(long)dst,(long)imm);
  return;
}


/* ---- gen_op_n_r @ 104e:0ff2  [verified] ---- */
/* gen_insn wrapper, form CD. */

/* gen_insn wrapper, form CD. */

void __stdcall16far gen_op_n_r(Insn insn,Node *dst,int src)

{
  gen_insn(0xcd,(long)(int)insn,(long)dst,(long)src);
  return;
}


/* ---- gen_op_n_n @ 104e:1013  [verified] ---- */
/* gen_insn wrapper, form C9. */

/* gen_insn wrapper, form C9. */

void __stdcall16far gen_op_n_n(Insn insn,Node *dst,Node *src)

{
  gen_insn(0xc9,(long)(int)insn,(long)dst,(long)src);
  return;
}


/* ---- gen_op_n_i @ 104e:1034  [verified] ---- */
/* gen_insn wrapper, form CC. */

/* gen_insn wrapper, form CC. */

void __stdcall16far gen_op_n_i(Insn insn,Node *dst,int imm)

{
  gen_insn(0xcc,(long)(int)insn,(long)dst,(long)imm);
  return;
}

