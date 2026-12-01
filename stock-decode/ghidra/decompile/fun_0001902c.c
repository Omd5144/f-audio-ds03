/* Ghidra decompile — DS03 stock V9.76E, base 0x0
 * Function: FUN_0001902c  entry: 0x0001902c
 * Size: 1696 bytes   Signature: undefined FUN_0001902c(void)
 */

int FUN_0001902c(byte *param_1,uint *param_2,undefined4 param_3,code *param_4)

{
  byte bVar1;
  int iVar2;
  int **ppiVar3;
  uint uVar4;
  int iVar5;
  char extraout_r1;
  int *piVar6;
  uint uVar7;
  int **ppiVar8;
  undefined1 uVar9;
  uint *puVar10;
  int extraout_r2;
  undefined4 uVar11;
  uint uVar12;
  uint uVar13;
  int iVar14;
  byte *pbVar15;
  undefined **ppuVar16;
  byte *pbVar17;
  uint *puVar18;
  int ***unaff_r10;
  uint uVar19;
  undefined4 *puVar20;
  bool bVar21;
  bool bVar22;
  bool bVar23;
  longlong lVar24;
  int **local_88;
  undefined4 local_84;
  int ***local_80;
  int **local_7c;
  int ***local_78;
  uint local_74;
  undefined1 auStack_70 [32];
  int **local_50;
  int ***local_4c;
  int **ppiStack_48;
  int local_44;
  byte local_3b [3];
  char *local_38;
  byte *pbStack_34;
  uint *puStack_30;
  undefined4 local_2c;
  code *pcStack_28;
  
  pcStack_28 = param_4;
  local_2c = param_3;
  puStack_30 = param_2;
  pbStack_34 = param_1;
  iVar14 = 0;
LAB_0001945c:
  uVar4 = (uint)*param_1;
  if (uVar4 == 0) {
    return iVar14;
  }
  if (uVar4 == 0x25) {
    uVar13 = 0;
    ppuVar16 = (undefined **)0x0;
    local_74 = 0;
    while( true ) {
      pbVar15 = param_1 + 1;
      uVar4 = 1 << (*pbVar15 - 0x20 & 0xff);
      if ((uVar4 & DAT_00019428) == 0) break;
      uVar13 = uVar13 | uVar4;
      param_1 = pbVar15;
    }
    if (*pbVar15 == 0x2a) {
      puVar10 = param_2 + 1;
      local_74 = *param_2;
      if ((int)local_74 < 0) {
        uVar13 = uVar13 | 0x2000;
        local_74 = -local_74;
      }
      uVar13 = uVar13 | 2;
      pbVar15 = param_1 + 2;
    }
    else {
      while( true ) {
        puVar10 = param_2;
        if (9 < *pbVar15 - 0x30) break;
        uVar13 = uVar13 | 2;
        local_74 = (uint)*pbVar15 + local_74 * 10 + -0x30;
        pbVar15 = pbVar15 + 1;
      }
    }
    param_1 = pbVar15;
    puVar18 = puVar10;
    if (*pbVar15 == 0x2e) {
      param_1 = pbVar15 + 1;
      uVar13 = uVar13 | 4;
      if (*param_1 == 0x2a) {
        puVar18 = puVar10 + 1;
        ppuVar16 = (undefined **)*puVar10;
        param_1 = pbVar15 + 2;
      }
      else {
        for (; *param_1 - 0x30 < 10; param_1 = param_1 + 1) {
          ppuVar16 = (undefined **)((uint)*param_1 + (int)ppuVar16 * 10 + -0x30);
        }
      }
    }
    bVar1 = *param_1;
    if (bVar1 == 0x6c) {
      uVar13 = uVar13 | 0x100000;
LAB_00019102:
      if (param_1[1] == bVar1) {
        uVar13 = uVar13 + 0x100000;
        param_1 = param_1 + 1;
      }
    }
    else if (bVar1 < 0x6d) {
      if (bVar1 != 0x4c) {
        if (bVar1 == 0x68) {
          uVar13 = uVar13 | 0x300000;
          goto LAB_00019102;
        }
        if (bVar1 != 0x6a) goto LAB_00019110;
        uVar13 = uVar13 | 0x200000;
      }
    }
    else if ((bVar1 != 0x74) && (bVar1 != 0x7a)) goto LAB_00019110;
    param_1 = param_1 + 1;
LAB_00019110:
    uVar4 = (uint)*param_1;
    bVar23 = SBORROW4(uVar4,0x66);
    bVar21 = (int)(uVar4 - 0x66) < 0;
    bVar22 = uVar4 == 0x66;
LAB_00019114:
    while (!bVar22) {
      param_2 = puVar18;
      if (bVar21 == bVar23) {
        if (uVar4 == 0x70) {
          uVar13 = uVar13 | 4;
          ppuVar16 = &NMI;
          local_88 = (int **)0x10;
        }
        else if (uVar4 < 0x71) {
          if (uVar4 == 0x67) break;
          if (uVar4 == 0x69) goto LAB_0001922e;
          if (uVar4 == 0x6e) {
            uVar4 = (uVar13 & 0x7fffff) >> 0x14;
            if (uVar4 == 2) {
              piVar6 = (int *)*puVar18;
              *piVar6 = iVar14;
              piVar6[1] = iVar14 >> 0x1f;
            }
            else if (uVar4 == 3) {
              *(short *)*puVar18 = (short)iVar14;
            }
            else if (uVar4 == 4) {
              *(char *)*puVar18 = (char)iVar14;
            }
            else {
              *(int *)*puVar18 = iVar14;
            }
            param_2 = puVar18 + 1;
            goto LAB_0001945a;
          }
          if (uVar4 != 0x6f) goto LAB_00019164;
          local_88 = (int **)0x8;
        }
        else {
          if (uVar4 == 0x73) {
            unaff_r10 = (int ***)*puVar18;
            iVar5 = -1;
            goto LAB_000191be;
          }
          if (uVar4 == 0x75) {
            local_88 = (int **)0xa;
          }
          else {
            if (uVar4 != 0x78) goto LAB_00019164;
            local_88 = (int **)0x10;
          }
        }
LAB_000192cc:
        uVar12 = (uVar13 & 0x7fffff) >> 0x14;
        if (uVar12 == 2) {
          puVar10 = (uint *)((uint)((int)puVar18 + 7) & 0xfffffff8);
          param_2 = puVar10 + 2;
          uVar19 = *puVar10;
          uVar7 = puVar10[1];
        }
        else {
          param_2 = puVar18 + 1;
          uVar19 = *puVar18;
          uVar7 = 0;
          if (uVar12 == 3) {
            uVar19 = uVar19 & 0xffff;
          }
          if (uVar12 == 4) {
            uVar19 = uVar19 & 0xff;
          }
        }
        iVar5 = 0;
        if ((int)(uVar13 << 0x1c) < 0) {
          if (uVar4 == 0x70) {
            local_84 = (undefined1 *)CONCAT31(local_84._1_3_,0x40);
            iVar5 = 1;
          }
          else if ((local_88 == (int **)0x10) && (uVar19 != 0 || uVar7 != 0)) {
            local_84._0_2_ = CONCAT11(*param_1,0x30);
            iVar5 = 2;
          }
          if ((local_88 == (int **)0x8) &&
             ((uVar19 != 0 || uVar7 != 0 || ((int)(uVar13 << 0x1d) < 0)))) {
            local_84 = (undefined1 *)CONCAT31(local_84._1_3_,0x30);
            iVar5 = 1;
            ppuVar16 = (undefined **)((int)ppuVar16 + -1);
          }
        }
LAB_00019356:
        lVar24 = CONCAT44(uVar7,uVar19);
        if (uVar4 == 0x58) {
          local_7c = (int **)s_0123456789ABCDEF_00019440;
        }
        else {
          local_7c = (int **)s_0123456789abcdef_0001942c;
        }
        local_80 = &local_50;
        while( true ) {
          if (lVar24 == 0) break;
          lVar24 = FUN_000025e0((int)lVar24,(int)((ulonglong)lVar24 >> 0x20),local_88,0);
          local_80 = (int ***)((int)local_80 + -1);
          *(undefined1 *)local_80 = *(undefined1 *)((int)local_7c + extraout_r2);
        }
        ppiVar8 = (int **)(auStack_70 + (0x20 - (int)local_80));
        if ((int)(uVar13 << 0x1d) < 0) {
          uVar13 = uVar13 & 0xfffeffff;
        }
        else {
          ppuVar16 = (undefined **)0x1;
        }
        if ((int)ppiVar8 < (int)ppuVar16) {
          local_88 = (int **)((int)ppuVar16 - (int)ppiVar8);
        }
        else {
          local_88 = (int **)0x0;
        }
        local_74 = local_74 - (int)((int)ppiVar8 + (int)local_88 + iVar5);
        if (-1 < (int)(uVar13 << 0xf)) {
          iVar2 = FUN_0001972c(local_74,uVar13,local_2c,param_4);
          iVar14 = iVar14 + iVar2;
        }
        for (iVar2 = 0; iVar2 < iVar5; iVar2 = iVar2 + 1) {
          (*param_4)(auStack_70[iVar2 + -0x14],local_2c);
          iVar14 = iVar14 + 1;
        }
        if ((int)(uVar13 << 0xf) < 0) {
          iVar5 = FUN_0001972c(local_74,uVar13,local_2c,param_4);
          iVar14 = iVar14 + iVar5;
        }
        while (ppiVar3 = (int **)((int)local_88 + -1), bVar22 = 0 < (int)local_88,
              local_88 = ppiVar3, bVar22) {
          (*param_4)(0x30,local_2c);
          iVar14 = iVar14 + 1;
        }
        while (unaff_r10 = (int ***)((int)ppiVar8 + -1), 0 < (int)ppiVar8) {
          uVar9 = *(undefined1 *)local_80;
          local_80 = (int ***)((int)local_80 + 1);
          (*param_4)(uVar9,local_2c);
          iVar14 = iVar14 + 1;
          ppiVar8 = (int **)unaff_r10;
        }
        goto LAB_000196f2;
      }
      if (uVar4 == 0x58) {
        local_88 = (int **)0x10;
        goto LAB_000192cc;
      }
      if (0x58 < uVar4) {
        if (uVar4 == 99) {
          local_88._0_2_ = (ushort)(byte)*puVar18;
          iVar5 = 1;
          unaff_r10 = &local_88;
LAB_000191be:
          param_2 = puVar18 + 1;
          iVar2 = 0;
          if ((int)(uVar13 << 0x1d) < 0) {
            for (; (iVar2 < (int)ppuVar16 &&
                   ((iVar2 < iVar5 || (*(char *)((int)unaff_r10 + iVar2) != '\0'))));
                iVar2 = iVar2 + 1) {
            }
          }
          else {
            for (; (iVar2 < iVar5 || (*(char *)((int)unaff_r10 + iVar2) != '\0')); iVar2 = iVar2 + 1
                ) {
            }
          }
          uVar4 = local_74 - iVar2;
          iVar5 = FUN_0001972c(uVar4,uVar13,local_2c,param_4);
          iVar14 = iVar5 + iVar14 + iVar2;
          while (bVar22 = iVar2 != 0, iVar2 = iVar2 + -1, bVar22) {
            (*param_4)(*(undefined1 *)unaff_r10,local_2c);
            unaff_r10 = (int ***)((int)unaff_r10 + 1);
          }
          goto LAB_00019454;
        }
        if (uVar4 == 100) {
LAB_0001922e:
          local_88 = (int **)0xa;
          uVar12 = (uVar13 & 0x7fffff) >> 0x14;
          if (uVar12 == 2) {
            puVar10 = (uint *)((uint)((int)puVar18 + 7) & 0xfffffff8);
            param_2 = puVar10 + 2;
            uVar19 = *puVar10;
            uVar7 = puVar10[1];
          }
          else {
            param_2 = puVar18 + 1;
            uVar19 = *puVar18;
            if (uVar12 == 3) {
              uVar19 = (uint)(short)uVar19;
            }
            uVar7 = (int)uVar19 >> 0x1f;
            if (uVar12 == 4) {
              uVar19 = (uint)(char)uVar19;
              uVar7 = (int)uVar19 >> 0x1f;
            }
          }
          if ((int)uVar7 < 0) {
            bVar22 = uVar19 != 0;
            uVar19 = -uVar19;
            uVar7 = -(uint)bVar22 - uVar7;
            uVar9 = 0x2d;
LAB_0001928e:
            local_84 = (undefined1 *)CONCAT31(local_84._1_3_,uVar9);
            iVar5 = 1;
          }
          else {
            if ((int)(uVar13 << 0x14) < 0) {
              uVar9 = 0x2b;
              goto LAB_0001928e;
            }
            iVar5 = 0;
            if ((uVar13 & 1) != 0) {
              uVar9 = 0x20;
              goto LAB_0001928e;
            }
          }
          goto LAB_00019356;
        }
        if (uVar4 == 0x65) break;
        goto LAB_00019164;
      }
      if (uVar4 == 0) {
        return iVar14;
      }
      bVar23 = SBORROW4(uVar4,0x45);
      bVar21 = (int)(uVar4 - 0x45) < 0;
      bVar22 = uVar4 == 0x45;
      if (!bVar22) goto code_r0x00019126;
    }
    goto LAB_0001946c;
  }
  goto LAB_00019164;
code_r0x00019126:
  bVar23 = SBORROW4(uVar4,0x46);
  bVar21 = (int)(uVar4 - 0x46) < 0;
  bVar22 = uVar4 == 0x46;
  if (!bVar22) goto code_r0x0001912a;
  goto LAB_00019114;
code_r0x0001912a:
  if (uVar4 != 0x47) {
LAB_00019164:
    (*param_4)(uVar4,local_2c);
    iVar14 = iVar14 + 1;
    goto LAB_0001945a;
  }
LAB_0001946c:
  if (-1 < (int)(uVar13 << 0x1d)) {
    ppuVar16 = (undefined **)((int)&Reset + 2);
  }
  puVar20 = (undefined4 *)((uint)((int)puVar18 + 7) & 0xfffffff8);
  param_2 = puVar20 + 2;
  uVar11 = *puVar20;
  if ((puVar20[1] & 0x80000000) == 0) {
    if ((int)(uVar13 << 0x14) < 0) {
      local_38 = &DAT_00019700;
    }
    else if ((uVar13 & 1) == 0) {
      local_38 = s_0123456789abcdef_0001942c + 0x10;
    }
    else {
      local_38 = &DAT_00019704;
    }
  }
  else {
    local_38 = &DAT_000196fc;
  }
  uVar12 = puVar20[1] & 0x7fffffff;
  if (uVar4 == 0x65) {
LAB_000194d6:
    ppiVar8 = (int **)ppuVar16;
    if (0x10 < (int)ppuVar16) {
      ppiVar8 = (int **)&MemManage;
    }
    local_88 = (int **)((int)ppiVar8 + 1);
    local_84 = (undefined1 *)0x0;
    FUN_00018ea8(&local_50,auStack_70,uVar11,uVar12);
    local_7c = ppiStack_48;
    local_88 = local_50;
    unaff_r10 = (int ***)((int)ppuVar16 + 1);
    local_78 = (int ***)0x0;
LAB_0001959e:
    local_78 = (int ***)0x0;
    local_84 = (undefined1 *)0x1;
    local_80 = local_4c;
    local_88 = local_50;
    local_7c = ppiStack_48;
  }
  else {
    if (uVar4 < 0x66) {
      if (uVar4 == 0x45) goto LAB_000194d6;
      if (uVar4 != 0x46) {
        if (uVar4 == 0x47) goto LAB_00019548;
        goto LAB_000195d2;
      }
    }
    else if (uVar4 != 0x66) {
      if (uVar4 != 0x67) goto LAB_000195d2;
LAB_00019548:
      if ((int)ppuVar16 < 1) {
        ppuVar16 = (undefined **)0x1;
      }
      if ((int)ppuVar16 < 0x12) {
        local_88 = (int **)ppuVar16;
      }
      else {
        local_88 = (int **)((int)&MemManage + 1);
      }
      local_84 = (undefined1 *)0x0;
      FUN_00018ea8(&local_50,auStack_70,uVar11,uVar12);
      local_7c = ppiStack_48;
      local_78 = (int ***)0x0;
      local_88 = local_50;
      unaff_r10 = (int ***)ppuVar16;
      if (-1 < (int)(uVar13 << 0x1c)) {
        ppiVar8 = ppiStack_48;
        if ((int)ppuVar16 <= (int)ppiStack_48) goto LAB_00019582;
        while( true ) {
          unaff_r10 = (int ***)ppiVar8;
LAB_00019582:
          if (((int)unaff_r10 < 2) || (*(char *)((int)unaff_r10 + (int)local_50 + -1) != '0'))
          break;
          ppiVar8 = (int **)((int)unaff_r10 + -1);
        }
      }
      if (((int)ppuVar16 <= (int)local_4c) || ((int)local_4c < -4)) goto LAB_0001959e;
      if ((int)local_4c < 1) {
        local_78 = local_4c;
        ppiVar8 = (int **)((int)unaff_r10 - (int)local_4c);
LAB_000195c2:
        unaff_r10 = (int ***)ppiVar8;
      }
      else {
        ppiVar8 = (int **)((int)local_4c + 1);
        if ((int)unaff_r10 < (int)ppiVar8) goto LAB_000195c2;
      }
      local_84 = (undefined1 *)((int)local_4c + (1 - (int)local_78));
      local_80 = (int ***)0x80000000;
      goto LAB_000195d2;
    }
    local_84 = (undefined1 *)0x1;
    local_80 = (int ***)0x80000000;
    local_88 = (int **)ppuVar16;
    FUN_00018ea8(&local_50,auStack_70,uVar11,uVar12);
    local_7c = ppiStack_48;
    local_88 = local_50;
    local_78 = (int ***)0x0;
    unaff_r10 = (int ***)ppiStack_48;
    if (local_44 == 0) {
      unaff_r10 = (int ***)((int)local_4c + (int)((int)ppuVar16 + 1));
    }
    iVar5 = (int)ppuVar16 - (int)unaff_r10;
    if (-1 < iVar5) {
      unaff_r10 = (int ***)((int)ppuVar16 + 1);
      local_78 = (int ***)(-1 - iVar5);
    }
    local_84 = (undefined1 *)((int)unaff_r10 - (int)ppuVar16);
  }
LAB_000195d2:
  if ((-1 < (int)(uVar13 << 0x1c)) && ((int)unaff_r10 <= (int)local_84)) {
    local_84 = (undefined1 *)0xffffffff;
  }
  local_3b[2] = 0;
  pbVar15 = local_3b + 2;
  if (local_80 != (int ***)0x80000000) {
    local_50 = (int **)0x2b;
    iVar5 = 2;
    if ((int)local_80 < 0) {
      local_80 = (int ***)-(int)local_80;
      local_50 = (int **)0x2d;
    }
    while ((0 < iVar5 || (local_80 != (int ***)0x0))) {
      local_80 = (int ***)FUN_000026ae(local_80,10);
      pbVar15 = pbVar15 + -1;
      *pbVar15 = extraout_r1 + 0x30;
      iVar5 = iVar5 + -1;
    }
    pbVar15[-1] = (byte)local_50;
    pbVar15 = pbVar15 + -2;
    *pbVar15 = *param_1 & 0x20 | 0x45;
  }
  pbVar17 = local_3b + (2 - (int)pbVar15);
  local_74 = (local_74 -
             (int)((int)unaff_r10 +
                  (int)(pbVar17 + ((int)local_84 >> 0x1f) + (uint)(*local_38 != '\0')))) - 1;
  if (-1 < (int)(uVar13 << 0xf)) {
    iVar5 = FUN_0001972c(local_74,uVar13,local_2c,param_4);
    iVar14 = iVar14 + iVar5;
  }
  if (*local_38 != '\0') {
    (*param_4)(*local_38,local_2c);
    iVar14 = iVar14 + 1;
  }
  iVar5 = iVar14;
  ppiVar8 = (int **)unaff_r10;
  if ((int)(uVar13 << 0xf) < 0) {
    iVar5 = FUN_0001972c(local_74,uVar13,local_2c,param_4);
    iVar5 = iVar14 + iVar5;
  }
  while( true ) {
    iVar14 = iVar5;
    unaff_r10 = (int ***)((int)ppiVar8 + -1);
    if ((int)ppiVar8 < 1) break;
    if (((int)local_78 < 0) || ((int)local_7c <= (int)local_78)) {
      uVar9 = 0x30;
    }
    else {
      uVar9 = *(undefined1 *)((int)local_88 + (int)local_78);
    }
    (*param_4)(uVar9,local_2c);
    local_78 = (int ***)((int)local_78 + 1);
    local_84 = local_84 + -1;
    iVar5 = iVar14 + 1;
    ppiVar8 = (int **)unaff_r10;
    if (local_84 == (undefined1 *)0x0) {
      (*param_4)(0x2e,local_2c);
      iVar5 = iVar14 + 2;
    }
  }
  for (; 0 < (int)pbVar17; pbVar17 = pbVar17 + -1) {
    (*param_4)(*pbVar15,local_2c);
    iVar14 = iVar14 + 1;
    pbVar15 = pbVar15 + 1;
  }
LAB_000196f2:
  uVar4 = local_74;
LAB_00019454:
  iVar5 = FUN_00019708(uVar4,uVar13,local_2c,param_4);
  iVar14 = iVar14 + iVar5;
LAB_0001945a:
  param_1 = param_1 + 1;
  goto LAB_0001945c;
}


