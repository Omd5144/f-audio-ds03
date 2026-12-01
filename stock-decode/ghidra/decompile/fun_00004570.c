/* Ghidra decompile — DS03 stock V9.76E, base 0x0
 * Function: FUN_00004570  entry: 0x00004570
 * Size: 998 bytes   Signature: undefined FUN_00004570(void)
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint FUN_00004570(int param_1)

{
  int iVar1;
  uint uVar2;
  uint in_fpscr;
  double dVar3;
  double dVar4;
  double dVar5;
  uint local_14;
  uint local_c;
  
  iVar1 = FUN_00004ff8(&DAT_400d8000,param_1);
  if (iVar1 == 0) {
    local_c = 0;
  }
  else {
    local_c = FUN_00004538(&DAT_400d8000,param_1);
    iVar1 = FUN_00004fd8(&DAT_400d8000,param_1);
    if (iVar1 == 0) {
      if (param_1 == 0xd) {
        local_14 = (_DAT_400d8000 & 0x7f) * local_c >> 1;
      }
      else if (param_1 == 0x10000d) {
        iVar1 = 0x14;
        if (_DAT_400d8010 * 0x40000000 < 0) {
          iVar1 = 0x16;
        }
        local_14 = iVar1 * local_c;
      }
      else if (param_1 == 0x20000d) {
        iVar1 = 0x14;
        if (_DAT_400d8020 * 0x40000000 < 0) {
          iVar1 = 0x16;
        }
        local_14 = iVar1 * local_c;
      }
      else if (param_1 == 0x30000d) {
        dVar3 = (double)VectorUnsignedToFloat(local_c,(byte)(in_fpscr >> 0x16) & 3);
        dVar4 = (double)VectorUnsignedToFloat(_DAT_400d8050,(byte)(in_fpscr >> 0x16) & 3);
        dVar5 = (double)VectorUnsignedToFloat(_DAT_400d8060,(byte)(in_fpscr >> 0x16) & 3);
        if ((_DAT_400d8030 & 1) == 0) {
          local_14 = local_c * 0x14;
        }
        else {
          local_14 = local_c * 0x16;
        }
        iVar1 = VectorFloatToUnsigned((dVar3 * dVar4) / dVar5,3);
        local_14 = local_14 + iVar1;
      }
      else if (param_1 == 0x70000d) {
        dVar3 = (double)VectorUnsignedToFloat(local_c,(byte)(in_fpscr >> 0x16) & 3);
        dVar4 = (double)VectorUnsignedToFloat(_DAT_400d8080,(byte)(in_fpscr >> 0x16) & 3);
        dVar5 = (double)VectorUnsignedToFloat(_DAT_400d8090,(byte)(in_fpscr >> 0x16) & 3);
        iVar1 = VectorFloatToUnsigned((dVar3 * dVar4) / dVar5,3);
        local_14 = local_c * (_DAT_400d8070 & 0x7f) + iVar1;
        uVar2 = _DAT_400d8070 & 0x180000;
        if (uVar2 == 0) {
          local_14 = local_14 >> 2;
        }
        else if (uVar2 == 0x80000) {
          local_14 = local_14 >> 1;
        }
        else if (uVar2 != 0x100000) {
          FUN_0000a408(s_false_0001bc70,s_______Device_MIMXRT1052_drivers__0001bc12,0x40c);
        }
        uVar2 = _DAT_400d8170 & 0x808000;
        if (uVar2 != 0) {
          if (uVar2 == 0x8000) {
            local_14 = local_14 >> 1;
          }
          else if (uVar2 != 0x800000) {
            if (uVar2 == 0x808000) {
              local_14 = local_14 >> 2;
            }
            else {
              FUN_0000a408(s_false_0001bc70,s_______Device_MIMXRT1052_drivers__0001bc12,0x420);
            }
          }
        }
      }
      else if (param_1 == 0xa0000d) {
        dVar3 = (double)VectorUnsignedToFloat(local_c,(byte)(in_fpscr >> 0x16) & 3);
        dVar4 = (double)VectorUnsignedToFloat(_DAT_400d80b0,(byte)(in_fpscr >> 0x16) & 3);
        dVar5 = (double)VectorUnsignedToFloat(_DAT_400d80c0,(byte)(in_fpscr >> 0x16) & 3);
        iVar1 = VectorFloatToUnsigned((dVar3 * dVar4) / dVar5,3);
        local_14 = local_c * (_DAT_400d80a0 & 0x7f) + iVar1;
        uVar2 = _DAT_400d80a0 & 0x180000;
        if (uVar2 == 0) {
          local_14 = local_14 >> 2;
        }
        else if (uVar2 == 0x80000) {
          local_14 = local_14 >> 1;
        }
        else if (uVar2 != 0x100000) {
          FUN_0000a408(s_false_0001bc70,s_______Device_MIMXRT1052_drivers__0001bc12,0x44d);
        }
        uVar2 = _DAT_400d8170 & 0xc0000000;
        if (uVar2 != 0x80000000) {
          if (uVar2 == 0xc0000000) {
            local_14 = local_14 >> 2;
          }
          else if (uVar2 != 0) {
            if (uVar2 == 0x40000000) {
              local_14 = local_14 >> 1;
            }
            else {
              FUN_0000a408(s_false_0001bc70,s_______Device_MIMXRT1052_drivers__0001bc12,0x461);
            }
          }
        }
      }
      else if (param_1 == 0xe0000d) {
        local_14 = *(uint *)(&DAT_000198c8 + (_DAT_400d80e0 & 3) * 4);
      }
      else if (param_1 == 0xe00015) {
        local_14 = 25000000;
      }
      else {
        local_14 = 0;
      }
      local_c = local_14;
    }
  }
  return local_c;
}


