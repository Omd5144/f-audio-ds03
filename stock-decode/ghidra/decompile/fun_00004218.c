/* Ghidra decompile — DS03 stock V9.76E, base 0x0
 * Function: FUN_00004218  entry: 0x00004218
 * Size: 326 bytes   Signature: undefined FUN_00004218(void)
 */

uint FUN_00004218(undefined1 param_1)

{
  uint local_10;
  
  switch(param_1) {
  case 0:
  case 1:
    local_10 = FUN_000040e8();
    break;
  case 2:
    local_10 = FUN_000049a0();
    break;
  case 3:
    local_10 = FUN_00004380();
    break;
  case 4:
    local_10 = FUN_000043d8();
    break;
  case 5:
    local_10 = FUN_000043a0();
    break;
  case 6:
    local_10 = FUN_00002a58();
    break;
  case 7:
    local_10 = FUN_00004570(0xd);
    break;
  case 8:
    local_10 = FUN_00004570(0x10000d);
    break;
  case 9:
    local_10 = FUN_00004ad8(0);
    break;
  case 10:
    local_10 = FUN_00004ad8(1);
    break;
  case 0xb:
    local_10 = FUN_00004ad8(2);
    break;
  case 0xc:
    local_10 = FUN_00004ad8(3);
    break;
  case 0xd:
    local_10 = FUN_00004570(0x20000d);
    break;
  case 0xe:
    local_10 = FUN_00004570(0x30000d);
    break;
  case 0xf:
    local_10 = FUN_00004a08(0);
    break;
  case 0x10:
    local_10 = FUN_00004a08(1);
    break;
  case 0x11:
    local_10 = FUN_00004a08(2);
    break;
  case 0x12:
    local_10 = FUN_00004a08(3);
    break;
  case 0x13:
    local_10 = FUN_00004570(0xe0000d);
    break;
  case 0x14:
    local_10 = FUN_00004570(0xe00015);
    break;
  case 0x15:
    local_10 = FUN_00004570(0x70000d);
    break;
  case 0x16:
    local_10 = FUN_00004570(0xa0000d);
    break;
  case 0x17:
    local_10 = FUN_00004958();
    break;
  case 0x18:
    local_10 = FUN_00004958();
    local_10 = local_10 >> 2;
    break;
  case 0x19:
    local_10 = FUN_00004958();
    local_10 = local_10 >> 3;
    break;
  case 0x1a:
    local_10 = FUN_00004958();
    local_10 = local_10 / 6;
    break;
  default:
    local_10 = 0;
  }
  return local_10;
}


