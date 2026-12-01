// hvdcp20_hal_enable_vbus_ovp  entry=001044e0

undefined8 hvdcp20_hal_enable_vbus_ovp(undefined8 param_1,uint param_2)

{
  undefined8 *in_x18;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  mtk_chg_enable_vbus_ovp(param_2 & 1);
  return 0;
}

