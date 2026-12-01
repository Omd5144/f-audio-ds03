/* Ghidra decompile — DS03 stock V9.76E, base 0x0
 * Function: FUN_00015020  entry: 0x00015020
 * Size: 978 bytes   Signature: undefined FUN_00015020(void)
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined1 FUN_00015020(int param_1,byte param_2,int param_3,uint param_4)

{
  bool bVar1;
  bool bVar2;
  uint uVar3;
  uint uVar4;
  uint uVar5;
  undefined4 *puVar6;
  int iVar7;
  uint uVar8;
  uint local_50;
  int local_4c;
  uint local_48;
  byte local_3d;
  undefined4 *local_34;
  uint local_2c;
  undefined1 local_19;
  
  uVar3 = (param_2 & 0xf) << 1 | (uint)(param_2 >> 7);
  uVar4 = 1 << (param_2 & 0xf | (param_2 & 0x80) >> 3);
  local_3d = (byte)uVar4;
  bVar2 = false;
  iVar7 = *(int *)(param_1 + 4);
  local_4c = 0;
  local_50 = param_4 + 0x3fff >> 0xe;
  if (((param_1 == 0) || (*(char *)(param_1 + 0xd8) != '\0')) ||
     ((*(byte *)(*(int *)(param_1 + 0x18) + uVar3 * 0x40 + 0x38) & 1) == 0)) {
    local_19 = 0;
  }
  else {
    if (local_50 == 0) {
      local_50 = 1;
    }
    uVar5 = 0;
    bVar1 = (bool)isCurrentModePrivileged();
    if (bVar1) {
      uVar5 = isIRQinterruptsEnabled();
    }
    disableIRQinterrupts();
    local_2c = param_4;
    if ((uint)(int)*(char *)(param_1 + 0xd5) < local_50) {
      bVar2 = (bool)isCurrentModePrivileged();
      if (bVar2) {
        enableIRQinterrupts((uVar5 & 1) == 1);
      }
      local_19 = 0;
    }
    else {
      do {
        if (local_2c < 0x4001) {
          local_48 = local_2c;
        }
        else {
          local_48 = 0x4000;
        }
        local_2c = local_2c - local_48;
        puVar6 = *(undefined4 **)(param_1 + 0x1c);
        *(undefined4 *)(param_1 + 0x1c) = *puVar6;
        *(char *)(param_1 + 0xd5) = *(char *)(param_1 + 0xd5) + -1;
        if (local_4c == 0) {
          local_34 = puVar6;
        }
        *puVar6 = 1;
        puVar6[1] = 0;
        puVar6[2] = param_3 + local_4c;
        puVar6[3] = puVar6[2] + 0x1000 & 0xfffff000;
        puVar6[4] = puVar6[3] + 0x1000;
        puVar6[5] = puVar6[4] + 0x1000;
        puVar6[6] = puVar6[5] + 0x1000;
        puVar6[1] = puVar6[1] & 0x8000ffff | (local_48 & 0x7fff) << 0x10;
        puVar6[7] = puVar6[7] & 0x80000fff | (local_48 & 0x7ffff) << 0xc;
        puVar6[7] = puVar6[7] & 0xfffff000 | puVar6[2] & 0xfff;
        puVar6[7] = puVar6[7] & 0x7fffffff;
        if (local_2c == 0) {
          puVar6[1] = puVar6[1] | 0x8000;
        }
        puVar6[1] = puVar6[1] & 0xffffff00 | 0x80;
        local_4c = local_4c + local_48;
        if (*(int *)(param_1 + uVar3 * 4 + 0x60) == 0) {
          *(undefined4 **)(param_1 + uVar3 * 4 + 0x20) = puVar6;
          *(undefined4 **)(param_1 + uVar3 * 4 + 0x60) = puVar6;
          bVar2 = true;
        }
        else {
          **(undefined4 **)(param_1 + uVar3 * 4 + 0x60) = puVar6;
          *(undefined4 **)(param_1 + uVar3 * 4 + 0x60) = puVar6;
        }
      } while (local_2c != 0);
      if (((((param_2 & 0xf) == 0) && ((char)param_2 < '\0')) &&
          (((*(uint *)(*(int *)(param_1 + 0x18) + uVar3 * 0x40 + 0x38) >> 1 & 1) != 0 &&
           ((local_48 != 0 &&
            (local_48 <
             *(ushort *)
              (*(int *)(param_1 + 0x18) + (uint)(byte)((param_2 & 0xf) << 1) * 0x40 + 0x36))))))) &&
         (uVar8 = (*(uint *)(*(int *)(param_1 + 0x18) + uVar3 * 0x40) & 0x7ffffff) >> 0x10,
         local_48 == (local_48 / uVar8) * uVar8)) {
        *(uint *)(*(int *)(param_1 + 0x18) + uVar3 * 0x40) =
             *(uint *)(*(int *)(param_1 + 0x18) + uVar3 * 0x40) & 0xdfffffff;
      }
      if (!bVar2) {
        if ((*(uint *)(iVar7 + 0x1b0) & uVar4) != 0) {
          FUN_00018e44(s_0x_x_check_EPPRIME__0001c399,param_2);
          bVar2 = (bool)isCurrentModePrivileged();
          if (bVar2) {
            enableIRQinterrupts((uVar5 & 1) == 1);
          }
          return 1;
        }
        bVar1 = true;
        while ((bVar1 && (_DAT_400d81c0 * 0x10000000 < 0))) {
          *(uint *)(iVar7 + 0x140) = *(uint *)(iVar7 + 0x140) | 0x4000;
          local_3d = (byte)*(undefined4 *)(iVar7 + 0x1b8);
          if (*(int *)(iVar7 + 0x140) * 0x20000 < 0) {
            bVar1 = false;
          }
        }
        *(uint *)(iVar7 + 0x140) = *(uint *)(iVar7 + 0x140) & 0xffffbfff;
      }
      if ((bVar2) || ((local_3d & uVar4) == 0)) {
        *(undefined4 **)(*(int *)(param_1 + 0x18) + uVar3 * 0x40 + 8) = local_34;
        *(undefined4 *)(*(int *)(param_1 + 0x18) + uVar3 * 0x40 + 0xc) = 0;
        *(uint *)(iVar7 + 0x1bc) = uVar4;
        *(uint *)(iVar7 + 0x1b0) = uVar4;
        while ((((*(uint *)(iVar7 + 0x1b8) & uVar4) == 0 && (_DAT_400d81c0 * 0x10000000 < 0)) &&
               ((*(uint *)(iVar7 + 0x1bc) & uVar4) == 0))) {
          *(uint *)(iVar7 + 0x1b0) = uVar4;
        }
      }
      bVar2 = (bool)isCurrentModePrivileged();
      if (bVar2) {
        enableIRQinterrupts((uVar5 & 1) == 1);
      }
      local_19 = 1;
    }
  }
  return local_19;
}


