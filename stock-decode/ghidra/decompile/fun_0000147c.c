/* Ghidra decompile — DS03 stock V9.76E, base 0x0
 * Function: FUN_0000147c  entry: 0x0000147c
 * Size: 138 bytes   Signature: undefined FUN_0000147c(void)
 */

void FUN_0000147c(int param_1,int param_2,int param_3)

{
  byte *pbVar1;
  byte bVar2;
  code *pcVar3;
  int iVar4;
  uint uVar5;
  
  if ((param_3 == 0) && (uVar5 = (uint)*(byte *)(param_1 + 0x15), uVar5 != 0)) {
    if (param_2 == 0) {
      *(undefined1 *)(param_1 + 0x16) = 0;
    }
    else if (*(char *)(param_1 + 0x16) != '\0') {
      *(char *)(param_1 + 0x16) = *(char *)(param_1 + 0x16) + -1;
      return;
    }
    iVar4 = DAT_0000150c;
    pcVar3 = DAT_00001508;
    if ((int)(uVar5 << 0x1c) < 0) {
      pbVar1 = (byte *)(DAT_0000150c + 0xb);
      bVar2 = *pbVar1;
      *pbVar1 = bVar2 & 0x7f;
      (*pcVar3)(pbVar1);
      (*pcVar3)(iVar4 + 0x47);
      *pbVar1 = bVar2 | 0x80;
      (*pcVar3)(pbVar1);
      uVar5 = uVar5 & 0xf4;
    }
    if ((uVar5 & 1) != 0) {
      (*pcVar3)(iVar4 + 0xb);
    }
    if ((int)(uVar5 << 0x1e) < 0) {
      (*pcVar3)(iVar4 + 0x47);
    }
    if ((int)(uVar5 << 0x1d) < 0) {
      (*pcVar3)(iVar4);
    }
    if ((int)(uVar5 << 0x1b) < 0) {
      (*pcVar3)(iVar4 + 0x43);
    }
    if ((int)(uVar5 << 0x1a) < 0) {
      (*pcVar3)(iVar4 + 3);
    }
    *(undefined2 *)(param_1 + 0x15) = 0;
  }
  return;
}


