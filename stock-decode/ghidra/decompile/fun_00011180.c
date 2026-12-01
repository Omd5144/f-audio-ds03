/* Ghidra decompile — DS03 stock V9.76E, base 0x0
 * Function: FUN_00011180  entry: 0x00011180
 * Size: 78 bytes   Signature: undefined FUN_00011180(void)
 */

byte * FUN_00011180(byte *param_1,uint param_2,uint param_3)

{
  uint uVar1;
  byte *local_8;
  byte *local_4;
  
  local_8 = param_1;
  if (param_1 == (byte *)0x0) {
LAB_000111c2:
    local_4 = (byte *)0x0;
  }
  else {
    for (; (uVar1 = (uint)*local_8, uVar1 != param_2 && (uVar1 != param_3)); local_8 = local_8 + 1)
    {
      if (uVar1 == 0) goto LAB_000111c2;
    }
    local_4 = local_8;
  }
  return local_4;
}


