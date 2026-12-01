// ftf_fb_notifier_callback  entry=0010e24c

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void ftf_fb_notifier_callback(undefined8 param_1,long param_2,int *param_3)

{
  undefined8 uVar1;
  undefined8 *in_x18;
  undefined8 unaff_x30;
  char *local_38;
  undefined8 uStack_30;
  long local_28;
  
  *in_x18 = unaff_x30;
  local_28 = ___stack_chk_guard;
  local_38 = (char *)0x0;
  uStack_30 = 0;
  if (param_2 == 1) {
    printk(&DAT_001181b8,"ftf_fb_notifier_callback",0x10f);
    if (*param_3 == 1) {
      local_38 = "FF_SCREEN_OFF";
    }
    else if (*param_3 == 0) {
      local_38 = "FF_SCREEN_ON";
    }
    else {
      local_38 = "FF_SCREEN_??";
    }
    uStack_30 = 0;
    kobject_uevent_env(*(undefined8 *)(g_tran_fp_datap + 0x2a0),2,&local_38);
    printk(&DAT_0011218d,"ftf_fb_notifier_callback",0x121);
    uVar1 = 1;
  }
  else {
    uVar1 = 0;
  }
  if (___stack_chk_guard != local_28) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail(uVar1);
  }
  return;
}

