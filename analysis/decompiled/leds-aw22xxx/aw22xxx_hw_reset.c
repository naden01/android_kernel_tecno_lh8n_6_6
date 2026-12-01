// aw22xxx_hw_reset  entry=0010191c

void aw22xxx_hw_reset(long param_1)

{
  undefined8 uVar1;
  undefined8 *in_x18;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  printk(&DAT_00105385,"aw22xxx_hw_reset");
  if ((param_1 == 0) || (0x1ff < *(uint *)(param_1 + 0x2f0))) {
    _dev_err(*(undefined8 *)(param_1 + 8),"%s:  failed\n","aw22xxx_hw_reset");
  }
  else {
    uVar1 = gpio_to_desc();
    gpiod_set_raw_value_cansleep(uVar1,0);
    msleep(1);
    uVar1 = gpio_to_desc(*(undefined4 *)(param_1 + 0x2f0));
    gpiod_set_raw_value_cansleep(uVar1,1);
    msleep(1);
  }
  return;
}

