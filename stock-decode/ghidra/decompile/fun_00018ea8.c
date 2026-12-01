/* Ghidra decompile — DS03 stock V9.76E, base 0x0
 * Function: FUN_00018ea8  entry: 0x00018ea8
 * Size: 366 bytes   Signature: undefined FUN_00018ea8(void)
 */

void FUN_00018ea8(int *param_1,int param_2,int param_3,uint param_4,uint param_5,int param_6)

{
  int iVar1;
  uint uVar2;
  char extraout_r2;
  int iVar3;
  uint uVar4;
  int iVar5;
  undefined4 uVar6;
  undefined4 uVar7;
  undefined4 uVar8;
  bool bVar9;
  undefined1 uVar10;
  longlong lVar11;
  undefined8 uVar12;
  longlong lVar13;
  
  uVar2 = 0;
  if (param_3 == 0 && param_4 == 0) {
    if (param_6 == 1) {
      uVar2 = ~param_5;
    }
    *param_1 = (int)&DAT_00019020;
    param_1[1] = uVar2;
    param_1[2] = 1;
    param_1[3] = param_6;
  }
  else {
    iVar5 = (int)(((param_4 >> 0x14) - 0x3ff) * 0x4d10) >> 0x10;
    do {
      while( true ) {
        if (param_6 == 1) {
          uVar2 = -param_5;
        }
        else {
          uVar2 = (iVar5 - param_5) + 1;
        }
        lVar11 = (ulonglong)DAT_00019018 << 0x20;
        lVar13 = (ulonglong)DAT_0001901c << 0x20;
        if ((int)uVar2 < 0) {
          uVar4 = -uVar2;
        }
        else {
          uVar4 = uVar2;
        }
        iVar1 = DAT_0001901c + uVar4 * 0x100000;
        while( true ) {
          uVar6 = (undefined4)((ulonglong)lVar11 >> 0x20);
          uVar8 = (undefined4)((ulonglong)lVar13 >> 0x20);
          uVar7 = (undefined4)lVar13;
          if (uVar4 == 0) break;
          if ((uVar4 & 1) != 0) {
            lVar13 = FUN_00002718(uVar7,uVar8,(int)lVar11,uVar6);
          }
          lVar11 = FUN_00002718((int)lVar11,uVar6);
          uVar4 = (int)uVar4 >> 1;
        }
        uVar10 = 1;
        if ((int)uVar2 < 0) {
          uVar12 = FUN_00002718();
          uVar12 = FUN_00002718((int)uVar12,(int)((ulonglong)uVar12 >> 0x20),uVar7,uVar8);
        }
        else {
          uVar12 = FUN_00002a64(param_3,param_4,0,iVar1);
          uVar12 = FUN_00002a64((int)uVar12,(int)((ulonglong)uVar12 >> 0x20),uVar7,uVar8);
        }
        bVar9 = true;
        FUN_000029b4();
        if ((bool)uVar10 && !bVar9) {
          FUN_00002810((int)uVar12,(int)((ulonglong)uVar12 >> 0x20),0,DAT_00019028);
          lVar13 = FUN_00002984();
        }
        else {
          lVar13 = -1;
        }
        iVar1 = 0x10;
        while( true ) {
          if ((lVar13 == 0) || (iVar1 < 0)) break;
          lVar13 = FUN_000025e0((int)lVar13,(int)((ulonglong)lVar13 >> 0x20),10,0);
          *(char *)(param_2 + iVar1) = extraout_r2 + '0';
          iVar1 = iVar1 + -1;
        }
        iVar3 = 0x11 - (iVar1 + 1);
        if (param_6 != 1) break;
        if (lVar13 == 0) {
          iVar5 = (iVar3 - param_5) + -1;
          goto LAB_00019008;
        }
        param_5 = 0x11;
        param_6 = 0;
      }
      bVar9 = true;
      if ((lVar13 == 0) && (iVar3 <= (int)param_5)) {
        if (iVar3 < (int)param_5) {
          bVar9 = false;
          iVar5 = iVar5 + -1;
        }
      }
      else {
        bVar9 = false;
        iVar5 = iVar5 + 1;
      }
    } while (!bVar9);
LAB_00019008:
    param_1[2] = iVar3;
    param_1[3] = param_6;
    *param_1 = iVar1 + 1 + param_2;
    param_1[1] = iVar5;
  }
  return;
}


