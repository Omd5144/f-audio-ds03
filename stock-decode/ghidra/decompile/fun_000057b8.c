/* Ghidra decompile — DS03 stock V9.76E, base 0x0
 * Function: FUN_000057b8  entry: 0x000057b8
 * Size: 214 bytes   Signature: undefined FUN_000057b8(void)
 */

void FUN_000057b8(uint *param_1,uint *param_2)

{
  bool bVar1;
  uint uVar2;
  code *UNRECOVERED_JUMPTABLE;
  uint uStack_14;
  uint local_10;
  
  bVar1 = true;
  uVar2 = (*param_1 & 0x3f) >> 4;
  if (uVar2 < 3) {
    bVar1 = true;
  }
  else if (uVar2 == 3) {
    bVar1 = (param_2[1] & 1) != 0;
  }
  else {
    UNRECOVERED_JUMPTABLE = (code *)0x581a;
    FUN_0000a408(s_false_0001bc70,s_______Device_MIMXRT1052_drivers__0001bdf6,0xb0);
  }
  if (bVar1) {
    local_10 = 0x100;
  }
  else if (*param_2 < 100000000) {
    uVar2 = (uint)*(byte *)((int)param_2 + 0x12) * 1000;
    uStack_14 = uVar2 / 0x4b;
    if (uStack_14 * 0x4b < uVar2) {
      uStack_14 = uStack_14 + 1;
    }
    local_10 = (uStack_14 & 0x3f) << 9 | 0x100;
  }
  else {
    local_10 = 0x79;
  }
                    /* WARNING: Could not recover jumptable at 0x0000588c. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*UNRECOVERED_JUMPTABLE)(local_10);
  return;
}


