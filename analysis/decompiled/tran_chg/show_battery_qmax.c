// show_battery_qmax  entry=00103258

long show_battery_qmax(undefined8 param_1,undefined8 param_2,char *param_3)

{
  int iVar1;
  undefined8 *in_x18;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  if (0 < TRAN_THERMAL_LOG) {
    printk(&DAT_00104238,"show_battery_qmax",g_tran_qmax);
  }
  iVar1 = sprintf(param_3,"%d\n",(ulong)g_tran_qmax);
  return (long)iVar1;
}

