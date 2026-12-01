// aw862xx_set_repeat_seq  entry=001089f0

void aw862xx_set_repeat_seq(long param_1,undefined1 param_2)

{
  int iVar1;
  undefined1 *puVar2;
  undefined2 *puVar3;
  undefined8 *in_x18;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  puVar2 = (undefined1 *)__kmalloc(2,0xcc0);
  *puVar2 = 10;
  puVar2[1] = param_2;
  iVar1 = i2c_transfer_buffer_flags(*(undefined8 *)(param_1 + 0x370),puVar2,2,0);
  if (iVar1 < 0) {
    printk(&DAT_00118375,"haptic_nv",0x81,"haptic_nv_i2c_writes",10);
  }
  kfree(puVar2);
  puVar3 = (undefined2 *)__kmalloc(2,0xcc0);
  *puVar3 = 0xb;
  iVar1 = i2c_transfer_buffer_flags(*(undefined8 *)(param_1 + 0x370),puVar3,2,0);
  if (iVar1 < 0) {
    printk(&DAT_00118375,"haptic_nv",0x81,"haptic_nv_i2c_writes",0xb);
  }
  kfree(puVar3);
  haptic_nv_i2c_write_bits(param_1,0x12,0xffffff0f,0xf0);
  return;
}

