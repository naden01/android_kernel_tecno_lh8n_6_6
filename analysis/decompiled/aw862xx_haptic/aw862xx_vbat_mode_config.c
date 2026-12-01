// aw862xx_vbat_mode_config  entry=00107d30

void aw862xx_vbat_mode_config(undefined8 param_1,char param_2)

{
  undefined4 uVar1;
  undefined8 *in_x18;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  printk(&DAT_00117f6f,"haptic_nv",0x29a,"aw862xx_vbat_mode_config");
  uVar1 = 0xffffff80;
  if (param_2 != '\x01') {
    uVar1 = 0;
  }
  haptic_nv_i2c_write_bits(param_1,0x43,0xffffff7f,uVar1);
  return;
}

