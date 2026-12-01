/* Ghidra decompile — DS03 stock V9.76E, base 0x0
 * Function: FUN_00015ae0  entry: 0x00015ae0
 * Size: 350 bytes   Signature: undefined FUN_00015ae0(void)
 */

uint FUN_00015ae0(undefined4 param_1,byte *param_2,undefined4 *param_3)

{
  byte bVar1;
  byte *pbVar2;
  byte *pbVar3;
  wchar16 *pwVar4;
  int local_3c;
  uint local_24;
  uint local_c;
  
  if ((int)((uint)*param_2 * 0x1000000) < 0) {
    bVar1 = param_2[3];
    local_24 = 0xffffffff;
    if ((*param_2 & 0x1f) == 0) {
      if (bVar1 == 1) {
        FUN_00002642(*param_3,&DAT_0001b590,0x12);
        local_24 = (uint)DAT_0001b590;
      }
      else if (bVar1 == 2) {
        local_24 = 0x22;
        FUN_00010e70(*param_3,&DAT_0001c7e8,0x22);
      }
      else if (bVar1 == 3) {
        bVar1 = param_2[2];
        pbVar2 = (byte *)*param_3;
        pbVar3 = pbVar2 + 2;
        pbVar2[1] = 3;
        if (bVar1 == 0) {
          *pbVar2 = 4;
          local_24 = 4;
          pbVar3[0] = 9;
          pbVar3[1] = 4;
        }
        else if ((bVar1 == 1) || (bVar1 == 2)) {
          pwVar4 = u_SE_Blank_RT_Family_0001c80a;
          if (bVar1 == 1) {
            pwVar4 = u_NXP_SemiConductors_Inc_0001c832;
          }
          for (local_3c = 0; pwVar4[local_3c] != L'\0'; local_3c = local_3c + 1) {
          }
          bVar1 = (char)(local_3c << 1) + 2;
          *pbVar2 = bVar1;
          local_24 = (uint)bVar1;
          FUN_00002642(pbVar3,pwVar4,local_3c << 1);
        }
      }
    }
    else if (((*param_2 & 0x1f) == 1) && (bVar1 == 0x22)) {
      local_24 = 0x4c;
      FUN_00010e70(*param_3,&DAT_0001b543,0x4c);
    }
    local_c = local_24;
  }
  else {
    local_c = 0xffffffff;
  }
  return local_c;
}


