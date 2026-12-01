// hvdcp20_hal_get_log_level  entry=001049f4

undefined4 hvdcp20_hal_get_log_level(long param_1)

{
  undefined4 uVar1;
  ulong uVar2;
  undefined *puVar3;
  undefined8 *in_x18;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  if (param_1 == 0) {
    uVar1 = 0xffffffea;
  }
  else {
    uVar2 = power_supply_get_by_name("mtk-master-charger");
    if ((uVar2 == 0) || (0xfffffffffffff000 < uVar2)) {
      puVar3 = &DAT_00105c1a;
    }
    else {
      uVar2 = power_supply_get_drvdata();
      if ((uVar2 != 0) && (uVar2 < 0xfffffffffffff001)) {
        return *(undefined4 *)(uVar2 + 0x900);
      }
      puVar3 = &DAT_001063e3;
    }
    printk(puVar3,"hvdcp20_hal_get_log_level");
    uVar1 = 0xffffffff;
  }
  return uVar1;
}

