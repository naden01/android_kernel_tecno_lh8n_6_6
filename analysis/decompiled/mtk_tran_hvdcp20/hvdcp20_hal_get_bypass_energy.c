// hvdcp20_hal_get_bypass_energy  entry=00104a74

undefined4 hvdcp20_hal_get_bypass_energy(long param_1)

{
  ulong uVar1;
  undefined *puVar2;
  undefined8 *in_x18;
  undefined4 uVar3;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  if (param_1 == 0) {
    uVar3 = 0xffffffea;
  }
  else {
    uVar1 = power_supply_get_by_name("mtk-master-charger");
    if ((uVar1 == 0) || (0xfffffffffffff000 < uVar1)) {
      puVar2 = &DAT_00105c1a;
    }
    else {
      uVar1 = power_supply_get_drvdata();
      if ((uVar1 != 0) && (uVar1 < 0xfffffffffffff001)) {
        uVar3 = *(undefined4 *)(uVar1 + 0x10);
        printk(&DAT_001057b0,"hvdcp20_hal_get_bypass_energy",uVar3);
        return uVar3;
      }
      puVar2 = &DAT_001063e3;
    }
    printk(puVar2,"hvdcp20_hal_get_bypass_energy");
    uVar3 = 0xffffffff;
  }
  return uVar3;
}

