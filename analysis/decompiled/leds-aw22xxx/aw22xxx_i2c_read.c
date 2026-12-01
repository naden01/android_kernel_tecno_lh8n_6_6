// aw22xxx_i2c_read  entry=00100d90

int aw22xxx_i2c_read(undefined8 *param_1,undefined4 param_2,undefined1 *param_3)

{
  int iVar1;
  undefined8 *in_x18;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  iVar1 = i2c_smbus_read_byte_data(*param_1);
  if (iVar1 < 0) {
    printk(&DAT_00105a5c,"aw22xxx_i2c_read",0,iVar1);
    msleep(1);
    iVar1 = i2c_smbus_read_byte_data(*param_1,param_2);
    if (iVar1 < 0) {
      printk(&DAT_00105a5c,"aw22xxx_i2c_read",1,iVar1);
      msleep(1);
      return iVar1;
    }
  }
  *param_3 = (char)iVar1;
  return iVar1;
}

