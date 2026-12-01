// pca_rfc_tcp_notifier_call  entry=00100708

undefined8 pca_rfc_tcp_notifier_call(long param_1,long param_2,char *param_3)

{
  undefined8 *in_x18;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  if (param_2 == 0xf) {
    if (*param_3 == '\t') {
      *(int *)(param_1 + 0x20) = *(int *)(param_1 + 0x20) + 1;
      _dev_info(*(undefined8 *)(param_1 + -0x28),"pd hardreset, cnt = %d\n");
    }
    else if (*param_3 == '\0') {
      _dev_info(*(undefined8 *)(param_1 + -0x28),"detached\n");
      *(undefined4 *)(param_1 + 0x20) = 0;
    }
  }
  return 1;
}

