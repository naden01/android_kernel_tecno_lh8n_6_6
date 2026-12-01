// rfc_ta_i2c_probe  entry=00100344

int rfc_ta_i2c_probe(long param_1)

{
  long lVar1;
  undefined *puVar2;
  long lVar3;
  int iVar4;
  long *plVar5;
  undefined8 *in_x18;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  lVar1 = param_1 + 0x20;
  _dev_info(lVar1,&DAT_00103292,"rfc_ta_i2c_probe");
  plVar5 = (long *)devm_kmalloc(lVar1,0x1c8,0xdc0);
  if (plVar5 == (long *)0x0) {
    iVar4 = -0xc;
  }
  else {
    *plVar5 = lVar1;
    plVar5[1] = param_1;
    __mutex_init(plVar5 + 6,"&ri->io_lock",&rfc_ta_i2c_probe___key_3);
    __mutex_init(plVar5 + 0xc,"&ri->suspend_lock",&rfc_ta_i2c_probe___key_3);
    lVar3 = DAT_001035a0;
    puVar2 = PTR_rfc_prop_ta_ops_00103598;
    lVar1 = DAT_00103590;
    plVar5[2] = (long)rfc_prop_ta;
    plVar5[4] = (long)puVar2;
    plVar5[5] = lVar3;
    plVar5[3] = lVar1;
    *(long **)(param_1 + 0xb8) = plVar5;
    crc8_populate_msb(&rfc_ta_i2c_probe___key_3,7);
    pinctrl = devm_pinctrl_get(*plVar5);
    if (pinctrl < 0xfffffffffffff001) {
      pinctrl_i2c_data_gpio = pinctrl_lookup_state(pinctrl,"i2c_sda_mode");
      if (pinctrl_i2c_data_gpio < 0xfffffffffffff001) {
        pinctrl_select_state(pinctrl,pinctrl_i2c_data_gpio);
      }
      else {
        printk(&DAT_00102fba);
      }
      pinctrl_i2c_clk_gpio = pinctrl_lookup_state(pinctrl,"i2c_sclk_mode");
      if (pinctrl_i2c_clk_gpio < 0xfffffffffffff001) {
        pinctrl_select_state(pinctrl,pinctrl_i2c_clk_gpio);
      }
      else {
        printk(&DAT_00102d00);
      }
    }
    else {
      printk(&DAT_001030a2);
    }
    iVar4 = devm_prop_ta_classdev_register(*plVar5,plVar5 + 2);
    if (iVar4 < 0) {
      _dev_err(*plVar5,"%s add prop ta classdev fail(%d)\n","rfc_ta_i2c_probe",iVar4);
    }
    else {
      *(undefined4 *)(plVar5 + 0x37) = 0;
      _dev_info(*plVar5,"%s successfully\n","rfc_ta_i2c_probe");
      iVar4 = 0;
    }
  }
  return iVar4;
}

