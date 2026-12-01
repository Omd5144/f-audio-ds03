/* Ghidra decompile — DS03 stock V9.76E, base 0x0
 * Function: FUN_0001da90  entry: 0x0001da90
 * Size: 436 bytes   Signature: undefined FUN_0001da90(void)
 */

void FUN_0001da90(int *param_1,int param_2,int param_3)

{
  byte bVar1;
  char cVar2;
  uint uVar3;
  int iVar4;
  uint uVar5;
  uint uVar6;
  uint uVar7;
  int iVar8;
  undefined1 uVar9;
  int iVar10;
  uint uVar11;
  int *piVar12;
  
  uVar3 = param_2 - 0x30U & 0xff;
  if (uVar3 < 10) {
    piVar12 = param_1 + 1;
    uVar7 = 0;
    bVar1 = *(byte *)(DAT_0001dc48 + uVar3);
    uVar3 = (uint)bVar1;
    while( true ) {
      cVar2 = (char)*piVar12;
      iVar10 = (int)cVar2;
      if (9 < uVar7) break;
      if (-1 < iVar10) {
        uVar5 = uVar7 - 2;
        uVar11 = 0;
        if (uVar5 < 6) {
          uVar11 = 6;
        }
        uVar6 = uVar3 & 1;
        if ((bVar1 & 1) != 0) {
          uVar6 = uVar11;
        }
        uVar11 = uVar6;
        if (uVar5 < 6) {
          uVar11 = uVar6 + 0x180;
        }
        if (-1 < (int)(uVar3 << 0x19)) {
          uVar11 = uVar6;
        }
        uVar6 = uVar11;
        if (uVar5 < 6) {
          uVar6 = uVar11 + 0x6000;
        }
        if (-1 < (int)(uVar3 << 0x1c)) {
          uVar6 = uVar11;
        }
        uVar5 = uVar6;
        if (uVar7 < 2) {
          uVar5 = uVar6 | 0xfc;
        }
        if (-1 < (int)(uVar3 << 0x1a)) {
          uVar5 = uVar6;
        }
        uVar11 = uVar6 | 0xfc;
        if (uVar7 < 8) {
          uVar11 = uVar5;
        }
        if (-1 < (int)(uVar3 << 0x1e)) {
          uVar11 = uVar5;
        }
        uVar5 = uVar11;
        if (uVar7 < 2) {
          uVar5 = uVar11 | 0x3f00;
        }
        if (-1 < (int)(uVar3 << 0x1b)) {
          uVar5 = uVar11;
        }
        uVar11 = uVar11 | 0x3f00;
        if (uVar7 < 8) {
          uVar11 = uVar5;
        }
        if (-1 < (int)(uVar3 << 0x1d)) {
          uVar11 = uVar5;
        }
        if (param_3 != 0) {
          uVar11 = uVar11 >> 8;
        }
        *(char *)(*param_1 + iVar10) = (char)uVar11;
        cVar2 = (char)param_1[1];
      }
      *(char *)piVar12 = cVar2 + '\x01';
      uVar7 = uVar7 + 1;
    }
    if (-1 < iVar10) {
      *(undefined1 *)(*param_1 + iVar10) = 0;
      cVar2 = (char)param_1[1];
    }
    *(char *)piVar12 = cVar2 + '\x01';
    iVar10 = (int)(char)(cVar2 + '\x01');
  }
  else if (param_2 == 0x2e) {
    uVar3 = 0;
    while( true ) {
      cVar2 = (char)param_1[1];
      iVar10 = (int)cVar2;
      if (2 < uVar3) break;
      if (-1 < iVar10) {
        uVar9 = 0;
        if (uVar3 != 2) {
          uVar9 = 0x60;
        }
        if (param_3 == 0) {
          uVar9 = 0;
        }
        *(undefined1 *)(*param_1 + iVar10) = uVar9;
        cVar2 = (char)param_1[1];
      }
      *(char *)(param_1 + 1) = cVar2 + '\x01';
      uVar3 = uVar3 + 1;
    }
  }
  else {
    iVar4 = FUN_0001d800(param_2);
    iVar10 = DAT_0001dc44;
    piVar12 = param_1 + 1;
    for (iVar8 = 0; iVar8 != 5; iVar8 = iVar8 + 1) {
      uVar3 = 0;
      for (uVar7 = 0; uVar7 != 0xc; uVar7 = uVar7 + 1) {
        if ((*(byte *)(iVar10 + iVar4 * 5 + iVar8) >> (uVar7 * 7 & 0xff) / 0xc & 1) != 0) {
          uVar3 = uVar3 | 2 << (uVar7 & 0xff);
        }
      }
      if (param_3 != 0) {
        uVar3 = (uVar3 & 0xffff) >> 8;
      }
      cVar2 = (char)*piVar12;
      if (-1 < cVar2) {
        *(char *)(*param_1 + (int)cVar2) = (char)uVar3;
        cVar2 = (char)param_1[1];
      }
      cVar2 = cVar2 + '\x01';
      *(char *)piVar12 = cVar2;
      if (-1 < cVar2) {
        *(char *)(*param_1 + (int)cVar2) = (char)uVar3;
        cVar2 = (char)param_1[1];
      }
      *(char *)piVar12 = cVar2 + '\x01';
    }
    cVar2 = (char)*piVar12;
    if (-1 < cVar2) {
      cVar2 = FUN_0001dca8();
    }
    *(char *)piVar12 = cVar2 + '\x01';
    iVar10 = (int)(char)(cVar2 + '\x01');
  }
  cVar2 = (char)iVar10;
  if (-1 < iVar10) {
    cVar2 = FUN_0001dca8();
  }
  *(char *)(param_1 + 1) = cVar2 + '\x01';
  return;
}


