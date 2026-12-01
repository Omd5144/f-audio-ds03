/* Ghidra decompile — DS03 stock V9.76E, base 0x0
 * Function: FUN_000130f8  entry: 0x000130f8
 * Size: 374 bytes   Signature: undefined FUN_000130f8(void)
 */

uint FUN_000130f8(int *param_1,undefined4 param_2,char *param_3,undefined4 param_4)

{
  int local_28;
  uint local_c;
  
  local_c = *param_1 + 3U & 0xfffffffc;
  if ((uint)param_1[1] >> 7 < 3) {
    FUN_00018e44(s_adc_buffer_too_small___d__d___0001c4c7,param_1[1],0x180);
    local_c = 0;
  }
  else {
    FUN_0000267c(local_c,0,0x180);
    *(char *)(local_c + 0xd4) = (char)param_1[4];
    *(int *)(local_c + 0x18) = param_1[2];
    *(int *)(local_c + 0x14) = param_1[3];
    *(int *)(local_c + 0xe8) = param_1[5];
    *(int *)(local_c + 0xec) = param_1[6];
    *(int *)(local_c + 0xf0) = param_1[7];
    **(undefined4 **)(local_c + 0xec) = 0;
    for (local_28 = 0; local_28 < 0x10; local_28 = local_28 + 1) {
      *(int *)(local_c + local_28 * 4 + 0xf4) = param_1[8] + local_28 * 0x400;
    }
    FUN_0000f010(local_c,1,local_c);
    *(undefined4 *)(local_c + 0xe0) = param_2;
    *(char **)(local_c + 0xe4) = param_3;
    *(undefined4 *)(local_c + 0xb0) = *(undefined4 *)(local_c + 0xe8);
    *(undefined4 *)(local_c + 0xb4) = 0x12b11;
    *(undefined1 **)(local_c + 0xb8) = &LAB_00012a50_1;
    if (*(char *)(*(int *)(local_c + 0xe0) + 0x15) == '\x01') {
      *(undefined4 *)(local_c + 0xbc) = 0x11479;
    }
    else if (*(char *)(*(int *)(local_c + 0xe0) + 0x15) == '\x02') {
      *(undefined1 **)(local_c + 0xbc) = &LAB_000118e8_1;
    }
    *(undefined4 *)(local_c + 0xc0) = 0;
    *(undefined4 *)(local_c + 0xc4) = 0x12331;
    *(undefined4 *)(local_c + 0x134) = param_4;
    FUN_00015440(local_c,*param_3 != '\0');
  }
  return local_c;
}


