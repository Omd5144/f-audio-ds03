/* Ghidra decompile — DS03 stock V9.76E, base 0x0
 * Function: FUN_00011418  entry: 0x00011418
 * Size: 96 bytes   Signature: undefined FUN_00011418(void)
 */

undefined4 FUN_00011418(int param_1,byte *param_2,undefined4 *param_3)

{
  undefined4 local_4;
  
  if (((((int)((uint)*param_2 * 0x1000000) < 0) && ((*param_2 & 0x1f) == 1)) &&
      (*(short *)(param_2 + 2) == 0)) &&
     (*(ushort *)(param_2 + 4) < (ushort)*(byte *)(param_1 + 0x170))) {
    *(undefined1 *)*param_3 = *(undefined1 *)(param_1 + (uint)*(ushort *)(param_2 + 4) + 0x178);
    local_4 = 1;
  }
  else {
    local_4 = 0xffffffff;
  }
  return local_4;
}


