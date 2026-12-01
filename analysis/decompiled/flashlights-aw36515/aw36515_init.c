// aw36515_init  entry=00100218

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int aw36515_init(void)

{
  long lVar1;
  long lVar2;
  int iVar3;
  undefined8 *in_x18;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  if (aw36515_pinctrl < 0xfffffffffffff001) {
    if (_aw36515_hwen_high < 0xfffffffffffff001) {
      pinctrl_select_state();
    }
    else {
      printk(&DAT_00102bee,"aw36515_pinctrl_set",0,1);
    }
    if (_debug_mask != 0) {
      printk(&DAT_00102d18,"aw36515_pinctrl_set",0,1);
    }
  }
  else {
    printk(&DAT_00102b14,"aw36515_pinctrl_set");
  }
  msleep(5);
  lVar2 = aw36515_i2c_client;
  lVar1 = *(long *)(aw36515_i2c_client + 0xb8) + 0x10;
  mutex_lock(lVar1);
  iVar3 = i2c_smbus_write_byte_data(lVar2,1,0);
  mutex_unlock(lVar1);
  if (iVar3 < 0) {
    printk(&DAT_0010297e,"aw36515_write_reg",1);
  }
  lVar2 = aw36515_i2c_client;
  aw36515_reg_enable = 0;
  lVar1 = *(long *)(aw36515_i2c_client + 0xb8) + 0x10;
  mutex_lock(lVar1);
  iVar3 = i2c_smbus_write_byte_data(lVar2,8,0xf);
  mutex_unlock(lVar1);
  if (iVar3 < 0) {
    printk(&DAT_0010297e,"aw36515_write_reg",8);
  }
  aw36515_decouple_mode = 0;
  aw36515_keepstate_decouple_mode = 0;
  return iVar3;
}

