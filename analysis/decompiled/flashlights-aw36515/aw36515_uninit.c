// aw36515_uninit  entry=00100398

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined8 aw36515_uninit(void)

{
  long lVar1;
  long lVar2;
  int iVar3;
  byte bVar4;
  undefined8 *in_x18;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  lVar2 = aw36515_i2c_client;
  bVar4 = 0xf2;
  if ((aw36515_reg_enable & 2) != 0) {
    bVar4 = 0xfe;
  }
  aw36515_reg_enable = bVar4 & aw36515_reg_enable;
  bVar4 = aw36515_reg_enable & 10;
  lVar1 = *(long *)(aw36515_i2c_client + 0xb8) + 0x10;
  mutex_lock(lVar1);
  iVar3 = i2c_smbus_write_byte_data(lVar2,1,bVar4);
  mutex_unlock(lVar1);
  if (iVar3 < 0) {
    printk(&DAT_0010297e,"aw36515_write_reg",1);
  }
  lVar2 = aw36515_i2c_client;
  bVar4 = 0xf1;
  if ((aw36515_reg_enable & 1) != 0) {
    bVar4 = 0xfd;
  }
  aw36515_reg_enable = bVar4 & aw36515_reg_enable;
  aw36515_level_ch1 = 0xffffffff;
  aw36515_decouple_mode = 0;
  aw36515_keepstate_decouple_mode = 0;
  bVar4 = aw36515_reg_enable & 9;
  lVar1 = *(long *)(aw36515_i2c_client + 0xb8) + 0x10;
  mutex_lock(lVar1);
  iVar3 = i2c_smbus_write_byte_data(lVar2,1,bVar4);
  mutex_unlock(lVar1);
  if (iVar3 < 0) {
    printk(&DAT_0010297e,"aw36515_write_reg",1);
  }
  aw36515_level_ch1 = 0xffffffff;
  aw36515_decouple_mode = 0;
  aw36515_keepstate_decouple_mode = 0;
  if (aw36515_pinctrl < 0xfffffffffffff001) {
    if (aw36515_hwen_low < 0xfffffffffffff001) {
      pinctrl_select_state();
    }
    else {
      printk(&DAT_00102bee,"aw36515_pinctrl_set",0,0);
    }
    if (_debug_mask != 0) {
      printk(&DAT_00102d18,"aw36515_pinctrl_set",0,0);
    }
  }
  else {
    printk(&DAT_00102b14,"aw36515_pinctrl_set");
  }
  aw36515_decouple_mode = 0;
  aw36515_keepstate_decouple_mode = 0;
  return 0;
}

