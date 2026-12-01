/* Ghidra decompile — DS03 stock V9.76E, base 0x0
 * Function: FUN_00011f68  entry: 0x00011f68
 * Size: 954 bytes   Signature: undefined FUN_00011f68(void)
 */

uint FUN_00011f68(int param_1,byte *param_2,int *param_3)

{
  byte bVar1;
  char cVar2;
  undefined2 uVar3;
  byte *pbVar4;
  uint uVar5;
  int iVar6;
  uint local_24;
  
  if (-1 < (int)((uint)*param_2 * 0x1000000)) {
    return 0xffffffff;
  }
  local_24 = 0xffffffff;
  if ((*param_2 & 0x1f) == 0) {
    switch(param_2[3]) {
    case 1:
      iVar6 = *param_3;
      FUN_00002642(iVar6,&DAT_0001b500,0x12);
      *(byte *)(param_1 + 0x16f) = *(byte *)(param_1 + 0x16f) | 1;
      local_24 = (uint)DAT_0001b500;
      FUN_00010ed0(iVar6 + 8,**(undefined2 **)(param_1 + 0xe0));
      FUN_00010ed0(iVar6 + 10,*(undefined2 *)(*(int *)(param_1 + 0xe0) + 2));
      FUN_00010ed0(iVar6 + 0xc,*(undefined2 *)(*(int *)(param_1 + 0xe0) + 4));
      if (*(char *)(param_1 + 0xd6) < '\x02') {
        FUN_00010ed0(iVar6 + 2,0x110);
      }
      if (*(char *)(*(int *)(param_1 + 0xe0) + 0x15) == '\x01') {
        *(undefined1 *)(iVar6 + 4) = 0;
        *(undefined1 *)(iVar6 + 5) = 0;
        *(undefined1 *)(iVar6 + 6) = 0;
      }
      uVar3 = 8000;
      if (*(char *)(param_1 + 0xd6) < '\x02') {
        uVar3 = 1000;
      }
      *(undefined2 *)(param_1 + 0x168) = uVar3;
      *(undefined1 *)(iVar6 + 0xe) = *(undefined1 *)(*(int *)(param_1 + 0xe0) + 0x20);
      *(undefined1 *)(iVar6 + 0xf) = *(undefined1 *)(*(int *)(param_1 + 0xe0) + 0x21);
      *(undefined1 *)(iVar6 + 0x10) = *(undefined1 *)(*(int *)(param_1 + 0xe0) + 0x22);
      break;
    case 2:
      iVar6 = *(int *)(param_1 + 0xec);
      if (*(short *)(iVar6 + 2) == 0) {
        if (*(char *)(*(int *)(param_1 + 0xe0) + 0x15) == '\x01') {
          FUN_00013290((int)*(char *)(param_1 + 0xd6),*(undefined4 *)(param_1 + 0xe0),
                       param_1 + 0x138,1,*(undefined4 *)(param_1 + 0xec));
        }
        else if (*(char *)(*(int *)(param_1 + 0xe0) + 0x15) == '\x02') {
          FUN_000139c0((int)*(char *)(param_1 + 0xd6),*(undefined4 *)(param_1 + 0xe0),
                       param_1 + 0x138,1,*(undefined4 *)(param_1 + 0xec));
        }
        *(byte *)(param_1 + 0x16f) = *(byte *)(param_1 + 0x16f) | 2;
      }
      *param_3 = *(int *)(param_1 + 0xec);
      local_24 = (uint)*(ushort *)(iVar6 + 2);
      break;
    case 3:
      if (*(int *)(*(int *)(param_1 + 0xe4) + 4) == 0) {
        return 0xffffffff;
      }
      bVar1 = param_2[2];
      pbVar4 = (byte *)*param_3;
      if (bVar1 == 0xd9) {
        if (*(short *)(param_2 + 6) == 0x234) {
          FUN_00018e44(s_detect_vdfu_request_____0001c4e7);
          if (*(int *)(*(int *)(param_1 + 0xe4) + 0x34) != 0) {
            (**(code **)(*(int *)(param_1 + 0xe4) + 0x34))(*(undefined4 *)(param_1 + 0x134));
          }
          return 0xffffffff;
        }
      }
      else if (bVar1 == 0xda) {
        if (*(int *)(*(int *)(param_1 + 0xe4) + 0x40) != 0) {
          (**(code **)(*(int *)(param_1 + 0xe4) + 0x40))
                    (*(undefined4 *)(param_1 + 0x134),*(undefined2 *)(param_2 + 4),
                     *(undefined2 *)(param_2 + 6));
          *pbVar4 = 2;
          pbVar4[1] = 3;
          return 2;
        }
      }
      else if (bVar1 == 0xdb) {
        if (*(int *)(*(int *)(param_1 + 0xe4) + 0x44) != 0) {
          (**(code **)(*(int *)(param_1 + 0xe4) + 0x44))
                    (*(undefined4 *)(param_1 + 0x134),*(undefined2 *)(param_2 + 4),
                     *(undefined2 *)(param_2 + 6));
          *pbVar4 = 2;
          pbVar4[1] = 3;
          return 2;
        }
      }
      else if ((bVar1 == 0xdc) && (*(int *)(*(int *)(param_1 + 0xe4) + 0x48) != 0)) {
        cVar2 = (**(code **)(*(int *)(param_1 + 0xe4) + 0x48))
                          (*(undefined4 *)(param_1 + 0x134),*(undefined2 *)(param_2 + 4),
                           *(undefined2 *)(param_2 + 6),pbVar4 + 2);
        *pbVar4 = cVar2 + 2;
        pbVar4[1] = 3;
        return 2;
      }
      uVar5 = (**(code **)(*(int *)(param_1 + 0xe4) + 4))(bVar1,pbVar4 + 2);
      if (0x7fffffff < uVar5) {
        return 0xffffffff;
      }
      *pbVar4 = (char)uVar5 + 2;
      pbVar4[1] = 3;
      local_24 = (uint)*pbVar4;
      break;
    case 6:
      iVar6 = *param_3;
      FUN_00002642(iVar6,&DAT_0001b514,10);
      local_24 = (uint)DAT_0001b514;
      if (*(char *)(param_1 + 0xd6) < '\x02') {
        FUN_00010ed0(iVar6 + 2,0x110);
      }
      if (*(char *)(*(int *)(param_1 + 0xe0) + 0x15) == '\x01') {
        *(undefined1 *)(iVar6 + 4) = 0;
        *(undefined1 *)(iVar6 + 5) = 0;
        *(undefined1 *)(iVar6 + 6) = 0;
      }
    }
  }
  else if (((*param_2 & 0x1f) == 1) && (param_2[3] == 0x22)) {
    local_24 = (uint)*(ushort *)(*(int *)(param_1 + 0xe0) + 10);
    FUN_00010e70(*param_3,*(undefined4 *)(*(int *)(param_1 + 0xe0) + 0xc),local_24);
  }
  return local_24;
}


