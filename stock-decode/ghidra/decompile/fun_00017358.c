/* Ghidra decompile — DS03 stock V9.76E, base 0x0
 * Function: FUN_00017358  entry: 0x00017358
 * Size: 166 bytes   Signature: undefined FUN_00017358(void)
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint FUN_00017358(char *param_1,int param_2)

{
  bool bVar1;
  uint uVar2;
  uint unaff_r7;
  
  if ((_DAT_e000ed04 & 0x1ff) == 0) {
    param_2 = param_2 + 1;
    while (param_2 = param_2 + -1, 0 < param_2) {
      uVar2 = 0;
      bVar1 = (bool)isCurrentModePrivileged();
      if (bVar1) {
        uVar2 = isIRQinterruptsEnabled();
      }
      disableIRQinterrupts();
      if (param_1 == (char *)0x0) {
        bVar1 = (bool)isCurrentModePrivileged();
        if (bVar1) {
          enableIRQinterrupts((uVar2 & 1) == 1);
        }
        if ((_DAT_e000ed04 & 0x1ff) == 0) {
          *(undefined4 *)(_DAT_2000006c + 0x1c) = 0xffffffff;
        }
LAB_00017396:
        unaff_r7 = 0;
        bVar1 = false;
      }
      else {
        if (*param_1 != '\x01') {
          bVar1 = (bool)isCurrentModePrivileged();
          if (bVar1) {
            enableIRQinterrupts((uVar2 & 1) == 1);
          }
          if ((_DAT_e000ed04 & 0x1ff) == 0) {
            *(undefined4 *)(_DAT_2000006c + 0x1c) = 0xfffffffe;
          }
          goto LAB_00017396;
        }
        if (((*(int *)(param_1 + 0x28) == 0) || (-1 < (int)((uint)(byte)param_1[0x14] << 0x1d))) ||
           (*(int *)(param_1 + 0x10) != *(int *)(param_1 + 0x28))) {
          bVar1 = (bool)isCurrentModePrivileged();
          if (bVar1) {
            enableIRQinterrupts((uVar2 & 1) == 1);
          }
          FUN_000188a0(2);
          bVar1 = true;
        }
        else {
          bVar1 = (bool)isCurrentModePrivileged();
          if (bVar1) {
            enableIRQinterrupts((uVar2 & 1) == 1);
          }
          bVar1 = false;
          unaff_r7 = 1;
        }
      }
      if (!bVar1) {
        return unaff_r7 & 1;
      }
    }
  }
  return 0;
}


