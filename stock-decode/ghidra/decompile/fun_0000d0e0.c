/* Ghidra decompile — DS03 stock V9.76E, base 0x0
 * Function: FUN_0000d0e0  entry: 0x0000d0e0
 * Size: 266 bytes   Signature: undefined FUN_0000d0e0(void)
 */

void FUN_0000d0e0(undefined4 param_1,uint param_2)

{
  uint uVar1;
  
  if (param_2 < 0x2b1100) {
    uVar1 = (param_2 % 1000) / 100;
    if (uVar1 == 0) {
      FUN_00018e64(param_1,s_PCM__d_Khz_0001c380,param_2 / 1000);
    }
    else {
      FUN_00018e64(param_1,s_PCM__d__d_Khz_0001c38b,param_2 / 1000,uVar1);
    }
  }
  else if (param_2 == 0x2b1100) {
    FUN_0000269c(param_1,s_DSD64_0001c258);
  }
  else if (param_2 == 0x562200) {
    FUN_0000269c(param_1,s_DSD128_0001c265);
  }
  else if (param_2 == 0xac4400) {
    FUN_0000269c(param_1,s_DSD256_0001c25e);
  }
  else if (param_2 == 0x1588800) {
    FUN_0000269c(param_1,s_DSD512_0001c251);
  }
  FUN_000106b8(param_1);
  return;
}


