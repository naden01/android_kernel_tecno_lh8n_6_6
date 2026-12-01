// tran_fp_reset_gpio_high  entry=00106d80

void tran_fp_reset_gpio_high(long param_1)

{
  undefined4 uVar1;
  undefined8 *in_x18;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  pinctrl_select_state(*(undefined8 *)(param_1 + 0x200),*(undefined8 *)(param_1 + 0x210));
  __const_udelay(0x8312b0);
  gpio_to_desc(*(undefined4 *)(param_1 + 0x1e8));
  uVar1 = gpiod_get_raw_value_cansleep();
  printk(&DAT_00117860,"tran_fp_reset_gpio_high",0x238,*(undefined4 *)(param_1 + 0x1e8),uVar1);
  return;
}

