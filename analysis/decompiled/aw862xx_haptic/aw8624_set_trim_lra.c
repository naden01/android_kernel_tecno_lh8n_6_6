// aw8624_set_trim_lra  entry=00103dc4

void aw8624_set_trim_lra(long param_1,byte param_2)

{
  int iVar1;
  undefined1 *puVar2;
  undefined8 *in_x18;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  puVar2 = (undefined1 *)__kmalloc(2,0xcc0);
  *puVar2 = 0x5b;
  puVar2[1] = param_2 & 0x3f;
  iVar1 = i2c_transfer_buffer_flags(*(undefined8 *)(param_1 + 0x370),puVar2,2,0);
  if (iVar1 < 0) {
    printk(&DAT_00118375,"haptic_nv",0x81,"haptic_nv_i2c_writes",0x5b);
  }
  kfree(puVar2);
  return;
}

