/* Ghidra decompile — DS03 stock V9.76E, base 0x0
 * Function: FUN_00010580  entry: 0x00010580
 * Size: 306 bytes   Signature: undefined FUN_00010580(void)
 */

void FUN_00010580(byte param_1,byte param_2,int param_3)

{
  int local_24;
  int local_20;
  undefined1 local_1a;
  int local_18;
  int local_14;
  
  FUN_00008d70(param_2 | 0xb0);
  FUN_00008d70(param_1 & 0xf,0);
  FUN_00008d70((param_1 >> 4) + 0x10,0);
  for (local_14 = 0; *(char *)(param_3 + local_14) != '\0'; local_14 = local_14 + 1) {
    for (local_18 = 0; local_18 < 6; local_18 = local_18 + 1) {
      local_1a = (undefined1)
                 *(undefined2 *)
                  (FUN_000198d8 + (local_18 + (uint)*(byte *)(param_3 + local_14) * 6) * 2);
      FUN_00008d70(local_1a,1);
    }
  }
  FUN_00008d70(param_2 + 1 | 0xb0);
  FUN_00008d70(param_1 & 0xf,0);
  FUN_00008d70((param_1 >> 4) + 0x10,0);
  for (local_20 = 0; *(char *)(param_3 + local_20) != '\0'; local_20 = local_20 + 1) {
    for (local_24 = 0; local_24 < 6; local_24 = local_24 + 1) {
      FUN_00008d70(FUN_000198d8[(local_24 + (uint)*(byte *)(param_3 + local_20) * 6) * 2 + 1],1);
    }
  }
  return;
}


