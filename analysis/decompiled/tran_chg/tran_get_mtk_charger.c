// tran_get_mtk_charger  entry=0010175c

undefined8 tran_get_mtk_charger(void)

{
  ulong uVar1;
  undefined8 uVar2;
  undefined8 *in_x18;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  uVar1 = power_supply_get_by_name("mtk-master-charger");
  uVar2 = 0;
  if ((uVar1 != 0) && (uVar1 < 0xfffffffffffff001)) {
    uVar2 = power_supply_get_drvdata(uVar1);
  }
  return uVar2;
}

