/* Ghidra decompile — DS03 stock V9.76E, base 0x0
 * Function: FUN_00001510  entry: 0x00001510
 * Size: 850 bytes   Signature: undefined FUN_00001510(void)
 */

undefined4 FUN_00001510(byte *param_1,int param_2)

{
  byte *pbVar1;
  undefined2 uVar2;
  ushort uVar3;
  undefined4 uVar4;
  uint uVar5;
  byte bVar6;
  undefined4 uVar7;
  byte bVar8;
  ushort uVar9;
  int iVar10;
  
  if (param_2 == 0) {
    return 0;
  }
  param_1[0xe] = 0;
  param_1[0xf] = 0;
  param_1[10] = 0;
  param_1[0xb] = 0;
  if (param_1[0x17] != 0) {
    param_1[0x17] = 0;
    FUN_000018ac(*(byte *)(DAT_00001850 + 0x47) & 7);
  }
  pbVar1 = DAT_000018a0;
  bVar8 = param_1[7];
  if (param_2 == 0xd) {
    bVar6 = 0;
    param_1[8] = 0;
    param_1[1] = 0;
    param_1[3] = 0;
    param_1[4] = 0;
    param_1[7] = bVar8 ^ 1;
    if (bVar8 == 1) {
      bVar6 = 0x19;
    }
    param_1[6] = bVar6;
    param_1[5] = (bVar8 == 1) << 2;
    goto switchD_000015a6_default;
  }
  if (bVar8 != 0) {
    return 0;
  }
  if (param_1[1] == 0) {
    switch(param_2) {
    case 3:
      uVar2 = 0x3202;
      goto LAB_00001698;
    case 4:
      uVar2 = 0x3201;
LAB_00001698:
      *(undefined2 *)(param_1 + 5) = uVar2;
      break;
    case 5:
      param_1[6] = 0x32;
      bVar8 = 5;
      if (*DAT_000018a8 == '\0') {
        bVar8 = 6;
      }
      param_1[5] = bVar8;
      break;
    case 6:
      param_1[5] = 3;
      pbVar1 = DAT_000018a0;
      param_1[6] = 0x32;
      bVar8 = *param_1;
      *param_1 = bVar8 ^ 1;
      if ((pbVar1[0x43] & 0xc) == 8) {
        pbVar1[0x43] = pbVar1[0x43] & 0xef | ((bVar8 ^ 1) & 1) << 4;
        param_1[0x16] = 0x19;
        bVar8 = param_1[0x15] | 0x10;
        goto LAB_000017b2;
      }
      break;
    case 7:
      param_1[8] = 0;
      param_1[3] = 0;
      param_1[1] = 1;
      param_1[2] = 0;
      param_1[6] = 0;
      param_1[4] = 0;
      param_1[5] = 0;
      return 1;
    case 8:
      uVar4 = 2;
      goto LAB_000016ae;
    case 9:
      uVar4 = 0xfffffffe;
LAB_000016ae:
      uVar7 = 1;
LAB_000016b0:
      FUN_000018cc(param_1,uVar4,uVar7);
      return 1;
    case 10:
      uVar4 = 1;
      uVar7 = 0;
      goto LAB_000016b0;
    case 0xb:
      FUN_000018cc(param_1,0xffffffff,0);
      break;
    case 0xc:
switchD_000015a6_caseD_c:
      FUN_00001434(param_1);
    }
    goto switchD_000015a6_default;
  }
  iVar10 = 1;
  switch(param_2) {
  case 1:
  case 3:
    break;
  case 2:
  case 4:
    iVar10 = 0xb;
    break;
  case 5:
    goto switchD_00001576_caseD_5;
  case 6:
    return 1;
  case 7:
    param_1[8] = 0;
    param_1[3] = 0;
    param_1[1] = 0;
    return 1;
  default:
    goto switchD_00001576_default;
  }
  param_1[8] = 0;
  param_1[2] = (char)((uint)param_1[2] + iVar10) + (char)(((uint)param_1[2] + iVar10) / 0xc) * -0xc;
  goto switchD_000015a6_default;
switchD_00001576_caseD_5:
  switch(param_1[2]) {
  case 0:
    uVar5 = (DAT_000018a0[0xb] & 7) - 1;
    if (uVar5 < 7) {
      bVar8 = *(byte *)(DAT_000018a4 + uVar5);
    }
    else {
      bVar8 = 1;
    }
    DAT_000018a0[0xb] = DAT_000018a0[0xb] & 0xf8 | bVar8;
    param_1[0x16] = 0x19;
    param_1[0x15] = param_1[0x15] | 1;
    FUN_0000bd10();
    goto switchD_000015a6_default;
  case 1:
    DAT_000018a0[0x47] = DAT_000018a0[0x47] ^ 8;
    break;
  case 2:
    bVar6 = *DAT_000018a0 & 0xfc;
    bVar8 = *DAT_000018a0 + 1 & 3;
    goto LAB_0000175a;
  case 3:
    bVar8 = DAT_000018a0[0x43] & 0xfc;
    if ((DAT_000018a0[0x43] & 3) < 2) {
      bVar8 = bVar8 | (DAT_000018a0[0x43] & 3) + 1;
    }
    DAT_000018a0[0x43] = bVar8;
    break;
  case 4:
    uVar5 = (DAT_000018a0[0x43] & 0xf) >> 2;
    iVar10 = uVar5 + 1;
    if (uVar5 != 0) {
      iVar10 = 0;
    }
    DAT_000018a0[0x43] = DAT_000018a0[0x43] & 0xf3 | (byte)(iVar10 << 2);
    *param_1 = (byte)iVar10;
    break;
  case 5:
    bVar8 = *DAT_000018a0 ^ 0x40;
    goto LAB_0000175c;
  case 6:
    bVar6 = *DAT_000018a0 & 0xf3;
    bVar8 = *DAT_000018a0 + 4 & 0xc;
LAB_0000175a:
    bVar8 = bVar8 + bVar6;
LAB_0000175c:
    *DAT_000018a0 = bVar8;
    param_1[0x16] = 0x19;
    bVar8 = param_1[0x15] | 4;
    goto LAB_000017ce;
  case 7:
    switch((*DAT_000018a0 & 0x3f) >> 4) {
    case 0:
      bVar8 = *DAT_000018a0 & 0xcf | 0x10;
      break;
    case 2:
      bVar8 = *DAT_000018a0 & 0xcf;
      break;
    case 3:
    case 1:
      bVar8 = *DAT_000018a0 & 0xcf | 0x20;
    }
    *DAT_000018a0 = bVar8;
    param_1[0x16] = 0x19;
    param_1[0x15] = param_1[0x15] | 4;
    uVar9 = *(short *)(pbVar1 + 0x55) >> 7;
    uVar3 = 0;
    if ((short)uVar9 < 0) {
      uVar3 = uVar9;
    }
    if ((short)uVar9 < -0x80) {
      return 1;
    }
    if (((uVar3 ^ 0xff80) & 0xff) < 0x81) {
      return 1;
    }
    FUN_000013fc();
    goto switchD_000015a6_caseD_c;
  case 8:
    DAT_000018a0[0x47] = (DAT_000018a0[0x47] & 0xf8) + (DAT_000018a0[0x47] + 1 & 7);
    FUN_000018ac();
    param_1[0x16] = 0x19;
    bVar8 = param_1[0x15] | 2;
    goto LAB_000017b2;
  case 9:
    if (param_1[8] != 1) {
      param_1[8] = 1;
      return 1;
    }
    *DAT_000018a0 = 0xa2;
    pbVar1[0x43] = 0x84;
    pbVar1[0xb] = (pbVar1[0xb] & 0xf8) + 1;
    pbVar1[0x47] = (pbVar1[0x47] & 0xf0) + 3;
    pbVar1[3] = 0xc0;
    FUN_0000bd10();
    FUN_000018ac(3);
    FUN_000013fc(100);
    FUN_00001230(param_1,100);
    param_1[0x16] = 0x19;
    param_1[0x15] = param_1[0x15] | 0x34;
    FUN_00000f74(0);
    param_1[7] = 0;
    *param_1 = 0;
    param_1[0x17] = 0;
    param_1[0xe] = 0;
    param_1[0xf] = 0;
    param_1[8] = 2;
    param_1[9] = 0;
    param_1[10] = 0;
    param_1[0xb] = 0;
    param_1[3] = 0;
    param_1[0x12] = 100;
    goto switchD_000015a6_default;
  case 10:
    DAT_000018a0[0x43] = DAT_000018a0[0x43] ^ 0x20;
    break;
  case 0xb:
    FUN_00000f84();
    FUN_00000f9c();
    param_1[0x16] = 0;
    bVar8 = param_1[0x15];
LAB_000017b2:
    param_1[0x15] = bVar8;
switchD_000015a6_default:
  default:
    goto switchD_00001576_default;
  }
  param_1[0x16] = 0x19;
  bVar8 = param_1[0x15] | 0x10;
LAB_000017ce:
  param_1[0x15] = bVar8;
switchD_00001576_default:
  return 1;
}


