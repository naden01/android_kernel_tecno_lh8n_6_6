// tran_fp_reset_sensor  entry=00109be0

int tran_fp_reset_sensor(long param_1,undefined4 param_2,int param_3)

{
  int iVar1;
  undefined4 uVar2;
  undefined *puVar3;
  undefined8 uVar4;
  undefined8 *in_x18;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  if ((*(long *)(param_1 + 0x200) == 0) ||
     (iVar1 = pinctrl_select_state(*(long *)(param_1 + 0x200),*(undefined8 *)(param_1 + 0x218)),
     iVar1 == 0)) {
    __udelay(param_2);
    gpio_to_desc(*(undefined4 *)(param_1 + 0x1e8));
    uVar2 = gpiod_get_raw_value_cansleep();
    printk(&DAT_00117860,"tran_fp_reset_sensor",0x20e,*(undefined4 *)(param_1 + 0x1e8),uVar2);
    if ((*(long *)(param_1 + 0x200) == 0) ||
       (iVar1 = pinctrl_select_state(*(long *)(param_1 + 0x200),*(undefined8 *)(param_1 + 0x210)),
       iVar1 == 0)) {
      if (param_3 != 0) {
        __udelay(param_3);
      }
      gpio_to_desc(*(undefined4 *)(param_1 + 0x1e8));
      uVar2 = gpiod_get_raw_value_cansleep();
      printk(&DAT_00117860,"tran_fp_reset_sensor",0x21b,*(undefined4 *)(param_1 + 0x1e8),uVar2);
      return 0;
    }
    puVar3 = &DAT_001171cf;
    uVar4 = 0x213;
  }
  else {
    puVar3 = &DAT_00116661;
    uVar4 = 0x208;
  }
  printk(puVar3,"tran_fp_reset_sensor",uVar4);
  return iVar1;
}

