// fsm_get_index_by_position  entry=0010366c

uint fsm_get_index_by_position(uint param_1)

{
  uint uVar1;
  byte bVar2;
  undefined *puVar3;
  uint uVar4;
  undefined8 *in_x18;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  if (DAT_00108c30 == 0) {
    printk(&DAT_00109915,"fsm_get_index_by_position");
  }
  else {
    bVar2 = *(byte *)(DAT_00108c30 + 0x1a);
    uVar4 = (uint)bVar2;
    if (bVar2 < 2) {
      return 0;
    }
    if (bVar2 == 4) {
      uVar4 = param_1 - 1;
      if (((uVar4 & 0xffff) < 8) && ((0x8bU >> (ulong)(uVar4 & 0x1f) & 1) != 0)) {
        return *(uint *)(&DAT_0010a3ec + (long)(short)uVar4 * 4);
      }
      uVar4 = param_1 & 0xffff;
      puVar3 = &DAT_0010901f;
    }
    else {
      if (bVar2 == 3) {
        uVar4 = 1;
        if ((param_1 & 0xffff) != 1) {
          uVar4 = 2;
        }
        uVar1 = 0;
        if ((param_1 & 0xffff) != 8) {
          uVar1 = uVar4;
        }
        return uVar1;
      }
      if (bVar2 == 2) {
        return (uint)((param_1 & 3) != 0);
      }
      puVar3 = &DAT_00109ca4;
    }
    printk(puVar3,"fsm_get_index_by_position",uVar4);
  }
  return 0xffffffea;
}

