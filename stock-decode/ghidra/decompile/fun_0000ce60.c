/* Ghidra decompile — DS03 stock V9.76E, base 0x0
 * Function: FUN_0000ce60  entry: 0x0000ce60
 * Size: 130 bytes   Signature: undefined FUN_0000ce60(void)
 */

void FUN_0000ce60(int param_1,int param_2)

{
  int iVar1;
  undefined4 uVar2;
  undefined4 local_20;
  undefined4 local_1c;
  undefined4 local_18;
  undefined4 local_14;
  int local_10;
  int local_c;
  
  if ((((4 < param_2) &&
       (local_10 = param_2, local_c = param_1,
       iVar1 = FUN_0000c730(*(undefined4 *)(param_1 + 4),&local_14), iVar1 != 0)) &&
      (iVar1 = FUN_0000c730(*(undefined4 *)(local_c + 8),&local_18), iVar1 != 0)) &&
     ((iVar1 = FUN_0000c730(*(undefined4 *)(local_c + 0xc),&local_1c), iVar1 != 0 &&
      (iVar1 = FUN_0000c730(*(undefined4 *)(local_c + 0x10),&local_20), iVar1 != 0)))) {
    uVar2 = FUN_0000e8c8(local_14,local_18,local_1c,local_20);
    FUN_00018e44(s_I2C__d__Dev_0x_x__Write_0x_x_to_R_0001c5b8,local_14,local_18,local_20,local_1c,
                 uVar2);
  }
  return;
}


