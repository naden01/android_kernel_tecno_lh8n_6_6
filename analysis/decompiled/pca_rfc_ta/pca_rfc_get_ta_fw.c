// pca_rfc_get_ta_fw  entry=00100944

int pca_rfc_get_ta_fw(long param_1)

{
  int iVar1;
  undefined8 *in_x18;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  iVar1 = prop_ta_device_get_fwcode(*(undefined8 *)(*(long *)(param_1 + 0x6b0) + 0x18));
  if (iVar1 < 0) {
    printk(&DAT_00101767,iVar1);
  }
  else {
    iVar1 = 0;
  }
  return iVar1;
}

