/* Ghidra decompile — DS03 stock V9.76E, base 0x0
 * Function: FUN_00011478  entry: 0x00011478
 * Size: 1132 bytes   Signature: undefined FUN_00011478(void)
 */

uint FUN_00011478(int param_1,byte *param_2,undefined4 *param_3)

{
  byte bVar1;
  undefined1 uVar2;
  undefined2 uVar3;
  int iVar4;
  int iVar5;
  uint local_40;
  uint local_3c;
  uint local_38;
  uint local_34;
  uint local_30;
  uint local_2c;
  uint local_1c;
  
  bVar1 = *param_2;
  local_1c = 0xffffffff;
  *param_3 = *(undefined4 *)(param_1 + 0xe8);
  iVar4 = *(int *)(param_1 + 0xe0);
  iVar5 = *(int *)(param_1 + 0xe4);
  if ((bVar1 & 0x1f) == 1) {
    if ((int)((uint)*param_2 * 0x1000000) < 0) {
      if (param_2[1] == 0x81) {
        if ((*(short *)(param_2 + 4) ==
             CONCAT11(*(undefined1 *)(iVar4 + 0x2e),*(undefined1 *)(param_1 + 0x139))) &&
           (param_2[3] == 2)) {
          if (*(int *)(iVar5 + 0xc) != 0) {
            if (*(ushort *)(param_2 + 6) < 2) {
              local_2c = (uint)*(ushort *)(param_2 + 6);
            }
            else {
              local_2c = 2;
            }
            local_1c = local_2c;
            uVar3 = (**(code **)(iVar5 + 0xc))(*(undefined4 *)(param_1 + 0x134),param_2[2]);
            *(undefined2 *)*param_3 = uVar3;
          }
        }
        else if ((*(short *)(param_2 + 4) ==
                  CONCAT11(*(undefined1 *)(iVar4 + 0x2e),*(undefined1 *)(param_1 + 0x139))) &&
                ((param_2[3] == 1 && (*(int *)(iVar5 + 0x1c) != 0)))) {
          if (*(short *)(param_2 + 6) == 0) {
            local_30 = (uint)*(ushort *)(param_2 + 6);
          }
          else {
            local_30 = 1;
          }
          local_1c = local_30;
          uVar2 = (**(code **)(iVar5 + 0x1c))(*(undefined4 *)(param_1 + 0x134),param_2[2]);
          *(undefined1 *)*param_3 = uVar2;
        }
      }
      else if (param_2[1] == 0x82) {
        if (((*(short *)(param_2 + 4) ==
              CONCAT11(*(undefined1 *)(iVar4 + 0x2e),*(undefined1 *)(param_1 + 0x139))) &&
            (param_2[3] == 2)) && (*(int *)(iVar5 + 0x14) != 0)) {
          if (*(ushort *)(param_2 + 6) < 2) {
            local_34 = (uint)*(ushort *)(param_2 + 6);
          }
          else {
            local_34 = 2;
          }
          local_1c = local_34;
          uVar3 = (**(code **)(iVar5 + 0x14))(*(undefined4 *)(param_1 + 0x134),param_2[2]);
          *(undefined2 *)*param_3 = uVar3;
        }
      }
      else if (param_2[1] == 0x83) {
        if (((*(short *)(param_2 + 4) ==
              CONCAT11(*(undefined1 *)(iVar4 + 0x2e),*(undefined1 *)(param_1 + 0x139))) &&
            (param_2[3] == 2)) && (*(int *)(iVar5 + 0x10) != 0)) {
          if (*(ushort *)(param_2 + 6) < 2) {
            local_38 = (uint)*(ushort *)(param_2 + 6);
          }
          else {
            local_38 = 2;
          }
          local_1c = local_38;
          uVar3 = (**(code **)(iVar5 + 0x10))(*(undefined4 *)(param_1 + 0x134),param_2[2]);
          *(undefined2 *)*param_3 = uVar3;
        }
      }
      else if ((((param_2[1] == 0x84) &&
                (*(short *)(param_2 + 4) ==
                 CONCAT11(*(undefined1 *)(iVar4 + 0x2e),*(undefined1 *)(param_1 + 0x139)))) &&
               (param_2[3] == 2)) && (*(int *)(iVar5 + 0x18) != 0)) {
        if (*(ushort *)(param_2 + 6) < 2) {
          local_3c = (uint)*(ushort *)(param_2 + 6);
        }
        else {
          local_3c = 2;
        }
        local_1c = local_3c;
        uVar3 = (**(code **)(iVar5 + 0x18))(*(undefined4 *)(param_1 + 0x134),param_2[2]);
        *(undefined2 *)*param_3 = uVar3;
      }
    }
    else if (param_2[1] == 1) {
      if ((*(short *)(param_2 + 4) ==
           CONCAT11(*(undefined1 *)(iVar4 + 0x2e),*(undefined1 *)(param_1 + 0x139))) &&
         (param_2[3] == 2)) {
        if (*(int *)(iVar5 + 0x20) != 0) {
          (**(code **)(iVar5 + 0x20))
                    (*(undefined4 *)(param_1 + 0x134),param_2[2],(int)**(short **)(param_1 + 0xe8));
          local_1c = 0;
        }
      }
      else if ((*(short *)(param_2 + 4) ==
                CONCAT11(*(undefined1 *)(iVar4 + 0x2e),*(undefined1 *)(param_1 + 0x139))) &&
              ((param_2[3] == 1 && (*(int *)(iVar5 + 0x24) != 0)))) {
        (**(code **)(iVar5 + 0x24))
                  (*(undefined4 *)(param_1 + 0x134),param_2[2],**(undefined1 **)(param_1 + 0xe8));
        local_1c = 0;
      }
    }
    else if (((param_2[1] == 10) && (*(ushort *)(param_2 + 4) == (ushort)*(byte *)(param_1 + 0x138))
             ) && (*(short *)(param_2 + 6) == 0)) {
      FUN_00018e44(s_HID_Set_Idle____d_0001c501,param_2[3]);
      if (*(char *)(param_1 + 0x16e) == '\0') {
        *(undefined1 *)(param_1 + 0x16e) = 1;
        *(undefined4 *)(param_1 + 0x174) = 0;
        FUN_0000e4a8(param_1);
      }
      local_1c = 0;
    }
  }
  else if ((bVar1 & 0x1f) == 2) {
    if ((int)((uint)*param_2 * 0x1000000) < 0) {
      if (((param_2[1] == 0x81) &&
          (*(ushort *)(param_2 + 4) == (ushort)*(byte *)(*(int *)(param_1 + 0xe0) + 0x19))) &&
         (param_2[3] == 1)) {
        if (*(ushort *)(param_2 + 6) < 3) {
          local_40 = (uint)*(ushort *)(param_2 + 6);
        }
        else {
          local_40 = 3;
        }
        local_1c = local_40;
        FUN_00010e70(*param_3,param_1 + 0x150,local_40);
      }
    }
    else if (((param_2[1] == 1) &&
             (*(ushort *)(param_2 + 4) == (ushort)*(byte *)(*(int *)(param_1 + 0xe0) + 0x19))) &&
            (param_2[3] == 1)) {
      *(undefined4 *)(param_1 + 0x150) = 0;
      if (*(ushort *)(param_2 + 6) < 3) {
        uVar3 = *(undefined2 *)(param_2 + 6);
      }
      else {
        uVar3 = 3;
      }
      FUN_00010e70(param_1 + 0x150,*(undefined4 *)(param_1 + 0xe8),uVar3);
      local_1c = 0;
    }
  }
  return local_1c;
}


