// tran_fp_shutdown_sensor  entry=00109cf4

int tran_fp_shutdown_sensor(long param_1)

{
  int iVar1;
  undefined4 uVar2;
  undefined8 *in_x18;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  if (*(long *)(param_1 + 0x200) == 0) {
    iVar1 = 0;
  }
  else {
    iVar1 = pinctrl_select_state(*(long *)(param_1 + 0x200),*(undefined8 *)(param_1 + 0x218));
    if (iVar1 != 0) {
      printk(&DAT_00116661,"tran_fp_shutdown_sensor",0x228);
    }
  }
  __const_udelay(0x8312b0);
  gpio_to_desc(*(undefined4 *)(param_1 + 0x1e8));
  uVar2 = gpiod_get_raw_value_cansleep();
  printk(&DAT_00117860,"tran_fp_shutdown_sensor",0x22c,*(undefined4 *)(param_1 + 0x1e8),uVar2);
  return iVar1;
}

