/* Ghidra decompile — DS03 stock V9.76E, base 0x0
 * Function: FUN_00011eb0  entry: 0x00011eb0
 * Size: 184 bytes   Signature: undefined FUN_00011eb0(void)
 */

void FUN_00011eb0(int param_1,byte param_2)

{
  bool bVar1;
  uint local_18;
  byte *local_14;
  
  local_18 = (uint)*(ushort *)(*(byte **)(param_1 + 0x148) + 2);
  bVar1 = false;
  local_14 = *(byte **)(param_1 + 0x148);
  do {
    if ((int)local_18 < 1) {
      return;
    }
    if (local_14[1] == 4) {
      if ((local_14[2] == param_2) &&
         (local_14[3] == *(byte *)(param_1 + (uint)local_14[2] + 0x178))) {
        bVar1 = true;
      }
      else if (bVar1) {
        return;
      }
    }
    else if ((local_14[1] == 5) && (bVar1)) {
      FUN_00015498(param_1,local_14[2]);
    }
    local_18 = local_18 - *local_14;
    local_14 = local_14 + *local_14;
  } while( true );
}


