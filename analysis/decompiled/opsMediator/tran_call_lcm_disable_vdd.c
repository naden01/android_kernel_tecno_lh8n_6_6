// tran_call_lcm_disable_vdd  entry=00100254

void tran_call_lcm_disable_vdd(void)

{
  code *pcVar1;
  undefined8 *in_x18;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  pcVar1 = tran_module_intf_0_3;
  if (tran_module_intf_0_3 != (code *)0x0) {
    if (1 < ((ulong)(tran_module_intf_0_3 + -0x1002f8) >> 3 | (long)tran_module_intf_0_3 << 0x3d)) {
      __cfi_slowpath(0x7e04a0fb7ad8bcd5,tran_module_intf_0_3);
    }
    (*pcVar1)();
  }
  return;
}

