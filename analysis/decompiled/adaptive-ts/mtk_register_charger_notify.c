// mtk_register_charger_notify  entry=001057b4

undefined8 mtk_register_charger_notify(long param_1)

{
  undefined8 *in_x18;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  DAT_00106978 = mtk_power_misc_psy_event_cfi_jt;
  power_supply_reg_notifier(param_1 + 0x240);
  return 0;
}

