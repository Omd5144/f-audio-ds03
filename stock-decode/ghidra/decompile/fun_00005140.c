/* Ghidra decompile — DS03 stock V9.76E, base 0x0
 * Function: FUN_00005140  entry: 0x00005140
 * Size: 138 bytes   Signature: undefined FUN_00005140(void)
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00005140(uint param_1,uint param_2)

{
  uint uVar1;
  uint uVar2;
  uint uVar3;
  
  uVar1 = param_1 >> 0x1a;
  uVar2 = (param_1 & 0x3ffffff) >> 0xd;
  uVar3 = (param_1 & 0x1fff) >> 8;
  *(uint *)(param_1 & 0xff | 0x400fc000) =
       (*(uint *)(param_1 & 0xff | 0x400fc000) & ~(uVar2 << uVar3)) + ((param_2 & uVar2) << uVar3);
  if (0x20 < uVar1) {
    FUN_0000a408(s_busyShift_<__CCM_NO_BUSY_WAIT_0001c09b,
                 s_______Device_MIMXRT1052_drivers__0001bce4,0x569);
  }
  if (uVar1 != 0x20) {
    do {
    } while ((_DAT_400fc048 >> uVar1 & 1) != 0);
  }
  return;
}


