// aw36515_work_disable_ch1  entry=00100c18

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void aw36515_work_disable_ch1(void)

{
  long lVar1;
  long lVar2;
  int iVar3;
  byte bVar4;
  undefined8 *in_x18;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  if (_debug_mask != 0) {
    printk(&DAT_0010255a,"aw36515_work_disable_ch1");
  }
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
  return;
}

