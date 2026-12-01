/* Ghidra decompile — DS03 stock V9.76E, base 0x0
 * Function: FUN_00010c98  entry: 0x00010c98
 * Size: 132 bytes   Signature: undefined FUN_00010c98(void)
 */

int FUN_00010c98(int param_1,int param_2)

{
  int iVar1;
  int local_c;
  
  iVar1 = FUN_00011130(param_1,param_2,0xd,10);
  if (iVar1 == 0) {
    local_c = param_2;
  }
  else {
    iVar1 = (iVar1 - param_1) + 1;
    FUN_0000fa28(param_1,iVar1);
    if (iVar1 < param_2) {
      local_c = param_2 - iVar1;
      FUN_00002642(param_1,iVar1 + param_1,local_c);
      FUN_0000267c(param_1 + local_c,0,iVar1);
    }
    else {
      FUN_0000267c(param_1,0,param_2);
      local_c = 0;
    }
  }
  return local_c;
}


