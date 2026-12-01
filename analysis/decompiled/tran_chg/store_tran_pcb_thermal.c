// store_tran_pcb_thermal  entry=00102a70

ulong store_tran_pcb_thermal(undefined8 param_1,undefined8 param_2,char *param_3,ulong param_4)

{
  int iVar1;
  undefined8 *in_x18;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  iVar1 = sscanf(param_3,"[%d,%d,%d,%d,%d]",&Tpcb_step_one,&Tpcb_deal_curr_one,&Tpcb_step_two,
                 &Tpcb_deal_curr_two,(int *)&Tmin_curr);
  if (iVar1 == 5) {
    Tpcb_store_ok = 1;
    if ((DAT_001036cc < 2000000) || (999999 < Tmin_curr)) {
      if (Tmin_curr >> 8 < 0xc35) {
        Tmin_curr = 800000;
      }
    }
    else {
      Tmin_curr = 1000000;
    }
  }
  else {
    Tpcb_store_ok = 0;
    if (0 < TRAN_THERMAL_LOG) {
      printk(&DAT_00104608,Tpcb_step_one,Tpcb_deal_curr_one,Tpcb_step_two,Tpcb_deal_curr_two,
             Tmin_curr,0);
      if (0 < TRAN_THERMAL_LOG) {
        printk(&DAT_00104522,param_3,param_4 & 0xffffffff);
      }
    }
  }
  return param_4;
}

