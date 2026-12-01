// aw862xx_set_fifo_addr  entry=00108568

void aw862xx_set_fifo_addr(long param_1)

{
  uint uVar1;
  int iVar2;
  undefined1 *puVar3;
  undefined8 *in_x18;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  printk(&DAT_00117f6f,"haptic_nv",0x366,"aw862xx_set_fifo_addr");
  uVar1 = *(uint *)(param_1 + 900);
  iVar2 = uVar1 - (uVar1 >> 2);
  puVar3 = (undefined1 *)__kmalloc(4,0xcc0);
  puVar3[1] = (byte)(uVar1 >> 5) & 0xf0 | (byte)((uint)iVar2 >> 8) & 0xf;
  puVar3[2] = (char)(uVar1 >> 1);
  *puVar3 = 0x2f;
  puVar3[3] = (char)iVar2;
  iVar2 = i2c_transfer_buffer_flags(*(undefined8 *)(param_1 + 0x370),puVar3,4,0);
  if (iVar2 < 0) {
    printk(&DAT_00118375,"haptic_nv",0x81,"haptic_nv_i2c_writes",0x2f);
  }
  kfree(puVar3);
  return;
}

