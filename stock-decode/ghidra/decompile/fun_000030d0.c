/* Ghidra decompile — DS03 stock V9.76E, base 0x0
 * Function: FUN_000030d0  entry: 0x000030d0
 * Size: 450 bytes   Signature: undefined FUN_000030d0(void)
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined1 FUN_000030d0(uint param_1)

{
  uint uVar1;
  undefined *puVar2;
  uint local_14;
  undefined1 local_9;
  
  if ((((param_1 * -0x485cd7b9 >> 7 | param_1 * -0x72000000) < 0x15d87) ||
      ((undefined1 *)(param_1 * -0x2c41da0f >> 2 | param_1 * 0x40000000) < &LAB_00017c70)) ||
     ((param_1 * 0x26e978d5 >> 8 | param_1 * -0x2b000000) < 0x20c4a)) {
    uVar1 = FUN_00004218(0x15);
    if ((((uVar1 != 0x2ee00000) && (uVar1 != 0x2b110000)) ||
        ((uVar1 == 0x2b110000 && ((param_1 * -0x485cd7b9 >> 7 | param_1 * -0x72000000) < 0x15d87))))
       || ((local_14 = uVar1, uVar1 == 0x2ee00000 &&
           ((undefined1 *)(param_1 * -0x2c41da0f >> 2 | param_1 * 0x40000000) < &LAB_00017c70)))) {
      puVar2 = &DAT_0001b664;
      if ((undefined1 *)(param_1 * -0x2c41da0f >> 2 | param_1 * 0x40000000) < &LAB_00017c70) {
        puVar2 = &DAT_0001b654;
      }
      FUN_00004c10(puVar2);
      local_14 = FUN_00004218(0x15);
      FUN_00018e44(s_audio_clk____d__>__d_0001c56b,uVar1,local_14);
    }
    FUN_000051d0(0x80007320,0);
    uVar1 = local_14 / param_1 >> 1;
    if (uVar1 < 8) {
      FUN_000050b0(0x8000e928,uVar1 - 1);
      FUN_000050b0(0x8000f928,0);
    }
    else {
      FUN_000050b0(0x8000e928,7);
      FUN_000050b0(0x8000f928,((int)uVar1 >> 3) + -1);
    }
    _DAT_400ac004 = _DAT_400ac004 & 0xffefffff;
    local_9 = 1;
  }
  else {
    local_9 = 0;
  }
  return local_9;
}


