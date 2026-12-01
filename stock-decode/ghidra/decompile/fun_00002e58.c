/* Ghidra decompile — DS03 stock V9.76E, base 0x0
 * Function: FUN_00002e58  entry: 0x00002e58
 * Size: 372 bytes   Signature: undefined FUN_00002e58(void)
 */

int FUN_00002e58(int param_1,undefined1 *param_2)

{
  undefined1 uVar1;
  undefined1 uVar2;
  int iVar3;
  uint uVar4;
  int iVar5;
  uint uVar6;
  undefined1 uStack_29;
  uint local_24;
  int local_1c;
  uint local_18;
  undefined1 *local_10;
  
  iVar3 = 96000;
  if (*(short *)(param_1 + 0x168) == 8000) {
    iVar3 = 0xbb800;
  }
  local_1c = 0;
  uVar6 = *(uint *)(*(int *)(param_1 + 0xe0) + 0x10);
  local_24 = 0;
  for (local_18 = 0;
      (local_18 < 0xc && (uVar4 = *(uint *)(&DAT_0001b610 + local_18 * 4), (int)uVar4 <= iVar3));
      local_18 = local_18 + 1) {
    if (((uVar6 >> (local_18 & 0xff) & 1) != 0) && (local_1c = local_1c + 1, local_24 < uVar4)) {
      local_24 = uVar4;
    }
  }
  FUN_00018e44(s_USB_ADC_max_sample_rate____d_0001c515,local_24);
  *param_2 = (char)local_1c;
  param_2[1] = (char)((uint)local_1c >> 8);
  local_10 = param_2 + 2;
  for (local_18 = 0;
      (local_18 < 0xc && (iVar5 = *(int *)(&DAT_0001b610 + local_18 * 4), iVar5 <= iVar3));
      local_18 = local_18 + 1) {
    if ((uVar6 >> (local_18 & 0xff) & 1) != 0) {
      *local_10 = (char)iVar5;
      uVar1 = (undefined1)((uint)iVar5 >> 8);
      local_10[1] = uVar1;
      uVar2 = (undefined1)((uint)iVar5 >> 0x10);
      local_10[2] = uVar2;
      uStack_29 = (undefined1)((uint)iVar5 >> 0x18);
      local_10[3] = uStack_29;
      local_10[4] = (char)iVar5;
      local_10[5] = uVar1;
      local_10[6] = uVar2;
      local_10[7] = uStack_29;
      local_10[0xb] = 0;
      local_10[10] = 0;
      local_10[9] = 0;
      local_10[8] = 0;
      local_10 = local_10 + 0xc;
      if ((*(int *)(param_1 + 0x150) == 0) && (0xac43 < iVar5)) {
        *(int *)(param_1 + 0x150) = iVar5;
      }
    }
  }
  return local_1c * 0xc + 2;
}


