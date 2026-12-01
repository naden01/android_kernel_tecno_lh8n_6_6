// pca_rfc_get_measure_cap  entry=0010099c

int pca_rfc_get_measure_cap(long param_1,undefined4 *param_2,undefined4 *param_3)

{
  int iVar1;
  undefined8 *in_x18;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  iVar1 = prop_ta_device_get_output_voltage_current
                    (*(undefined8 *)(*(long *)(param_1 + 0x6b0) + 0x18));
  if (iVar1 < 0) {
    printk(&DAT_001015b6,iVar1);
  }
  else {
    printk(&DAT_00101699,"pca_rfc_get_measure_cap",*param_2,*param_3);
    iVar1 = 0;
  }
  return iVar1;
}

