// aw862xx_set_rtp_data  entry=001084b4

void aw862xx_set_rtp_data(long param_1,void *param_2,uint param_3)

{
  int iVar1;
  undefined1 *puVar2;
  undefined8 *in_x18;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  puVar2 = (undefined1 *)__kmalloc(param_3 + 1,0xcc0);
  *puVar2 = 0x32;
  memcpy(puVar2 + 1,param_2,(ulong)param_3);
  iVar1 = i2c_transfer_buffer_flags(*(undefined8 *)(param_1 + 0x370),puVar2,param_3 + 1,0);
  if (iVar1 < 0) {
    printk(&DAT_00118375,"haptic_nv",0x81,"haptic_nv_i2c_writes",0x32);
  }
  kfree(puVar2);
  return;
}

