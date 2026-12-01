// sf_fb_notifier_callback  entry=0010b394

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined8 sf_fb_notifier_callback(undefined8 param_1,long param_2,int *param_3)

{
  char *param2;
  undefined8 *in_x18;
  undefined8 unaff_x30;
  undefined *local_28;
  undefined8 uStack_20;
  long local_18;
  
  *in_x18 = unaff_x30;
  local_18 = ___stack_chk_guard;
  local_28 = PTR_sf_fb_notifier_callback_screen_status_001199a0;
  uStack_20 = DAT_001199a8;
  if (param_2 == 1) {
    if (*param_3 == 1) {
      param2 = "OFF";
    }
    else {
      if (*param_3 != 0) goto LAB_0010b42c;
      param2 = "ON";
    }
    sprintf(&sf_fb_notifier_callback_screen_status,"SCREEN_STATUS=%s",param2);
    kobject_uevent_env(*(undefined8 *)(g_tran_fp_datap + 0x2a0),2,&local_28);
  }
LAB_0010b42c:
  if (___stack_chk_guard != local_18) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return 0;
}

