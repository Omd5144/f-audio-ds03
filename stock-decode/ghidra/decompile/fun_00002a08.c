/* Ghidra decompile — DS03 stock V9.76E, base 0x0
 * Function: FUN_00002a08  entry: 0x00002a08
 * Size: 36 bytes   Signature: undefined FUN_00002a08(void)
 */

undefined8 FUN_00002a08(uint param_1,uint param_2,uint param_3)

{
  uint uVar1;
  int iVar2;
  
  if ((int)param_3 < 0x20) {
    iVar2 = (int)param_2 >> (param_3 & 0xff);
    uVar1 = param_1 >> (param_3 & 0xff) | param_2 << (0x20 - param_3 & 0xff);
  }
  else {
    uVar1 = (int)param_2 >> (param_3 - 0x20 & 0xff);
    iVar2 = (int)(param_2 | uVar1) >> 0x1f;
  }
  return CONCAT44(iVar2,uVar1);
}


