// fsm_i2c_shutdown  entry=001086f4

void fsm_i2c_shutdown(long param_1)

{
  long lVar1;
  code *pcVar2;
  undefined8 *in_x18;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  lVar1 = *(long *)(param_1 + 0xb8);
  if (lVar1 == 0) {
    printk(&DAT_001094e3,"fsm_i2c_shutdown");
  }
  else {
    pcVar2 = *(code **)(lVar1 + 0x240);
    if (pcVar2 == (code *)0x0) {
      printk(&DAT_00109ab3,"fsm_stub_shut_down",*(undefined1 *)(lVar1 + 0x2c9));
    }
    else {
      if (2 < ((ulong)(pcVar2 + -0x108800) >> 3 | (long)pcVar2 << 0x3d)) {
        __cfi_slowpath(0x18f5bb1f4c60bc2,pcVar2);
      }
      (*pcVar2)(lVar1);
    }
    _dev_info(param_1 + 0x20,"i2c shutdowned");
  }
  return;
}

