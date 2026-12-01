/* Ghidra decompile — DS03 stock V9.76E, base 0x0
 * Function: FUN_0000cde8  entry: 0x0000cde8
 * Size: 120 bytes   Signature: undefined FUN_0000cde8(void)
 */

void FUN_0000cde8(int param_1,int param_2)

{
  int iVar1;
  undefined4 uVar2;
  undefined1 local_1d;
  undefined4 local_1c;
  undefined4 local_18;
  undefined4 local_14;
  int local_10;
  int local_c;
  
  if ((((3 < param_2) &&
       (local_10 = param_2, local_c = param_1,
       iVar1 = FUN_0000c730(*(undefined4 *)(param_1 + 4),&local_14), iVar1 != 0)) &&
      (iVar1 = FUN_0000c730(*(undefined4 *)(local_c + 8),&local_18), iVar1 != 0)) &&
     (iVar1 = FUN_0000c730(*(undefined4 *)(local_c + 0xc),&local_1c), iVar1 != 0)) {
    uVar2 = FUN_0000e5e0(local_14,local_18,local_1c,&local_1d);
    FUN_00018e44(s_I2C__d__Dev_0x_x__Read_Reg_0x_x__0001c5f0,local_14,local_18,local_1c,local_1d,
                 uVar2);
  }
  return;
}


