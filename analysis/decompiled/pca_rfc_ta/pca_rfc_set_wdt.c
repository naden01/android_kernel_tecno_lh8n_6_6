// pca_rfc_set_wdt  entry=00100f68

void pca_rfc_set_wdt(long param_1,undefined4 param_2)

{
  undefined8 *in_x18;
  long lVar1;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  lVar1 = *(long *)(param_1 + 0x6b0);
  printk(&DAT_0010154c,"pca_rfc_set_wdt");
  prop_ta_device_set_wdt(*(undefined8 *)(lVar1 + 0x18),param_2);
  return;
}

