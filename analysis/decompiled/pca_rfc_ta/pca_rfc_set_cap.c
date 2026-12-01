// pca_rfc_set_cap  entry=001008b4

int pca_rfc_set_cap(long param_1,undefined8 param_2,undefined4 param_3,undefined4 param_4)

{
  int iVar1;
  undefined8 *in_x18;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  iVar1 = prop_ta_device_set_voltage_current
                    (*(undefined8 *)(*(long *)(param_1 + 0x6b0) + 0x18),param_3,param_4);
  if (iVar1 < 0) {
    printk(&DAT_001014ef,iVar1);
  }
  else {
    printk(&DAT_00101397,"pca_rfc_set_cap",param_3,param_4,iVar1);
    iVar1 = 0;
  }
  return iVar1;
}

