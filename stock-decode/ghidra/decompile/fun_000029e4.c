/* Ghidra decompile — DS03 stock V9.76E, base 0x0
 * Function: FUN_000029e4  entry: 0x000029e4
 * Size: 36 bytes   Signature: undefined FUN_000029e4(void)
 */

undefined8 FUN_000029e4(void)

{
  undefined4 *puVar1;
  uint *puVar2;
  uint uVar3;
  int iVar4;
  undefined4 *puVar5;
  
  puVar1 = puRam00002a04;
  for (puVar5 = puRam00002a00; puVar5 < puVar1; puVar5 = puVar5 + 4) {
    (*(code *)puVar5[3])(*puVar5,puVar5[1],puVar5[2]);
  }
  puVar2 = (uint *)thunk_FUN_0000f9e0();
  uVar3 = *puVar2;
  if ((int)uVar3 < 0x20) {
    iVar4 = (int)puVar2 >> (uVar3 & 0xff);
    uVar3 = (uint)puVar2 >> (uVar3 & 0xff) | (int)puVar2 << (0x20 - uVar3 & 0xff);
  }
  else {
    uVar3 = (int)puVar2 >> (uVar3 - 0x20 & 0xff);
    iVar4 = (int)((uint)puVar2 | uVar3) >> 0x1f;
  }
  return CONCAT44(iVar4,uVar3);
}


