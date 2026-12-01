/* Ghidra decompile — DS03 stock V9.76E, base 0x0
 * Function: FUN_00009550  entry: 0x00009550
 * Size: 254 bytes   Signature: undefined FUN_00009550(void)
 */

undefined4 FUN_00009550(int param_1,byte *param_2,undefined4 *param_3)

{
  ushort uVar1;
  byte bVar2;
  uint local_28;
  undefined4 local_14;
  undefined4 local_4;
  
  if ((((int)((uint)*param_2 * 0x1000000) < 0) && (*(short *)(param_2 + 6) == 2)) &&
     (*(short *)(param_2 + 2) == 0)) {
    local_14 = 0xffffffff;
    bVar2 = *param_2 & 0x1f;
    if ((*param_2 & 0x1f) == 0) {
      *(ushort *)*param_3 = (short)*(char *)(param_1 + 0xda) | (short)*(char *)(param_1 + 0xd9) << 1
      ;
      local_14 = 2;
    }
    else if (bVar2 == 1) {
      *(ushort *)*param_3 = 0;
      local_14 = 2;
    }
    else if (bVar2 == 2) {
      uVar1 = *(ushort *)(param_2 + 4);
      local_28 = uVar1 & 0x8f;
      if ((int)(local_28 * 0x1000000) < 0) {
        local_28 = 0x10000 << (uVar1 & 0xf);
      }
      else {
        local_28 = 1 << local_28;
      }
      if (((*(char *)(param_1 + 0xdb) != '\0') || ((uVar1 & 0xf) == 0)) &&
         ((*(uint *)(param_1 + 0xa0) & local_28) != 0)) {
        *(ushort *)*param_3 = (ushort)((*(uint *)(param_1 + 0xa4) & local_28) != 0);
        local_14 = 2;
      }
    }
    local_4 = local_14;
  }
  else {
    local_4 = 0xffffffff;
  }
  return local_4;
}


