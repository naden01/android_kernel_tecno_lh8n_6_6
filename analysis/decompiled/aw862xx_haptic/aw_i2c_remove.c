// aw_i2c_remove  entry=0010c87c

undefined8 aw_i2c_remove(long param_1)

{
  undefined4 uVar1;
  undefined8 *in_x18;
  long lVar2;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  lVar2 = *(long *)(param_1 + 0xb8);
  param_1 = param_1 + 0x20;
  printk(&DAT_00117f6f,"haptic_nv",0xf0d,"aw_i2c_remove");
  cancel_delayed_work_sync(lVar2 + 0x4a8);
  cancel_work_sync(lVar2 + 0x840);
  hrtimer_cancel(lVar2 + 0x7e8);
  cancel_work_sync(lVar2 + 0x478);
  cancel_work_sync(lVar2 + 0x718);
  hrtimer_cancel(lVar2 + 0x2f8);
  proc_remove(*(undefined8 *)(lVar2 + 0x2b0));
  *(undefined8 *)(lVar2 + 0x2b0) = 0;
  free_pages(*(undefined8 *)(lVar2 + 0x2b8),2);
  *(undefined8 *)(lVar2 + 0x2b8) = 0;
  g_aw_haptic = 0;
  gpio_to_desc(*(undefined4 *)(lVar2 + 0x38));
  uVar1 = gpiod_to_irq();
  devm_free_irq(param_1,uVar1,lVar2);
  if (*(uint *)(lVar2 + 0x38) < 0x200) {
    devm_gpio_free(param_1);
  }
  if (*(uint *)(lVar2 + 0x48) < 0x200) {
    devm_gpio_free(param_1);
  }
  return 0;
}

