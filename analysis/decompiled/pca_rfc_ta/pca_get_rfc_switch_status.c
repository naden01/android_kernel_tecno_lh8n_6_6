// pca_get_rfc_switch_status  entry=0010028c

undefined1 pca_get_rfc_switch_status(void)

{
  ulong uVar1;
  long lVar2;
  undefined8 *in_x18;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  uVar1 = power_supply_get_by_name("usb_switch");
  if ((uVar1 == 0) || (0xfffffffffffff000 < uVar1)) {
    printk(&DAT_001014a3,"pca_get_rfc_switch_status");
    lVar2 = 0;
  }
  else {
    lVar2 = power_supply_get_drvdata();
  }
  printk(&DAT_0010127c,"pca_get_rfc_switch_status",*(undefined1 *)(lVar2 + 0x178));
  return *(undefined1 *)(lVar2 + 0x178);
}

