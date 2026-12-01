/* Ghidra decompile — DS03 stock V9.76E, base 0x0
 * Function: FUN_0001d57c  entry: 0x0001d57c
 * Size: 500 bytes   Signature: undefined FUN_0001d57c(void)
 */

void FUN_0001d57c(char *param_1,int *param_2,uint param_3,uint param_4)

{
  byte *pbVar1;
  undefined1 uVar2;
  undefined1 uVar3;
  byte bVar4;
  uint uVar5;
  int iVar6;
  undefined4 uVar7;
  uint uVar8;
  byte *local_a4;
  undefined2 local_a0;
  byte abStack_9d [129];
  
  pbVar1 = abStack_9d + 1;
  for (iVar6 = 0; iVar6 != 0x80; iVar6 = iVar6 + 1) {
    pbVar1[iVar6] = 0;
  }
  local_a0 = 0;
  local_a4 = pbVar1;
  if (param_1[1] != '\0') {
    if (param_3 == 0) {
      uVar7 = DAT_0001d774;
      if (param_1[8] == '\x01') {
        uVar7 = DAT_0001d770;
      }
      FUN_00000366(&local_a4,uVar7);
    }
    else {
      uVar5 = param_3;
      if (2 < (byte)param_1[2]) {
        uVar5 = ((byte)param_1[2] + param_3) - 2;
      }
      FUN_000198d8(&local_a4,param_1,param_2,uVar5 - 1 & 0xff);
    }
    goto LAB_0001d6ce;
  }
  if (*param_1 == '\0') {
    if (*(char *)((int)param_2 + 0xd) == '\0') {
      if (param_3 == 2) {
        FUN_00000384(&local_a4);
        goto LAB_0001d6ce;
      }
      if (param_3 == 1) {
        uVar7 = DAT_0001d788;
        goto LAB_0001d6bc;
      }
      goto LAB_0001d636;
    }
    if (param_3 != 0) {
      if (*(char *)((int)param_2 + 0xe) != '\0') {
        if (param_3 == 2) {
          FUN_00000366(&local_a4,DAT_0001d780);
          FUN_0001d81c(&local_a4,(short)param_2[2]);
          uVar7 = DAT_0001d784;
LAB_0001d6bc:
          FUN_00000366(&local_a4,uVar7);
          goto LAB_0001d6ce;
        }
        if (param_3 == 1) {
          uVar7 = DAT_0001d780;
          goto LAB_0001d6bc;
        }
        goto LAB_0001d656;
      }
      if (param_3 == 2) {
        uVar2 = (undefined1)param_2[4];
        uVar3 = (undefined1)param_2[5];
        uVar7 = 0x52;
LAB_0001d6ca:
        FUN_0001d91c(&local_a4,uVar7,uVar2,uVar3);
        goto LAB_0001d6ce;
      }
      if (param_3 == 1) {
        uVar2 = *(undefined1 *)((int)param_2 + 0xf);
        uVar3 = *(undefined1 *)((int)param_2 + 0x13);
        uVar7 = 0x4c;
        goto LAB_0001d6ca;
      }
      uVar7 = 1;
      goto LAB_0001d65c;
    }
  }
  else {
    if (*(char *)((int)param_2 + 0xd) == '\0') {
      if (param_3 == 2) {
        uVar7 = 1;
      }
      else {
        if (param_3 != 1) goto LAB_0001d636;
        uVar7 = 0;
      }
      FUN_0001cb54(&local_a4,uVar7);
      goto LAB_0001d6ce;
    }
    if (param_3 == 2) {
      FUN_0001d9e4(&local_a4,param_2,1);
      if ((*(char *)((int)param_2 + 0xe) != '\0') || (*param_2 == 0)) goto LAB_0001d6ce;
      uVar7 = DAT_0001d778;
      goto LAB_0001d6bc;
    }
    if (param_3 == 1) {
      FUN_0001d9e4(&local_a4,param_2,0);
      goto LAB_0001d6ce;
    }
LAB_0001d636:
    if (param_3 != 0) {
LAB_0001d656:
      uVar7 = 0;
LAB_0001d65c:
      FUN_0001d860(&local_a4,param_2,uVar7);
      goto LAB_0001d6ce;
    }
  }
  FUN_00001d08(&local_a4,param_1,param_2);
LAB_0001d6ce:
  if (param_1[9] != '\0') {
    for (iVar6 = 0; iVar6 != -0x7e; iVar6 = iVar6 + -1) {
      abStack_9d[iVar6 + 0x7f] = abStack_9d[iVar6 + 0x7e];
    }
    abStack_9d[1] = 0;
  }
  uVar5 = 3 - param_3;
  uVar8 = 0;
  if ((uVar5 * 8 & 0xff) < param_4) {
    uVar8 = param_4 + uVar5 * -8 & 0xff;
  }
  abStack_9d[0x80] = (byte)uVar8;
  if (uVar8 != 0) {
    abStack_9d[0x80] = (byte)(0xff << (8 - uVar8 & 0xff));
  }
  if (7 < uVar8) {
    abStack_9d[0x80] = 0xff;
  }
  if ((char)param_2[8] == '\0') {
    uVar5 = param_3;
  }
  FUN_0001d7ac(uVar5 & 0xff);
  if ((char)param_2[8] == '\0') {
    for (iVar6 = 0; iVar6 != 0x80; iVar6 = iVar6 + 1) {
      FUN_00008d70(pbVar1[iVar6],1);
    }
  }
  else {
    for (iVar6 = 0x7f; iVar6 != -1; iVar6 = iVar6 + -1) {
      bVar4 = pbVar1[iVar6];
      FUN_00008d70((((((((bVar4 & 1) << 1 | bVar4 >> 1 & 1) << 1 | bVar4 >> 2 & 1) << 1 |
                      bVar4 >> 3 & 1) << 1 | bVar4 >> 4 & 1) << 1 | bVar4 >> 5 & 1) << 1 |
                   bVar4 >> 6 & 1) << 1 | bVar4 >> 7,1);
    }
  }
  return;
}


