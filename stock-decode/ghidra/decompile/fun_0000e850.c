/* Ghidra decompile — DS03 stock V9.76E, base 0x0
 * Function: FUN_0000e850  entry: 0x0000e850
 * Size: 114 bytes   Signature: undefined FUN_0000e850(void)
 */

int FUN_0000e850(undefined4 param_1,undefined1 *param_2,uint *param_3,undefined2 param_4)

{
  bool bVar1;
  int iVar2;
  
  bVar1 = false;
  while( true ) {
    *param_2 = (char)(*param_3 >> 1);
    *(uint **)(param_2 + 8) = param_3 + 1;
    *(undefined2 *)(param_2 + 4) = param_4;
    *(uint *)(param_2 + 0xc) = param_3[2];
    *(short *)(param_2 + 6) = (short)param_3[3];
    param_2[1] = 5;
    iVar2 = FUN_0000e6c8(param_1,param_2);
    if ((iVar2 != -0xca) || (bVar1)) break;
    FUN_000188a0(2);
    bVar1 = true;
  }
  return iVar2;
}


