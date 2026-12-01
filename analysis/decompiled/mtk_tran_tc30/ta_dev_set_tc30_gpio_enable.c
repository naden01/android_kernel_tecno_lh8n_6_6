// ta_dev_set_tc30_gpio_enable  entry=0010426c

undefined8 ta_dev_set_tc30_gpio_enable(long param_1,uint param_2)

{
  undefined8 uVar1;
  undefined8 *in_x18;
  undefined8 unaff_x30;
  
  if (param_1 == 0) {
    return 0xffffffea;
  }
  *in_x18 = unaff_x30;
  uVar1 = charger_dev_set_tc30_gpio_enable(**(undefined8 **)(param_1 + 0x6c0),param_2 & 1);
  return uVar1;
}

