// init_module  entry=0010552c

int init_module(void)

{
  int iVar1;
  undefined8 *in_x18;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  if (0 < TRAN_THERMAL_LOG) {
    printk(&DAT_0010443d);
  }
  iVar1 = __platform_driver_register(&tran_battery_driver,&__this_module);
  if (iVar1 == 0) {
    tran_proc_limit_current_file = proc_mkdir("tran_chg_limit_current",0);
    if (tran_proc_limit_current_file == 0) {
      printk(&DAT_00104459);
      iVar1 = -0xc;
    }
    else {
      proc_create("limit_current",0x124,tran_proc_limit_current_file,&proc_limit_current_fops);
      if (0 < TRAN_THERMAL_LOG) {
        printk(&DAT_00104b27);
      }
      iVar1 = 0;
    }
  }
  else if (0 < TRAN_THERMAL_LOG) {
    printk(&DAT_00103fbd,"tran_battery_driver_init");
  }
  return iVar1;
}

