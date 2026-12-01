// show_tran_pcb_thermal  entry=00102984

long show_tran_pcb_thermal(undefined8 param_1,undefined8 param_2,char *param_3)

{
  int iVar1;
  int iVar2;
  undefined8 *in_x18;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  iVar2 = thermal_get_ap_ntc_temp();
  if (0 < TRAN_THERMAL_LOG) {
    iVar1 = 0;
    if (iVar2 != -0x1f018) {
      iVar1 = iVar2;
    }
    printk(&DAT_00104275,iVar1,Tpcb_store_ok);
    if (0 < TRAN_THERMAL_LOG) {
      printk(&DAT_00104c89,Tpcb_step_one,Tpcb_deal_curr_one,Tpcb_step_two,Tpcb_deal_curr_two,
             Tmin_curr);
    }
  }
  iVar2 = sprintf(param_3,
                  "Please: echo [num1,num2,num3,num4,num5] > pcb_thermal_debug\n Tpcb_step_one=%d,\n Tpcb_deal_curr_one=%d,\n Tpcb_step_two=%d,\n Tpcb_deal_curr_two=%d,\n Tmin_curr=%d,\n Tpcb_store_ok=%u,\n"
                  ,Tpcb_step_one,Tpcb_deal_curr_one,Tpcb_step_two,Tpcb_deal_curr_two,Tmin_curr,
                  Tpcb_store_ok);
  return (long)iVar2;
}

