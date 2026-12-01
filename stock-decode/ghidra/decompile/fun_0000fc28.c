/* Ghidra decompile — DS03 stock V9.76E, base 0x0
 * Function: FUN_0000fc28  entry: 0x0000fc28
 * Size: 1830 bytes   Signature: undefined FUN_0000fc28(void)
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0000fc28(undefined4 param_1)

{
  byte bVar1;
  undefined4 uVar2;
  byte local_15d;
  int local_15c;
  int local_158;
  undefined1 auStack_154 [4];
  undefined4 local_150;
  code *local_14c;
  undefined4 local_144;
  code *local_140;
  uint local_13c;
  byte local_137;
  byte local_136;
  byte local_135;
  undefined4 local_134;
  uint local_130;
  undefined1 auStack_12c [32];
  undefined1 auStack_10c [256];
  undefined4 local_c;
  
  local_130 = 0;
  local_c = param_1;
  FUN_0000eeb0(auStack_12c,auStack_10c,0x10);
  FUN_00018e44(s_USB_ADC_main_thread_start__0001bff7);
  local_135 = 0;
  local_13c = 0;
  FUN_0000f748();
  if (DAT_200002f6 != '\0') {
    _DAT_2000032a = -0x4000;
    _DAT_2000032c = -0x4000;
    DAT_20000328 = 0;
  }
  FUN_0000f100();
  local_140 = FUN_0000bb80;
  local_144 = FUN_0000aaa0(FUN_0000bb80);
  FUN_0000d6c0(local_144,local_140);
  FUN_0000f0e0();
  FUN_00010c90();
  FUN_000055b8();
  FUN_0000b040();
  local_134 = FUN_0000cda8();
  FUN_0000f6c8();
  FUN_0000c4d8(1);
  if (DAT_200002f6 == '\0') {
    FUN_0000b5c8(0);
    local_137 = DAT_20000300;
    FUN_0000b880(0,DAT_20000300);
  }
  else {
    FUN_0000b5c8(0,DAT_20000328);
    local_137 = FUN_0000a9d8((int)_DAT_2000032a);
    local_136 = FUN_0000a9d8((int)_DAT_2000032c);
    FUN_0000b880(1,local_137);
    FUN_0000b880(2,local_136);
  }
  FUN_00016d20(6,local_137);
  do {
    while( true ) {
      do {
        while( true ) {
          if (DAT_200002f6 == '\0') {
            uVar2 = 500;
            if (DAT_20000300 == local_137) {
              uVar2 = 0xffffffff;
            }
            local_158 = FUN_00017978(auStack_154,uVar2);
          }
          else {
            uVar2 = 0xffffffff;
            if (local_13c != 0) {
              uVar2 = 100;
            }
            local_158 = FUN_00017978(auStack_154,uVar2);
          }
          if (local_158 != 0) break;
          switch(local_150) {
          case 1:
            if (DAT_200002f6 == '\0') {
              if (local_137 != 0) {
                local_137 = local_137 - 1;
                FUN_0000b880(0,local_137);
                FUN_00016d20(3,local_137);
              }
            }
            else if (local_137 == local_136) {
              if (local_137 != 0) {
                local_137 = local_137 - 1;
                FUN_0000b880(0,local_137);
                local_136 = local_137;
                FUN_00016d20(3,local_137);
              }
            }
            else {
              if (local_137 != 0) {
                local_137 = local_137 - 1;
                FUN_0000b880(1,local_137);
              }
              FUN_00016d20(3,local_137);
              if (local_136 != 0) {
                local_136 = local_136 - 1;
                FUN_0000b880(2,local_136);
              }
              FUN_00016d20(3,local_136);
            }
            break;
          case 2:
            if (DAT_200002f6 == '\0') {
              if (local_137 < 0x80) {
                local_137 = local_137 + 1;
                FUN_0000b880(0,local_137);
                FUN_00016d20(3,local_137);
              }
            }
            else if (local_137 == local_136) {
              if (local_137 < 0x80) {
                local_137 = local_137 + 1;
                FUN_0000b880(0,local_137);
                local_136 = local_137;
                FUN_00016d20(3,local_137);
              }
            }
            else {
              if (local_137 < 0x80) {
                local_137 = local_137 + 1;
                FUN_0000b880(1,local_137);
              }
              FUN_00016d20(3,local_137);
              if (local_136 < 0x80) {
                local_136 = local_136 + 1;
                FUN_0000b880(2,local_136);
              }
              FUN_00016d20(3,local_136);
            }
            break;
          case 3:
            if (DAT_200002f6 == '\0') {
              FUN_0000b880(0,local_137);
            }
            else if (local_137 == local_136) {
              FUN_0000b880(0,local_137);
            }
            else {
              FUN_0000b880(1,local_137);
              FUN_0000b880(2,local_136);
            }
            break;
          case 4:
            FUN_0000c4d8();
            FUN_0000d608(local_140);
            local_140 = FUN_0000bb80;
            local_144 = FUN_0000aaa0(FUN_0000bb80);
            FUN_0000d6c0(local_144,local_140,1);
            FUN_00016d20(2,0);
            break;
          case 5:
            FUN_0000c4d8(1);
            FUN_0000d608(local_140);
            FUN_0000d6c0(local_144,local_140);
            FUN_0000b5b8((uint)local_14c & 0xff);
            FUN_000179b8(local_134,4,0);
            break;
          case 6:
            if (local_14c == (code *)0x0) {
              if ((local_135 & 1) != 0) {
                local_135 = 0;
                FUN_0000c4d8(1);
                FUN_00016d20(2,0);
              }
            }
            else {
              FUN_0000c4d8(1);
              if (local_140 == local_14c) {
                FUN_0000d608(local_140);
                FUN_0000d6c0(local_144,local_140,0);
              }
              else {
                local_140 = local_14c;
                local_144 = FUN_0000aaa0(local_14c);
                FUN_0000aba0(local_144,local_140);
                FUN_000188a0();
                FUN_00018e44(s_USB_ADC_max_sample_rate____d_0001c515 + 0xc,local_14c);
                FUN_0000d608(local_140);
                FUN_000188a0(2);
                FUN_0000d6c0(local_144,local_140,0);
              }
              FUN_00019a0c();
              FUN_0001b940(local_140,&DAT_20204a80,0x10000,&LAB_000108a8_1);
              FUN_0001cc00();
              FUN_00016d20(4,local_140);
            }
            break;
          case 7:
            if (DAT_200002f6 != '\0') {
              if (local_14c == (code *)0x1) {
                local_13c = local_13c | 1;
              }
              else if (local_14c == (code *)0x2) {
                local_13c = local_13c | 2;
              }
              else {
                local_13c = local_13c | 4;
              }
            }
            break;
          case 8:
            if (DAT_200002f6 != '\0') {
              if (local_14c == (code *)0x0) {
                bVar1 = DAT_20000328 & 3;
                if ((DAT_20000328 & 3) != 0) {
                  bVar1 = 1;
                }
                FUN_0000b5c8(0,bVar1);
              }
              else if (local_14c == (code *)0x1) {
                FUN_0000b5c8(1,DAT_20000328 & 1);
              }
              else if (local_14c == (code *)0x2) {
                FUN_0000b5c8(2,(DAT_20000328 & 3) >> 1);
              }
            }
            break;
          case 10:
            FUN_00018e44(s_rx_update_command__0001bfe2);
            FUN_0000c4d8(1);
            FUN_00016d20(0);
            do {
              FUN_000179b8(local_134,10,0);
              FUN_000188a0(100);
              local_15c = 0;
              FUN_00018dc8(local_134,&local_15c);
            } while (-1 < local_15c * 0x1000000);
            FUN_000188a0(200);
            FUN_00018e44(s_now_enter_usb_update_0001c014);
            FUN_0001de2c(0x20200000);
            break;
          case 0xb:
            FUN_000179b8(local_134,0xb,local_14c);
            FUN_0000c4d8(0);
            if ((local_130 >> ((uint)local_14c & 0xff) & 1) == 0) {
              if (local_130 == 0) {
                FUN_0000c4d8(1);
                FUN_000179b8(local_134,4,0);
              }
            }
            else {
              local_130 = local_130 & ~(1 << ((uint)local_14c & 0xff));
            }
            break;
          case 0xc:
            local_130 = local_130 | 1 << ((uint)local_14c & 0xff);
          }
        }
      } while (local_158 != 0x2000);
      if (DAT_200002f6 == '\0') break;
      if (local_13c != 0) {
        if ((int)(local_13c * 0x20000000) < 0) {
          local_137 = FUN_0000a9d8((int)_DAT_2000032a);
          local_136 = local_137;
          FUN_0000b880(0,local_137);
          FUN_00016d20(3,local_137);
        }
        else if ((local_13c & 3) != 0) {
          if ((local_13c & 1) != 0) {
            local_137 = FUN_0000a9d8((int)_DAT_2000032a);
            FUN_0000b880(1,local_137);
            local_15d = local_137;
          }
          if ((int)(local_13c * 0x40000000) < 0) {
            local_136 = FUN_0000a9d8((int)_DAT_2000032c);
            FUN_0000b880(2,local_136);
            local_15d = local_136;
          }
          FUN_00016d20(3,local_15d);
        }
        local_13c = 0;
      }
    }
    if (DAT_20000300 != local_137) {
      DAT_20000300 = local_137;
      FUN_00010f20();
    }
  } while( true );
}


