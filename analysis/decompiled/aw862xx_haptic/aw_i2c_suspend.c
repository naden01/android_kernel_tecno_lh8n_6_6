// aw_i2c_suspend  entry=0010c968

undefined8 aw_i2c_suspend(long param_1)

{
  code *pcVar1;
  undefined8 *in_x18;
  long lVar2;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  lVar2 = *(long *)(param_1 + 0x98);
  printk(&DAT_00117f6f,"haptic_nv",0xf32,"aw_i2c_suspend");
  mutex_lock(lVar2 + 0x2c0);
  pcVar1 = *(code **)(*(long *)(lVar2 + 0x388) + 0x48);
  if (0x21 < ((ulong)(pcVar1 + -0x1149f0) >> 3 | (long)pcVar1 << 0x3d)) {
    __cfi_slowpath(0x1eb60b6cdedc3d1a,pcVar1);
  }
  (*pcVar1)(lVar2);
  mutex_unlock(lVar2 + 0x2c0);
  return 0;
}

