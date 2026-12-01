// aw36515_enable  entry=00101d70

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void aw36515_enable(int param_1)

{
  long lVar1;
  long lVar2;
  byte bVar3;
  uint uVar4;
  int iVar5;
  undefined *puVar6;
  char *pcVar7;
  undefined8 *in_x18;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  if (param_1 == 1) {
    if (aw36515_level_ch2 < 7) {
      aw36515_reg_enable = aw36515_reg_enable | 10;
      if (_debug_mask == 0) goto LAB_00101e68;
      puVar6 = &DAT_00102b67;
      pcVar7 = "aw36515_enable_ch2";
    }
    else {
      aw36515_reg_enable = aw36515_reg_enable | 0xe;
      if (_debug_mask == 0) goto LAB_00101e68;
      puVar6 = &DAT_00102948;
      pcVar7 = "aw36515_enable_ch2";
    }
  }
  else {
    if (param_1 != 0) {
      printk(&DAT_00102a78,"aw36515_enable");
      return;
    }
    if (aw36515_level_ch1 < 1) {
      aw36515_reg_enable = aw36515_reg_enable | 9;
      if (_debug_mask == 0) goto LAB_00101e68;
      puVar6 = &DAT_0010273e;
    }
    else {
      aw36515_reg_enable = aw36515_reg_enable | 0xd;
      if (_debug_mask == 0) goto LAB_00101e68;
      puVar6 = &DAT_00102ddc;
    }
    pcVar7 = "aw36515_enable_ch1";
  }
  printk(puVar6,pcVar7);
LAB_00101e68:
  bVar3 = aw36515_reg_enable;
  lVar2 = aw36515_i2c_client;
  lVar1 = *(long *)(aw36515_i2c_client + 0xb8) + 0x10;
  mutex_lock(lVar1);
  uVar4 = i2c_smbus_read_byte_data(lVar2,1);
  mutex_unlock(lVar1);
  lVar2 = aw36515_i2c_client;
  lVar1 = *(long *)(aw36515_i2c_client + 0xb8) + 0x10;
  mutex_lock(lVar1);
  iVar5 = i2c_smbus_write_byte_data(lVar2,1,bVar3 | uVar4);
  mutex_unlock(lVar1);
  if (iVar5 < 0) {
    printk(&DAT_0010297e,"aw36515_write_reg",1);
  }
  return;
}

