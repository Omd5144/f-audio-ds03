/* Ghidra decompile — DS03 stock V9.76E, base 0x0
 * Function: FUN_0001c99c  entry: 0x0001c99c
 * Size: 330 bytes   Signature: undefined FUN_0001c99c(void)
 */

void FUN_0001c99c(undefined4 param_1,int param_2,int param_3,uint param_4)

{
  char cVar1;
  undefined4 uVar2;
  int iVar3;
  undefined4 uVar4;
  bool bVar5;
  
  uVar2 = 0x20;
  if (*(byte *)(param_2 + 2) == param_4) {
    uVar2 = 0x3e;
  }
  FUN_0001d7b4(param_1,uVar2);
  switch(param_4) {
  case 0:
    FUN_00000366(param_1,DAT_0001cb50);
    iVar3 = FUN_00008ae4(*(undefined1 *)(param_3 + 0x1c));
    break;
  case 1:
    uVar2 = DAT_0001cb4c;
    goto LAB_0001caa0;
  case 2:
    FUN_00000366(param_1,DAT_0001cb44);
    cVar1 = *(char *)(param_3 + 0x19);
    if (cVar1 == '\x01') {
      iVar3 = 300;
    }
    else {
      if (cVar1 == '\0') {
        uVar2 = DAT_0001cb48;
        goto LAB_0001caa0;
      }
      iVar3 = 700;
      if (cVar1 == '\x02') {
        iVar3 = 500;
      }
    }
    break;
  case 3:
    FUN_00000366(param_1,DAT_0001cb34);
    cVar1 = *(char *)(param_3 + 0x1d);
    uVar4 = DAT_0001cb3c;
    if (cVar1 == '\x01') {
      uVar4 = DAT_0001cb38;
    }
    uVar2 = DAT_0001cb40;
    goto LAB_0001ca34;
  case 4:
    FUN_00000366(param_1,DAT_0001cb24);
    cVar1 = *(char *)(param_3 + 0x1e);
    uVar4 = DAT_0001cb2c;
    if (cVar1 == '\x01') {
      uVar4 = DAT_0001cb28;
    }
    uVar2 = DAT_0001cb30;
LAB_0001ca34:
    bVar5 = cVar1 == '\0';
LAB_0001ca36:
    if (!bVar5) {
      uVar2 = uVar4;
    }
LAB_0001caa0:
    FUN_00000366(param_1,uVar2);
    return;
  case 5:
    FUN_00000366(param_1,DAT_0001cb18);
    cVar1 = *(char *)(param_3 + 0x20);
    uVar2 = DAT_0001cb20;
    uVar4 = DAT_0001cb1c;
    goto LAB_0001ca80;
  case 6:
    FUN_00000366(param_1,DAT_0001cb10);
    cVar1 = *(char *)(param_3 + 0x1a);
    if (cVar1 == '\0') {
      uVar2 = 1;
    }
    else {
      if (cVar1 == '\x03') {
        uVar2 = DAT_0001cb14;
        goto LAB_0001caa0;
      }
      uVar2 = 5;
      if (cVar1 == '\x01') {
        uVar2 = 3;
      }
    }
    FUN_0001d81c(param_1,uVar2);
    FUN_0001d7b4(param_1,0x4d);
    return;
  case 7:
    FUN_00000366(param_1,DAT_0001cb0c);
    cVar1 = *(char *)(param_3 + 0x1b);
    if (cVar1 == '\0') {
      iVar3 = 0x20;
    }
    else if (cVar1 == '\x01') {
      iVar3 = 0x40;
    }
    else {
      iVar3 = 0x80;
      if (cVar1 == '\x02') {
        iVar3 = 0x80;
      }
    }
    break;
  case 8:
    FUN_00000366(param_1,DAT_0001cb08);
    iVar3 = (*(byte *)(param_3 + 0x18) & 7) + 1;
    break;
  case 9:
    uVar4 = DAT_0001cb00;
    if (*(char *)(param_2 + 8) == '\x02') {
      uVar4 = DAT_0001cafc;
    }
    bVar5 = *(char *)(param_2 + 8) == '\x01';
    uVar2 = DAT_0001cb04;
    goto LAB_0001ca36;
  case 10:
    cVar1 = *(char *)(param_3 + 0x1f);
    uVar2 = DAT_0001caf8;
    uVar4 = DAT_0001caf4;
LAB_0001ca80:
    if (cVar1 == '\0') {
      uVar2 = uVar4;
    }
    goto LAB_0001caa0;
  default:
    uVar2 = FUN_00000f60();
    goto LAB_0001caa0;
  }
  FUN_0001d81c(param_1,iVar3);
  return;
}


