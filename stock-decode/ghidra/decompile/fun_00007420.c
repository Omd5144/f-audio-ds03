/* Ghidra decompile — DS03 stock V9.76E, base 0x0
 * Function: FUN_00007420  entry: 0x00007420
 * Size: 898 bytes   Signature: undefined FUN_00007420(void)
 */

void FUN_00007420(int param_1,undefined1 *param_2)

{
  uint uVar1;
  int iVar2;
  undefined4 uVar3;
  undefined1 *puVar4;
  int local_2c;
  int local_24;
  uint local_1c;
  
  uVar1 = FUN_00007948(param_1);
  if ((int)((uVar1 >> 8) * 0x20000000) < 0) goto LAB_0000743e;
  if ((uVar1 & 0x100) != 0) {
    FUN_00007858(param_1);
    FUN_00007848(param_1,0x100);
LAB_00007476:
    iVar2 = FUN_00007f40(param_1);
    if (iVar2 != 0x386) {
      if (iVar2 != 0) {
        param_2[3] = 4;
        param_2[2] = 4;
        FUN_0000e6a0(param_1);
        FUN_00017430(param_2 + 0x10);
        return;
      }
      if ((int)((uint)(byte)param_2[1] * 0x40000000) < 0) {
        local_24 = (int)*(short *)(param_2 + 4);
      }
      else {
        local_24 = 0;
      }
      if ((int)((uint)(byte)param_2[1] * 0x10000000) < 0) {
        local_2c = (int)*(short *)(param_2 + 6);
      }
      else {
        local_2c = 0;
      }
      local_1c = local_24 + local_2c;
      while (local_1c != 0) {
        if (local_1c < 0x101) {
          *(uint *)(param_1 + 0x60) = local_1c - 1 & 0xff | 0x100;
          local_1c = 0;
        }
        else {
          *(undefined4 *)(param_1 + 0x60) = 0x1ff;
          local_1c = local_1c - 0x100;
        }
      }
      FUN_00007890(param_1,2);
      return;
    }
    goto LAB_0000743e;
  }
  if ((uVar1 & 1) == 0) goto LAB_000076e0;
  if ((param_2[1] & 1) == 0) {
    if ((int)((uint)(byte)param_2[1] * 0x20000000) < 0) {
LAB_0000762a:
      if (*(short *)(param_2 + 6) < 1) {
        param_2[1] = param_2[1] & 0xfb;
        FUN_00007858(param_1,1);
      }
      else {
        iVar2 = FUN_00007b30(param_1,*(undefined4 *)(param_2 + 0xc),1);
        if (iVar2 == 0x386) {
LAB_0000743e:
          FUN_0000e6a0(param_1);
          param_2[2] = 2;
          FUN_00017430(param_2 + 0x10);
          return;
        }
        if (iVar2 != 0) {
          param_2[3] = 2;
          param_2[2] = 4;
          FUN_0000e6a0(param_1);
          FUN_00017430(param_2 + 0x10);
          return;
        }
        *(int *)(param_2 + 0xc) = *(int *)(param_2 + 0xc) + 1;
        *(short *)(param_2 + 6) = *(short *)(param_2 + 6) + -1;
      }
    }
    else if ((int)((uint)(byte)param_2[1] * 0x40000000) < 0) {
      FUN_00007858(param_1);
      FUN_00007848(param_1,1);
      goto LAB_00007476;
    }
  }
  else if (*(short *)(param_2 + 4) < 1) {
    param_2[1] = param_2[1] & 0xfe;
    if ((int)((uint)(byte)param_2[1] * 0x10000000) < 0) {
      FUN_00007858(param_1);
      FUN_00007848(param_1,1);
      FUN_00007890(param_1,0x100);
      iVar2 = FUN_00007e78(param_1,*param_2,1);
      if (iVar2 != 0) {
        param_2[3] = 3;
        param_2[2] = 4;
        FUN_0000e6a0(param_1);
        FUN_00017430(param_2 + 0x10);
        return;
      }
    }
    if ((int)((uint)(byte)param_2[1] * 0x20000000) < 0) goto LAB_0000762a;
  }
  else {
    iVar2 = FUN_00007b30(param_1,*(undefined4 *)(param_2 + 8),1);
    if (iVar2 == 0x386) goto LAB_0000743e;
    if (iVar2 != 0) {
      param_2[3] = 1;
      param_2[2] = 4;
      FUN_0000e6a0(param_1);
      FUN_00017430(param_2 + 0x10);
      return;
    }
    *(int *)(param_2 + 8) = *(int *)(param_2 + 8) + 1;
    *(short *)(param_2 + 4) = *(short *)(param_2 + 4) + -1;
  }
  if (param_2[1] == '\0') {
    FUN_0000e6a0(param_1);
    param_2[2] = 1;
    FUN_00017430(param_2 + 0x10);
    return;
  }
LAB_000076e0:
  if (-1 < (int)(uVar1 * 0x40000000)) {
    return;
  }
  if ((int)((uint)(byte)param_2[1] * 0x40000000) < 0) {
    if (0 < *(short *)(param_2 + 4)) {
      uVar3 = *(undefined4 *)(param_1 + 0x70);
      puVar4 = *(undefined1 **)(param_2 + 8);
      *(undefined1 **)(param_2 + 8) = puVar4 + 1;
      *puVar4 = (char)uVar3;
      *(short *)(param_2 + 4) = *(short *)(param_2 + 4) + -1;
      if (*(short *)(param_2 + 4) == 0) {
        param_2[1] = param_2[1] & 0xfd;
      }
    }
  }
  else if (((int)((uint)(byte)param_2[1] * 0x10000000) < 0) && (0 < *(short *)(param_2 + 6))) {
    uVar3 = *(undefined4 *)(param_1 + 0x70);
    puVar4 = *(undefined1 **)(param_2 + 0xc);
    *(undefined1 **)(param_2 + 0xc) = puVar4 + 1;
    *puVar4 = (char)uVar3;
    *(short *)(param_2 + 6) = *(short *)(param_2 + 6) + -1;
    if (*(short *)(param_2 + 6) == 0) {
      param_2[1] = param_2[1] & 0xf7;
    }
  }
  if (param_2[1] == '\0') {
    FUN_0000e6a0(param_1);
    param_2[2] = 1;
    FUN_00017430(param_2 + 0x10);
    return;
  }
  return;
}


