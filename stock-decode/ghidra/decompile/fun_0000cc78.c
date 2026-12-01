/* Ghidra decompile — DS03 stock V9.76E, base 0x0
 * Function: FUN_0000cc78  entry: 0x0000cc78
 * Size: 298 bytes   Signature: undefined FUN_0000cc78(void)
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int FUN_0000cc78(int *param_1,undefined4 param_2,int param_3)

{
  undefined2 uVar1;
  uint uVar2;
  undefined4 uVar3;
  undefined4 *puVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  int iVar8;
  bool bVar9;
  
  if ((_DAT_e000ed04 & 0x1ff) != 0) {
    return 0;
  }
  if (param_1 == (int *)0x0) {
    iVar6 = 0;
    uVar3 = 0xffffffff;
  }
  else {
    uVar2 = param_1[1];
    if (uVar2 < 500) {
      iVar6 = 0;
      uVar3 = 0xfffffffc;
    }
    else {
      iVar8 = *param_1;
      iVar7 = uVar2 + iVar8;
      uVar2 = uVar2 - 0x7c >> 2;
      iVar6 = iVar7 + -0x34;
      if (uVar2 != 0) {
        puVar4 = (undefined4 *)(iVar8 + -4);
        do {
          uVar2 = uVar2 - 1;
          puVar4 = puVar4 + 1;
          *puVar4 = 0xcccccccc;
        } while (uVar2 != 0);
      }
      puVar4 = (undefined4 *)(iVar7 + -0x38);
      iVar5 = -0xd;
      do {
        bVar9 = iVar5 != -1;
        iVar5 = iVar5 + 1;
        puVar4 = puVar4 + 1;
        *puVar4 = 0;
      } while (bVar9);
      *(undefined1 *)(iVar7 + -0x34) = 1;
      uVar1 = FUN_0000e368();
      *(undefined2 *)(iVar7 + -0x32) = uVar1;
      iVar5 = param_1[3];
      *(char *)(iVar7 + -0x1e) = (char)iVar5;
      *(char *)(iVar7 + -0x1f) = (char)iVar5;
      *(undefined4 *)(iVar7 + -4) = 0;
      *(int *)(iVar7 + -8) = param_1[4];
      puVar4 = (undefined4 *)(iVar7 - 0x7cU & 0xfffffff8);
      *(int *)(iVar7 + -0x28) = iVar8;
      *(undefined4 **)(iVar7 + -0x2c) = puVar4;
      puVar4[2] = 4;
      puVar4[3] = 5;
      puVar4[4] = 6;
      puVar4[5] = 7;
      puVar4[6] = 8;
      puVar4[7] = 9;
      puVar4[8] = iVar8;
      *puVar4 = 0xfffffffd;
      puVar4[1] = 2;
      puVar4[9] = 0xb;
      puVar4[10] = param_2;
      puVar4[0xb] = 1;
      puVar4[0xc] = 2;
      puVar4[0xd] = 3;
      puVar4[0xe] = 0x19751204;
      puVar4[0xf] = &LAB_000187f8_1;
      puVar4[0x10] = param_1[2];
      puVar4[0x11] = 0x1000000;
      if (param_3 == 0) {
        uVar2 = 0;
        bVar9 = (bool)isCurrentModePrivileged();
        if (bVar9) {
          uVar2 = isIRQinterruptsEnabled();
        }
        disableIRQinterrupts();
        FUN_00017ca0(iVar6);
        FUN_00018438();
        bVar9 = (bool)isCurrentModePrivileged();
        if (bVar9) {
          enableIRQinterrupts((uVar2 & 1) == 1);
        }
      }
      else {
        *(undefined1 *)(iVar7 + -0x20) = 1;
      }
      uVar3 = 0;
    }
  }
  *(undefined4 *)(_DAT_2000006c + 0x1c) = uVar3;
  return iVar6;
}


