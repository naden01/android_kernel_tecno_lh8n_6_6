// aw22xxx_i2c_remove  entry=00100a54

undefined8 aw22xxx_i2c_remove(long param_1)

{
  undefined4 uVar1;
  undefined8 *in_x18;
  long lVar2;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  lVar2 = *(long *)(param_1 + 0xb8);
  param_1 = param_1 + 0x20;
  printk(&DAT_00105385,"aw22xxx_i2c_remove");
  sysfs_remove_group(*(undefined8 *)(lVar2 + 0x60),&aw22xxx_attribute_group);
  led_classdev_unregister(lVar2 + 0x10);
  gpio_to_desc(*(undefined4 *)(lVar2 + 0x2f4));
  uVar1 = gpiod_to_irq();
  devm_free_irq(param_1,uVar1,lVar2);
  if (*(uint *)(lVar2 + 0x2f0) < 0x200) {
    devm_gpio_free(param_1);
  }
  if (*(uint *)(lVar2 + 0x2f4) < 0x200) {
    devm_gpio_free(param_1);
  }
  devm_kfree(param_1,lVar2);
  return 0;
}

