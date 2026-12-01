// aw862xx_set_base_addr  entry=00108b00

void aw862xx_set_base_addr(long param_1)

{
  uint uVar1;
  int iVar2;
  undefined1 *puVar3;
  undefined8 *in_x18;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  printk(&DAT_00117f6f,"haptic_nv",0x356,"aw862xx_set_base_addr");
  uVar1 = *(uint *)(param_1 + 900);
  haptic_nv_i2c_write_bits(param_1,0x2d,0xfffffff0,uVar1 >> 8);
  puVar3 = (undefined1 *)__kmalloc(2,0xcc0);
  *puVar3 = 0x2e;
  puVar3[1] = (char)uVar1;
  iVar2 = i2c_transfer_buffer_flags(*(undefined8 *)(param_1 + 0x370),puVar3,2,0);
  if (iVar2 < 0) {
    printk(&DAT_00118375,"haptic_nv",0x81,"haptic_nv_i2c_writes",0x2e);
  }
  kfree(puVar3);
  return;
}

