// tran_selftest_open  entry=00104de8

undefined8 tran_selftest_open(undefined8 param_1,undefined8 param_2)

{
  code *pcVar1;
  undefined8 *in_x18;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  printk("[tran_touch-INFO]%s %d:tran_selftest_open\n","tran_selftest_open",0x2f6);
  pcVar1 = *(code **)(*(long *)(DAT_001069c0 + 0x30) + 0x48);
  if (3 < ((ulong)(pcVar1 + -0x106090) >> 3 | (long)pcVar1 << 0x3d)) {
    __cfi_slowpath(0xf7237fe6fc535ac8,pcVar1);
  }
  (*pcVar1)(param_1,param_2);
  return 0;
}

