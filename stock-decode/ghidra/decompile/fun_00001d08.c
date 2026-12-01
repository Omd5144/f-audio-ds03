/* Ghidra decompile — DS03 stock V9.76E, base 0x0
 * Function: FUN_00001d08  entry: 0x00001d08
 * Size: 196 bytes   Signature: undefined FUN_00001d08(void)
 */

void FUN_00001d08(undefined4 *param_1,int param_2,int param_3,undefined4 param_4)

{
  short sVar1;
  code *pcVar2;
  int iVar3;
  undefined4 *puVar4;
  code *extraout_r2;
  undefined4 uVar5;
  
  pcVar2 = DAT_00001dd4;
  sVar1 = *(short *)(param_3 + 4);
  puVar4 = (undefined4 *)*param_1;
  *(undefined1 *)((int)param_1 + 5) = 0;
  *(undefined2 *)(puVar4 + 2) = 0x1824;
  puVar4[1] = DAT_00001dcc;
  *puVar4 = DAT_00001dd0;
  *(undefined1 *)(param_1 + 1) = 0xc;
  FUN_0001b7fe(0,(int)sVar1);
  (*extraout_r2)(param_1);
  iVar3 = FUN_00000f60();
  *(undefined1 *)(param_1 + 1) = 0x28;
  FUN_00000366(param_1,iVar3 + 3);
  if (*(char *)(param_3 + 0x1f) != '\0') {
    *(undefined1 *)(param_1 + 1) = 0x48;
    (*pcVar2)(param_1,0x47);
    (*pcVar2)(param_1,0x41);
    (*pcVar2)(param_1,0x4d);
    (*pcVar2)(param_1,0x45);
  }
  if (*(char *)(param_2 + 7) == '\0') {
    if (*(char *)(param_2 + 5) == '\x06') {
      uVar5 = 0x3e;
      *(undefined1 *)(param_1 + 1) = 0x76;
    }
    else {
      if (*(char *)(param_2 + 5) != '\x05') {
        return;
      }
      *(undefined1 *)(param_1 + 1) = 0x70;
      uVar5 = 0x49;
      (*pcVar2)(param_1,0x49);
    }
  }
  else {
    *(undefined1 *)(param_1 + 1) = 100;
    (*pcVar2)(param_1,0x4c);
    (*pcVar2)(param_1,0x4f);
    (*pcVar2)(param_1,0x43);
    uVar5 = 0x4b;
  }
  (*pcVar2)(param_1,uVar5,pcVar2,param_4);
  return;
}


