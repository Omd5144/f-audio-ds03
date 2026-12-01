/* Ghidra decompile — DS03 stock V9.76E, base 0x0
 * Function: FUN_0000c730  entry: 0x0000c730
 * Size: 282 bytes   Signature: undefined FUN_0000c730(void)
 */

undefined1 FUN_0000c730(byte *param_1,int *param_2)

{
  uint uVar1;
  byte *pbVar2;
  int local_10;
  byte *local_8;
  undefined1 local_1;
  
  if (param_1 == (byte *)0x0) {
    local_1 = 0;
  }
  else {
    local_10 = 0;
    local_8 = param_1;
    if ((*param_1 == 0x30) && ((param_1[1] == 0x78 || (param_1[1] == 0x58)))) {
      local_8 = param_1 + 2;
      while( true ) {
        pbVar2 = local_8 + 1;
        uVar1 = (uint)*local_8;
        if (uVar1 == 0) break;
        local_8 = pbVar2;
        if ((uVar1 < 0x30) || (0x39 < uVar1)) {
          if ((uVar1 < 0x41) || (0x46 < uVar1)) {
            if ((uVar1 < 0x61) || (0x66 < uVar1)) {
              return 0;
            }
            local_10 = uVar1 + local_10 * 0x10 + -0x57;
          }
          else {
            local_10 = uVar1 + local_10 * 0x10 + -0x37;
          }
        }
        else {
          local_10 = uVar1 + local_10 * 0x10 + -0x30;
        }
      }
    }
    else {
      while( true ) {
        uVar1 = (uint)*local_8;
        if (uVar1 == 0) break;
        if ((uVar1 < 0x30) || (0x39 < uVar1)) {
          return 0;
        }
        local_10 = uVar1 + local_10 * 10 + -0x30;
        local_8 = local_8 + 1;
      }
    }
    if (param_2 != (int *)0x0) {
      *param_2 = local_10;
    }
    local_1 = 1;
  }
  return local_1;
}


