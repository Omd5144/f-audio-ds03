/* Ghidra decompile — DS03 stock V9.76E, base 0x0
 * Function: FUN_00006288  entry: 0x00006288
 * Size: 168 bytes   Signature: undefined FUN_00006288(void)
 */

void FUN_00006288(uint *param_1,undefined4 param_2,byte param_3)

{
  int iVar1;
  uint uVar2;
  char local_1e;
  uint local_1c;
  
  do {
    iVar1 = FUN_00005970(param_1);
  } while (iVar1 == 0);
  uVar2 = FUN_000057b8(param_1,param_2);
  param_1[(param_3 >> 1) + 0x30] = uVar2;
  *param_1 = *param_1 & 0xfffffffd;
  if (param_3 >> 1 == 0) {
    local_1c = 3;
  }
  else {
    local_1c = 0x30000;
  }
  if ((uVar2 & 1) != 0) {
    do {
    } while ((param_1[0x3a] & local_1c) != local_1c);
    for (local_1e = 'd'; local_1e != '\0'; local_1e = local_1e + -1) {
    }
  }
  return;
}


