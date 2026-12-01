// show_tran_cam  entry=001028a4

long show_tran_cam(undefined8 param_1,undefined8 param_2,char *param_3)

{
  int iVar1;
  int iVar2;
  undefined8 *in_x18;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  iVar1 = thermal_get_ap_ntc_temp();
  iVar2 = 0;
  if (iVar1 != -0x1f018) {
    iVar2 = iVar1;
  }
  if (0 < TRAN_THERMAL_LOG) {
    printk(&DAT_00104e57,iVar2);
  }
  iVar2 = sprintf(param_3,"%d\n",(ulong)(uint)(iVar2 / 1000));
  return (long)iVar2;
}

