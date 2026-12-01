/* Ghidra decompile — DS03 stock V9.76E, base 0x0
 * Function: FUN_00004108  entry: 0x00004108
 * Size: 266 bytes   Signature: undefined FUN_00004108(void)
 */

uint FUN_00004108(byte param_1)

{
  char cVar1;
  uint uVar2;
  uint uVar3;
  uint uVar4;
  uint uVar5;
  uint local_10;
  
  uVar2 = *(uint *)(&DAT_00019828 + (uint)param_1 * 4);
  uVar4 = *(uint *)(&DAT_000197a8 + (uint)param_1 * 8);
  uVar3 = *(uint *)(&DAT_000197ac + (uint)param_1 * 8);
  uVar5 = (uVar2 & 0x1fff) >> 8;
  cVar1 = *(char *)((uint)param_1 * 6 + 0x19868 +
                   ((*(uint *)(uVar2 & 0xff | 0x400fc000) & ((uVar2 & 0x3ffffff) >> 0xd) << uVar5)
                   >> uVar5));
  if (cVar1 == -1) {
    FUN_0000a408(s_clockSourceName____kCLOCK_NoneNa_0001bc4d,
                 s_______Device_MIMXRT1052_drivers__0001bc12,0x1cb);
  }
  local_10 = FUN_00004218(cVar1);
  if (uVar4 != 0) {
    uVar2 = (uVar4 & 0x1fff) >> 8;
    local_10 = local_10 /
               (((*(uint *)(uVar4 & 0xff | 0x400fc000) & ((uVar4 & 0x3ffffff) >> 0xd) << uVar2) >>
                uVar2) + 1);
  }
  uVar2 = (uVar3 & 0x1fff) >> 8;
  return local_10 /
         (((*(uint *)(uVar3 & 0xff | 0x400fc000) & ((uVar3 & 0x3ffffff) >> 0xd) << uVar2) >> uVar2)
         + 1);
}


