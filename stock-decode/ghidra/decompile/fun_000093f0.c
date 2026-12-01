/* Ghidra decompile — DS03 stock V9.76E, base 0x0
 * Function: FUN_000093f0  entry: 0x000093f0
 * Size: 286 bytes   Signature: undefined FUN_000093f0(void)
 */

undefined4 FUN_000093f0(undefined4 *param_1,byte *param_2,byte param_3)

{
  ushort uVar1;
  uint uVar2;
  uint local_30;
  
  if ((-1 < (int)((uint)*param_2 * 0x1000000)) && (*(short *)(param_2 + 6) == 0)) {
    if ((*param_2 & 0x1f) == 0) {
      if (*(short *)(param_2 + 2) == 1) {
        *(byte *)((int)param_1 + 0xd9) = param_3 & 1;
        return 0;
      }
    }
    else if ((*param_2 & 0x1f) == 2) {
      uVar1 = *(ushort *)(param_2 + 4);
      uVar2 = uVar1 & 0x8f;
      if ((int)(uVar2 * 0x1000000) < 0) {
        local_30 = 0x10000 << (uVar1 & 0xf);
      }
      else {
        local_30 = 1 << uVar2;
      }
      if ((((*(char *)((int)param_1 + 0xdb) != '\0') && ((uVar1 & 0xf) != 0)) &&
          ((param_1[0x28] & local_30) != 0)) && (*(short *)(param_2 + 2) == 0)) {
        if ((param_3 & 1) == 0) {
          FUN_00014418(param_1,uVar2);
        }
        else {
          FUN_00016c28(param_1,uVar2);
        }
        if (param_1[0x33] != 0) {
          (*(code *)param_1[0x33])(*param_1,uVar2,param_3 & 1);
        }
        return 0;
      }
    }
  }
  return 0xffffffff;
}


