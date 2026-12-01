// aw36515_strobe_store  entry=00101804

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined8 aw36515_strobe_store(long param_1)

{
  long lVar1;
  code *pcVar2;
  int iVar3;
  long lVar4;
  byte bVar5;
  byte bVar6;
  undefined8 *in_x18;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  mutex_lock(&aw36515_mutex);
  if (use_count == 0) {
    aw36515_init();
  }
  use_count = use_count + 1;
  if (_debug_mask != 0) {
    printk(&DAT_00102cd7,"aw36515_set_driver");
  }
  mutex_unlock(&aw36515_mutex);
  aw36515_set_level(*(undefined4 *)(param_1 + 0xc),*(undefined4 *)(param_1 + 0x10));
  if (1 < *(uint *)(param_1 + 0xc)) {
                    /* WARNING: Does not return */
    pcVar2 = (code *)SoftwareBreakpoint(0x5512,0x101a2c);
    (*pcVar2)();
  }
  *(undefined4 *)((long)&aw36515_timeout_ms + (ulong)*(uint *)(param_1 + 0xc) * 4) = 0;
  aw36515_enable(*(undefined4 *)(param_1 + 0xc));
  msleep(*(undefined4 *)(param_1 + 0x14));
  lVar1 = aw36515_i2c_client;
  if (*(int *)(param_1 + 0xc) == 1) {
    bVar5 = 0xf1;
    if ((aw36515_reg_enable & 1) != 0) {
      bVar5 = 0xfd;
    }
    lVar4 = *(long *)(aw36515_i2c_client + 0xb8);
    bVar6 = 9;
  }
  else {
    if (*(int *)(param_1 + 0xc) != 0) {
      printk(&DAT_00102a78,"aw36515_disable");
      goto LAB_00101954;
    }
    bVar5 = 0xf2;
    if ((aw36515_reg_enable & 2) != 0) {
      bVar5 = 0xfe;
    }
    lVar4 = *(long *)(aw36515_i2c_client + 0xb8);
    bVar6 = 10;
  }
  aw36515_reg_enable = bVar5 & aw36515_reg_enable;
  bVar6 = aw36515_reg_enable & bVar6;
  mutex_lock(lVar4 + 0x10);
  iVar3 = i2c_smbus_write_byte_data(lVar1,1,bVar6);
  mutex_unlock(lVar4 + 0x10);
  if (iVar3 < 0) {
    printk(&DAT_0010297e,"aw36515_write_reg",1);
  }
  aw36515_level_ch1 = 0xffffffff;
  aw36515_decouple_mode = 0;
  aw36515_keepstate_decouple_mode = 0;
LAB_00101954:
  mutex_lock(&aw36515_mutex);
  use_count = use_count + -1;
  if (use_count == 0) {
    aw36515_uninit();
  }
  if (use_count < 0) {
    use_count = 0;
  }
  if (_debug_mask != 0) {
    printk(&DAT_001028b5,"aw36515_set_driver",use_count);
  }
  mutex_unlock(&aw36515_mutex);
  return 0;
}

