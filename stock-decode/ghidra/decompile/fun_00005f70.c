/* Ghidra decompile — DS03 stock V9.76E, base 0x0
 * Function: FUN_00005f70  entry: 0x00005f70
 * Size: 448 bytes   Signature: undefined FUN_00005f70(void)
 */

void FUN_00005f70(uint *param_1,int param_2,byte param_3)

{
  int iVar1;
  uint local_18;
  
  do {
    iVar1 = FUN_00005970(param_1);
  } while (iVar1 == 0);
  param_1[param_3 + 0x18] = *(uint *)(param_2 + 8);
  param_1[param_3 + 0x1c] =
       ((*(byte *)(param_2 + 0xc) & 1) << 0xf | (uint)*(ushort *)(param_2 + 0xe) << 0x10 |
       (*(byte *)(param_2 + 0x10) & 0x1f) << 5) + (*(byte *)(param_2 + 0x11) & 0x1f) |
       (*(byte *)(param_2 + 0x13) & 0xf) << 0xb | (*(byte *)(param_2 + 0x14) & 1) << 10;
  local_18 = param_1[param_3 + 0x20] & 0x80001010 |
             (*(ushort *)(param_2 + 0x1a) & 0xfff) << 0x10 | (*(byte *)(param_2 + 0x19) & 7) << 0x1c
  ;
  if (*(char *)(param_2 + 0x16) != '\0') {
    local_18 = local_18 |
               (uint)(ushort)((ushort)*(byte *)(param_2 + 0x16) * 0x2000 + 0xe000) |
               (*(byte *)(param_2 + 0x15) & 0xf) << 8;
  }
  if (*(char *)(param_2 + 0x18) != '\0') {
    local_18 = local_18 |
               (uint)(byte)(*(char *)(param_2 + 0x18) * ' ' - 0x20) +
               (*(byte *)(param_2 + 0x17) & 0xf);
  }
  param_1[param_3 + 0x20] = local_18;
  FUN_00006288(param_1,param_2,param_3);
  *param_1 = *param_1 | 2;
  if ((*(byte *)(param_2 + 0x1c) & 1) == 0) {
    param_1[0x25] = param_1[0x25] | 1;
  }
  else {
    param_1[0x25] = param_1[0x25] & 0xfffffffe;
  }
  if (param_3 >> 1 == 0) {
    param_1[0x25] = param_1[0x25] & 0xfffffffb;
    param_1[0x25] = param_1[0x25] | (*(byte *)(param_2 + 0x1c) & 1) << 2;
  }
  else {
    param_1[0x25] = param_1[0x25] & 0xfffffff7;
    param_1[0x25] = param_1[0x25] | (*(byte *)(param_2 + 0x1c) & 1) << 3;
  }
  *param_1 = *param_1 & 0xfffffffd;
  do {
    iVar1 = FUN_00005970(param_1);
  } while (iVar1 == 0);
  return;
}


