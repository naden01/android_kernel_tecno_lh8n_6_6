// nvt_disp_notifier_callback  entry=00105da4

undefined8 nvt_disp_notifier_callback(undefined8 param_1,long param_2,int *param_3)

{
  undefined8 uVar1;
  undefined8 *in_x18;
  code *pcVar2;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  if (param_3 == (int *)0x0) {
    printk(&DAT_00107413,"nvt_disp_notifier_callback",0x69);
    uVar1 = 0xffffffff;
  }
  else {
    if (param_2 == 0) {
      if (*param_3 == 1) {
        printk("[tran_touch-INFO]%s %d:drm notify tp suspends start\n","nvt_disp_notifier_callback",
               0x59);
        mutex_lock(&DAT_00106810);
        cancel_work_sync(&DAT_001068d0);
        if (DAT_00106745 == '\0') {
          printk("[tran_touch-INFO]%s %d:vendor_probe_result is false!\n",
                 "nvt_disp_notifier_callback",0x61);
        }
        else {
          state_change_machine(1,DAT_00106748);
          pcVar2 = *(code **)(*(long *)(DAT_001069c0 + 0x30) + 8);
          __cfi_slowpath(0x5b83a3fd302a5421,pcVar2);
          (*pcVar2)(0);
        }
        mutex_unlock(&DAT_00106810);
        printk("[tran_touch-INFO]%s %d:drm notify tp suspends end\n","nvt_disp_notifier_callback",
               0x65);
      }
    }
    else if ((param_2 == 1) && (*param_3 == 2)) {
      printk("[tran_touch-INFO]%s %d:drm notify tp resume start\n","nvt_disp_notifier_callback",0x53
            );
      mutex_lock(&DAT_00106810);
      queue_work_on(0x20,DAT_00106898,&DAT_001068d0);
    }
    uVar1 = 0;
  }
  return uVar1;
}

