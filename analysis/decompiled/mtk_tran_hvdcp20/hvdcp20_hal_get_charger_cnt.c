// hvdcp20_hal_get_charger_cnt  entry=00103b04

uint hvdcp20_hal_get_charger_cnt(long param_1)

{
  uint uVar1;
  bool bVar2;
  uint uVar3;
  
  if (param_1 == 0) {
    return 0xffffffea;
  }
  bVar2 = **(long **)(param_1 + 0x6c0) != 0;
  uVar3 = 1;
  if (bVar2) {
    uVar3 = 2;
  }
  uVar1 = (uint)bVar2;
  if ((*(long **)(param_1 + 0x6c0))[1] != 0) {
    uVar1 = uVar3;
  }
  return uVar1;
}

