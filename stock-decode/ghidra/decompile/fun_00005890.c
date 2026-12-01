/* Ghidra decompile — DS03 stock V9.76E, base 0x0
 * Function: FUN_00005890  entry: 0x00005890
 * Size: 160 bytes   Signature: undefined FUN_00005890(void)
 */

undefined4 FUN_00005890(int param_1,uint param_2)

{
  uint uVar1;
  undefined4 local_14;
  
  local_14 = 0;
  uVar1 = param_2 & 0x80a;
  if (uVar1 != 0) {
    if ((int)((uVar1 >> 8) * 0x10000000) < 0) {
      local_14 = 0x1b59;
    }
    else if ((int)((param_2 & 10) * 0x10000000) < 0) {
      local_14 = 0x1b5a;
    }
    else if ((int)((param_2 & 10) * 0x40000000) < 0) {
      local_14 = 0x1b5b;
    }
    else {
      FUN_0000a408(s_false_0001bc70,s_______Device_MIMXRT1052_drivers__0001bdf6,0xe9);
    }
    FUN_00005930(param_1,uVar1);
    *(uint *)(param_1 + 0xbc) = *(uint *)(param_1 + 0xbc) | 1;
    *(uint *)(param_1 + 0xb8) = *(uint *)(param_1 + 0xb8) | 1;
  }
  return local_14;
}


