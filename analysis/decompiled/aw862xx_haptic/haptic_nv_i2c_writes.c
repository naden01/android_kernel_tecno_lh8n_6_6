// haptic_nv_i2c_writes  entry=0010ac58

int haptic_nv_i2c_writes(long param_1,undefined1 param_2,void *param_3,uint param_4)

{
  int iVar1;
  undefined1 *puVar2;
  undefined8 *in_x18;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  puVar2 = (undefined1 *)__kmalloc(param_4 + 1,0xcc0);
  *puVar2 = param_2;
  memcpy(puVar2 + 1,param_3,(ulong)param_4);
  iVar1 = i2c_transfer_buffer_flags(*(undefined8 *)(param_1 + 0x370),puVar2,param_4 + 1,0);
  if (iVar1 < 0) {
    printk(&DAT_00118375,"haptic_nv",0x81,"haptic_nv_i2c_writes",param_2);
  }
  kfree(puVar2);
  return iVar1;
}

