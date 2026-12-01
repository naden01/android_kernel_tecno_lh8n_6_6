// store_tran_bat_temp  entry=00102f6c

undefined8 store_tran_bat_temp(void)

{
  undefined8 in_x3;
  undefined8 *in_x18;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  if (0 < TRAN_THERMAL_LOG) {
    printk(&DAT_00104c28);
  }
  return in_x3;
}

