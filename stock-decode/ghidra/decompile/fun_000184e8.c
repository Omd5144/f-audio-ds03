/* Ghidra decompile — DS03 stock V9.76E, base 0x0
 * Function: PendSV_Handler  entry: 0x000184e8
 * Size: 114 bytes   Signature: undefined PendSV_Handler(void)
 */

uint * PendSV_Handler(void)

{
  char cVar1;
  char cVar2;
  bool bVar3;
  int *piVar4;
  undefined4 *puVar5;
  undefined4 *puVar6;
  uint *puVar7;
  uint *puVar8;
  int iVar9;
  undefined4 unaff_r4;
  undefined4 unaff_r5;
  undefined4 unaff_r6;
  undefined4 unaff_r7;
  undefined4 unaff_r8;
  undefined4 unaff_r9;
  undefined4 unaff_r10;
  undefined4 unaff_r11;
  uint unaff_lr;
  undefined4 unaff_s16;
  undefined4 unaff_s17;
  undefined4 unaff_s18;
  undefined4 unaff_s19;
  undefined4 unaff_s20;
  undefined4 unaff_s21;
  undefined4 unaff_s22;
  undefined4 unaff_s23;
  undefined4 unaff_s24;
  undefined4 unaff_s25;
  undefined4 unaff_s26;
  undefined4 unaff_s27;
  undefined4 unaff_s28;
  undefined4 unaff_s29;
  undefined4 unaff_s30;
  undefined4 unaff_s31;
  
  puVar5 = (undefined4 *)getProcessStackPointer();
  if (puVar5 == (undefined4 *)0x0) {
    iVar9 = getMainStackPointer();
    bVar3 = (bool)isCurrentModePrivileged();
    if (bVar3) {
      setMainStackPointer(iVar9 + 0x20);
    }
    iVar9 = *DAT_00018564;
    *DAT_00018568 = iVar9;
    iVar9 = *(int *)(iVar9 + 8);
    puVar7 = (uint *)(iVar9 + 0x28);
    bVar3 = (bool)isCurrentModePrivileged();
    if (bVar3) {
      setProcessStackPointer(puVar7);
    }
    bVar3 = (bool)isCurrentModePrivileged();
    if (bVar3) {
      setThreadModePrivileged((*(uint *)(iVar9 + 4) & 1) == 0);
      bVar3 = (bool)isThreadMode();
      if (bVar3) {
        cVar1 = isUsingMainStack();
        setStackMode(cVar1 == '\x01');
      }
    }
    return puVar7;
  }
  puVar6 = puVar5;
  if ((unaff_lr & 0x10) == 0) {
    puVar6 = puVar5 + -0x10;
    *puVar6 = unaff_s16;
    puVar5[-0xf] = unaff_s17;
    puVar5[-0xe] = unaff_s18;
    puVar5[-0xd] = unaff_s19;
    puVar5[-0xc] = unaff_s20;
    puVar5[-0xb] = unaff_s21;
    puVar5[-10] = unaff_s22;
    puVar5[-9] = unaff_s23;
    puVar5[-8] = unaff_s24;
    puVar5[-7] = unaff_s25;
    puVar5[-6] = unaff_s26;
    puVar5[-5] = unaff_s27;
    puVar5[-4] = unaff_s28;
    puVar5[-3] = unaff_s29;
    puVar5[-2] = unaff_s30;
    puVar5[-1] = unaff_s31;
  }
  cVar1 = isThreadModePrivileged();
  cVar2 = isUsingMainStack();
  puVar6[-1] = unaff_r11;
  puVar6[-2] = unaff_r10;
  puVar6[-3] = unaff_r9;
  puVar6[-4] = unaff_r8;
  puVar6[-5] = unaff_r7;
  puVar6[-6] = unaff_r6;
  puVar6[-7] = unaff_r5;
  puVar6[-8] = unaff_r4;
  puVar6[-9] = (uint)(byte)((cVar2 != '\x01') << 1 | cVar1 != '\x01');
  puVar6[-10] = unaff_lr;
  piVar4 = DAT_0001855c;
  *(undefined4 **)(*DAT_0001855c + 8) = puVar6 + -10;
  DataSynchronizationBarrier(0xf);
  InstructionSynchronizationBarrier(0xf);
  iVar9 = *DAT_00018560;
  *piVar4 = iVar9;
  puVar7 = *(uint **)(iVar9 + 8);
  puVar8 = puVar7 + 10;
  bVar3 = (bool)isCurrentModePrivileged();
  if (bVar3) {
    setThreadModePrivileged((puVar7[1] & 1) == 0);
    bVar3 = (bool)isThreadMode();
    if (bVar3) {
      cVar1 = isUsingMainStack();
      setStackMode(cVar1 == '\x01');
    }
  }
  if ((*puVar7 & 0x10) == 0) {
    puVar8 = puVar7 + 0x1a;
  }
  bVar3 = (bool)isCurrentModePrivileged();
  if (bVar3) {
    setProcessStackPointer(puVar8);
  }
  return puVar8;
}


