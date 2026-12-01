/* Ghidra decompile — DS03 stock V9.76E, base 0x0
 * Function: FUN_000165b0  entry: 0x000165b0
 * Size: 156 bytes   Signature: undefined FUN_000165b0(void)
 */

undefined4 FUN_000165b0(int param_1,int param_2,undefined4 *param_3)

{
  undefined4 local_18;
  
  local_18 = 0xffffffff;
  *param_3 = *(undefined4 *)(param_1 + 0xb0);
  switch(*(undefined1 *)(param_2 + 1)) {
  case 0:
    local_18 = FUN_00009550(param_1,param_2,param_3);
    break;
  case 1:
    local_18 = FUN_000093f0(param_1,param_2,0,param_3);
    break;
  case 3:
    local_18 = FUN_000093f0(param_1,param_2,1,param_3);
    break;
  case 5:
    local_18 = FUN_00009650(param_1,param_2,param_3);
    break;
  case 6:
    local_18 = FUN_00015ae0(param_1,param_2,param_3);
    break;
  case 8:
    local_18 = FUN_00009510(param_1,param_2,param_3);
    break;
  case 9:
    local_18 = FUN_00016448(param_1,param_2,param_3);
    break;
  case 10:
    break;
  case 0xb:
  }
  return local_18;
}


