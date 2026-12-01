// rfc_prop_ta_enable_wdt  entry=00101b84

void rfc_prop_ta_enable_wdt(long param_1,uint param_2)

{
  code *pcVar1;
  undefined8 *in_x18;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  pcVar1 = __typeid__ZTSFiP8rfc_infohhE_global_addr;
  if ((param_2 & 1) == 0) {
    pcVar1 = rfc_ta_i2c_clr8_cfi_jt;
  }
  _dev_info(*(undefined8 *)(param_1 + -0x10),"%s %d\n","rfc_prop_ta_enable_wdt",param_2 & 1);
  (*pcVar1)((undefined8 *)(param_1 + -0x10),0xb1,2);
  return;
}

