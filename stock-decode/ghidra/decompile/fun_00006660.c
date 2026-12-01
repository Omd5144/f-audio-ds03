/* Ghidra decompile — DS03 stock V9.76E, base 0x0
 * Function: FUN_00006660  entry: 0x00006660
 * Size: 394 bytes   Signature: undefined FUN_00006660(void)
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00006660(uint param_1)

{
  undefined4 *puVar1;
  int iVar2;
  undefined4 uVar3;
  int local_17c;
  undefined4 local_178;
  undefined4 *local_174;
  undefined4 local_16c;
  undefined4 local_168;
  uint local_164;
  undefined4 local_160;
  undefined4 local_15c;
  undefined4 local_158;
  undefined4 local_154;
  undefined4 local_150;
  undefined1 auStack_14c [256];
  undefined1 auStack_4c [32];
  undefined4 local_2c;
  undefined4 local_28;
  undefined4 local_24;
  undefined4 local_20;
  undefined4 local_1c;
  undefined4 local_18;
  undefined4 local_14;
  undefined4 local_10;
  uint local_c;
  
  local_10 = 0;
  local_14 = 0;
  local_18 = 0;
  local_1c = 0;
  local_20 = 0;
  local_24 = 0;
  local_28 = 0;
  local_c = param_1;
  FUN_0000eeb0(auStack_4c,auStack_14c,0x10);
  local_150 = FUN_00004108(9);
  switch(local_c >> 0x1c) {
  case 1:
    local_2c = 0x403f0000;
    _DAT_2000030c = &local_28;
    FUN_0000a350(0x1c,10);
    FUN_0000a218(0x1c);
    break;
  case 2:
    break;
  case 3:
    local_2c = 0x403f8000;
    _DAT_20000310 = &local_28;
    FUN_0000a350(0x1e,10);
    FUN_0000a218(0x1e);
    break;
  case 4:
    break;
  case 5:
    break;
  case 6:
  }
  FUN_0000eb88(&local_18,0);
  local_154 = 0;
  local_158 = 0;
  local_15c = 0;
  local_160 = 0;
  local_164 = 0;
  local_168 = 0;
  local_16c = 0;
  FUN_000078a8();
  local_16c._0_3_ = CONCAT12(1,(undefined2)local_16c);
  local_164 = local_c & 0xfffffff;
  FUN_00007958(local_2c,&local_16c,local_150);
  do {
    do {
      iVar2 = FUN_00017978(&local_17c,0xffffffff);
      puVar1 = local_174;
    } while (iVar2 != 0);
    if ((local_174 != (undefined4 *)0x0) && (((uint)local_174 & 3) == 0)) {
      switch(local_178) {
      case 0:
        uVar3 = FUN_0000e7d8(local_2c,&local_28,local_174 + 1,1);
        *puVar1 = uVar3;
        break;
      case 1:
        uVar3 = FUN_0000e7d8(local_2c,&local_28,local_174 + 1,2);
        *puVar1 = uVar3;
        break;
      case 2:
        uVar3 = FUN_0000e850(local_2c,&local_28,local_174 + 1,1);
        *puVar1 = uVar3;
        break;
      case 3:
        uVar3 = FUN_0000e850(local_2c,&local_28,local_174 + 1,2);
        *puVar1 = uVar3;
        break;
      case 4:
        uVar3 = FUN_0000e630(local_2c,&local_28,local_174 + 1);
        *puVar1 = uVar3;
        break;
      default:
        *local_174 = 0xffffffe8;
      }
    }
    if (local_17c != 0) {
      FUN_00017a38(local_17c);
    }
  } while( true );
}


