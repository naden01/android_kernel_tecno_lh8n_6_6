// aw36515_set_level  entry=00101b18

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void aw36515_set_level(int param_1,uint param_2)

{
  long lVar1;
  long lVar2;
  undefined1 uVar3;
  code *pcVar4;
  int iVar5;
  undefined8 *in_x18;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  lVar1 = aw36515_i2c_client;
  if (param_1 == 1) {
    param_2 = param_2 & ((int)param_2 >> 0x1f ^ 0xffffffffU);
    if (0x1c < (int)param_2) {
      param_2 = 0x1d;
    }
    if (0x1d < param_2) {
LAB_00101d6c:
                    /* WARNING: Does not return */
      pcVar4 = (code *)SoftwareBreakpoint(0x5512,0x101d70);
      (*pcVar4)();
    }
    lVar2 = *(long *)(aw36515_i2c_client + 0xb8) + 0x10;
    mutex_lock(lVar2);
    iVar5 = i2c_smbus_write_byte_data(lVar1,6,(&aw36515_torch_level)[param_2]);
    mutex_unlock(lVar2);
    if (iVar5 < 0) {
      printk(&DAT_0010297e,"aw36515_write_reg",6);
    }
    lVar2 = aw36515_i2c_client;
    lVar1 = *(long *)(aw36515_i2c_client + 0xb8) + 0x10;
    aw36515_level_ch2 = param_2;
    mutex_lock(lVar1);
    iVar5 = i2c_smbus_write_byte_data(lVar2,4,(&aw36515_flash_level)[param_2]);
    mutex_unlock(lVar1);
    if (iVar5 < 0) {
      printk(&DAT_0010297e,"aw36515_write_reg",4);
    }
  }
  else if (param_1 == 0) {
    param_2 = param_2 & ((int)param_2 >> 0x1f ^ 0xffffffffU);
    if (0 < (int)param_2) {
      param_2 = 1;
    }
    if (1 < param_2) goto LAB_00101d6c;
    uVar3 = (&aw36515_torch_level_sub)[param_2];
    if (_debug_mask != 0) {
      printk(&DAT_001027b8,"aw36515_set_level_ch1",uVar3);
    }
    lVar2 = aw36515_i2c_client;
    lVar1 = *(long *)(aw36515_i2c_client + 0xb8) + 0x10;
    mutex_lock(lVar1);
    iVar5 = i2c_smbus_write_byte_data(lVar2,5,uVar3);
    mutex_unlock(lVar1);
    if (iVar5 < 0) {
      printk(&DAT_0010297e,"aw36515_write_reg",5);
    }
    uVar3 = (&aw36515_flash_level_sub)[param_2];
    aw36515_level_ch1 = param_2;
    if (_debug_mask != 0) {
      printk(&DAT_00102b9d,"aw36515_set_level_ch1",uVar3);
    }
    lVar2 = aw36515_i2c_client;
    lVar1 = *(long *)(aw36515_i2c_client + 0xb8) + 0x10;
    mutex_lock(lVar1);
    iVar5 = i2c_smbus_write_byte_data(lVar2,3,uVar3);
    mutex_unlock(lVar1);
    if (iVar5 < 0) {
      printk(&DAT_0010297e,"aw36515_write_reg",3);
    }
  }
  else {
    printk(&DAT_00102a78,"aw36515_set_level");
  }
  return;
}

