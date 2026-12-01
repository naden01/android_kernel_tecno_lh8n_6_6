// aw22xxx_i2c_write  entry=00100ce8

void aw22xxx_i2c_write(undefined8 *param_1,undefined4 param_2,undefined4 param_3)

{
  int iVar1;
  undefined8 *in_x18;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  iVar1 = i2c_smbus_write_byte_data(*param_1);
  if (iVar1 < 0) {
    printk(&DAT_001054ef,"aw22xxx_i2c_write",0,iVar1);
    msleep(1);
    iVar1 = i2c_smbus_write_byte_data(*param_1,param_2,param_3);
    if (iVar1 < 0) {
      printk(&DAT_001054ef,"aw22xxx_i2c_write",1,iVar1);
      msleep(1);
    }
  }
  return;
}

