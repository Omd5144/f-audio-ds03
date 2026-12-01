/* Ghidra decompile — DS03 stock V9.76E, base 0x0
 * Function: FUN_000157d0  entry: 0x000157d0
 * Size: 766 bytes   Signature: undefined FUN_000157d0(void)
 */

undefined4 FUN_000157d0(int param_1,byte *param_2)

{
  char *pcVar1;
  int iVar2;
  int local_44;
  int local_40;
  int local_3c;
  undefined4 local_20;
  
  local_20 = 0xffffffff;
  pcVar1 = *(char **)(param_1 + 0xb0);
  if (((*param_2 & 0x1f) == 1) && (-1 < (int)((uint)*param_2 * 0x1000000))) {
    if (param_2[1] == 9) {
      if (((*(short *)(param_2 + 6) != 0) || (*(short *)(param_2 + 2) == 0x201)) ||
         (*(short *)(param_2 + 2) == 0x202)) {
        if (*(short *)(param_2 + 2) == 0x201) {
          if (*pcVar1 != '\x01') {
            return 0xffffffff;
          }
          *(uint *)(param_1 + 0xe8) = (uint)CONCAT11(pcVar1[1],pcVar1[2]);
          *(uint *)(param_1 + 0xec) =
               ((uint)(byte)pcVar1[3] << 0x18 | (uint)(byte)pcVar1[4] << 0x10 |
               (uint)(byte)pcVar1[5] << 8) + (uint)(byte)pcVar1[6];
          *(uint *)(param_1 + 0xf0) = (uint)(byte)pcVar1[7];
          *(uint *)(param_1 + 0xf4) =
               ((uint)(byte)pcVar1[8] << 0x18 | (uint)(byte)pcVar1[9] << 0x10 |
               (uint)(byte)pcVar1[10] << 8) + (uint)(byte)pcVar1[0xb];
          *(uint *)(param_1 + 0xf8) =
               ((uint)(byte)pcVar1[0xf] << 0x18 | (uint)(byte)pcVar1[0xe] << 0x10 |
               (uint)(byte)pcVar1[0xd] << 8) + (uint)(byte)pcVar1[0xc];
          local_20 = FUN_000168b0(param_1);
        }
        else {
          if (((*pcVar1 != '\x02') || (*(int *)(param_1 + 0xfc) != 2)) ||
             (*(int *)(param_1 + 0x10c) < 1)) {
            return 0xffffffff;
          }
          iVar2 = *(int *)(param_1 + 0xe8);
          if ((iVar2 == 0x404) || (iVar2 == 0xa0a)) {
            if ((int)(*(ushort *)(param_2 + 6) - 1) < 0x400) {
              local_3c = *(ushort *)(param_2 + 6) - 1;
            }
            else {
              local_3c = 0x400;
            }
            FUN_00010e70(*(int *)(param_1 + 0xec) + *(int *)(param_1 + 0x114),pcVar1 + 1,local_3c);
            local_20 = 0;
            *(int *)(param_1 + 0x114) = *(int *)(param_1 + 0x114) + local_3c;
            *(int *)(param_1 + 0x10c) = *(int *)(param_1 + 0x10c) - local_3c;
            if (*(int *)(param_1 + 0x10c) < 1) {
              *(undefined4 *)(param_1 + 0xfc) = 3;
            }
          }
          else if ((iVar2 == 0xa515) || (iVar2 == 0xa625)) {
            if ((int)(*(ushort *)(param_2 + 6) - 1) < 0x400) {
              local_40 = *(ushort *)(param_2 + 6) - 1;
            }
            else {
              local_40 = 0x400;
            }
            FUN_00010e70(*(int *)(param_1 + 0xe4) + *(int *)(param_1 + 0x114),pcVar1 + 1,local_40);
            local_20 = 0;
            *(int *)(param_1 + 0x114) = *(int *)(param_1 + 0x114) + local_40;
            *(int *)(param_1 + 0x10c) = *(int *)(param_1 + 0x10c) - local_40;
            if (*(int *)(param_1 + 0x10c) < 1) {
              *(undefined4 *)(param_1 + 0xfc) = 3;
            }
          }
          else if (iVar2 == 0xaf15) {
            if (*(ushort *)(param_2 + 6) - 1 < 0x20) {
              local_44 = *(ushort *)(param_2 + 6) - 1;
            }
            else {
              local_44 = 0x20;
            }
            FUN_00010e70(param_1 + 0x124,pcVar1 + 1,local_44);
            local_20 = 0;
            *(int *)(param_1 + 0x114) = *(int *)(param_1 + 0x114) + local_44;
            *(int *)(param_1 + 0x10c) = *(int *)(param_1 + 0x10c) - local_44;
            if (*(int *)(param_1 + 0x10c) < 1) {
              *(undefined4 *)(param_1 + 0xfc) = 3;
            }
          }
        }
      }
    }
    else if (((param_2[1] == 10) && (*(short *)(param_2 + 4) == 0)) &&
            (*(short *)(param_2 + 6) == 0)) {
      local_20 = 0;
    }
  }
  return local_20;
}


