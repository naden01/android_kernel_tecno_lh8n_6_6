// aw8624_set_fifo_addr  entry=00103778

void aw8624_set_fifo_addr(long param_1)

{
  uint uVar1;
  uint uVar2;
  int iVar3;
  undefined1 *puVar4;
  undefined8 *in_x18;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  uVar1 = *(uint *)(param_1 + 900);
  printk(&DAT_00117f6f,"haptic_nv",999,"aw8624_set_fifo_addr");
  uVar2 = uVar1 - (uVar1 >> 2);
  puVar4 = (undefined1 *)__kmalloc(5,0xcc0);
  *puVar4 = 0x23;
  *(uint *)(puVar4 + 1) =
       ((uVar2 & 0xffff) >> 8 | (uVar2 & 0xff) << 8) << 0x10 | (uVar1 & 0x1fe) << 7 |
       uVar1 >> 9 & 0xff;
  iVar3 = i2c_transfer_buffer_flags(*(undefined8 *)(param_1 + 0x370),puVar4,5,0);
  if (iVar3 < 0) {
    printk(&DAT_00118375,"haptic_nv",0x81,"haptic_nv_i2c_writes",0x23);
  }
  kfree(puVar4);
  return;
}

