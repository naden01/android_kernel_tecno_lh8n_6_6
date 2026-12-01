// read_chipid  entry=0010ca64

int read_chipid(long param_1,undefined1 *param_2,char param_3)

{
  int iVar1;
  undefined8 *in_x18;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  iVar1 = i2c_smbus_read_byte_data(*(undefined8 *)(param_1 + 0x370),0);
  if (iVar1 < 0) {
    if (param_3 == '\0') {
      printk(&DAT_0011889a,"haptic_nv",0x149,"read_chipid");
    }
    else {
      printk(&DAT_00119998,"haptic_nv",0x14b,"read_chipid",0);
    }
    usleep_range(2000,3000);
    iVar1 = i2c_smbus_read_byte_data(*(undefined8 *)(param_1 + 0x370),0);
    if (iVar1 < 0) {
      if (param_3 == '\0') {
        printk(&DAT_0011889a,"haptic_nv",0x149,"read_chipid");
      }
      else {
        printk(&DAT_00119998,"haptic_nv",0x14b,"read_chipid",1);
      }
      usleep_range(2000,3000);
      iVar1 = i2c_smbus_read_byte_data(*(undefined8 *)(param_1 + 0x370),0);
      if (iVar1 < 0) {
        if (param_3 == '\0') {
          printk(&DAT_0011889a,"haptic_nv",0x149,"read_chipid");
        }
        else {
          printk(&DAT_00119998,"haptic_nv",0x14b,"read_chipid",2);
        }
        usleep_range(2000,3000);
        iVar1 = i2c_smbus_read_byte_data(*(undefined8 *)(param_1 + 0x370),0);
        if (iVar1 < 0) {
          if (param_3 == '\0') {
            printk(&DAT_0011889a,"haptic_nv",0x149,"read_chipid");
          }
          else {
            printk(&DAT_00119998,"haptic_nv",0x14b,"read_chipid",3);
          }
          usleep_range(2000,3000);
          iVar1 = i2c_smbus_read_byte_data(*(undefined8 *)(param_1 + 0x370),0);
          if (iVar1 < 0) {
            if (param_3 == '\0') {
              printk(&DAT_0011889a,"haptic_nv",0x149,"read_chipid");
            }
            else {
              printk(&DAT_00119998,"haptic_nv",0x14b,"read_chipid",4,iVar1);
            }
            usleep_range(2000,3000);
            return iVar1;
          }
        }
      }
    }
  }
  *param_2 = (char)iVar1;
  return iVar1;
}

