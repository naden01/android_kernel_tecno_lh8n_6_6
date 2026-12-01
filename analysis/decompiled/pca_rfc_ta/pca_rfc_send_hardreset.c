// pca_rfc_send_hardreset  entry=00101008

void pca_rfc_send_hardreset(long param_1)

{
  undefined8 *in_x18;
  long lVar1;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  lVar1 = *(long *)(param_1 + 0x6b0);
  printk(&DAT_001015dd,"pca_rfc_send_hardreset");
  prop_ta_device_enable_wdt(*(undefined8 *)(lVar1 + 0x18),0);
  prop_ta_device_set_voltage_current(*(undefined8 *)(lVar1 + 0x18),0x14b4,3000);
  return;
}

