// aw8624_set_base_addr  entry=00103d00

void aw8624_set_base_addr(long param_1)

{
  ushort uVar1;
  int iVar2;
  undefined1 *puVar3;
  undefined8 *in_x18;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  uVar1 = *(ushort *)(param_1 + 900);
  printk(&DAT_00117f6f,"haptic_nv",0x3db,"aw8624_set_base_addr");
  puVar3 = (undefined1 *)__kmalloc(3,0xcc0);
  *puVar3 = 0x21;
  *(ushort *)(puVar3 + 1) = uVar1 >> 8 | uVar1 << 8;
  iVar2 = i2c_transfer_buffer_flags(*(undefined8 *)(param_1 + 0x370),puVar3,3,0);
  if (iVar2 < 0) {
    printk(&DAT_00118375,"haptic_nv",0x81,"haptic_nv_i2c_writes",0x21);
  }
  kfree(puVar3);
  return;
}

