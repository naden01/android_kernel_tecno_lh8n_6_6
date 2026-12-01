// pca_rfc_enable_wdt  entry=00100fb8

void pca_rfc_enable_wdt(long param_1,uint param_2)

{
  undefined8 *in_x18;
  long lVar1;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  lVar1 = *(long *)(param_1 + 0x6b0);
  printk(&DAT_0010125d,"pca_rfc_enable_wdt");
  prop_ta_device_enable_wdt(*(undefined8 *)(lVar1 + 0x18),param_2 & 1);
  return;
}

