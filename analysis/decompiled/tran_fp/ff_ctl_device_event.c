// ff_ctl_device_event  entry=0010e108

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void ff_ctl_device_event(long param_1)

{
  undefined4 uVar1;
  undefined8 *in_x18;
  undefined8 uVar2;
  undefined8 unaff_x30;
  undefined *local_38;
  undefined8 uStack_30;
  long local_28;
  
  *in_x18 = unaff_x30;
  local_28 = ___stack_chk_guard;
  local_38 = PTR_s_FF_INTERRUPT_001199e8;
  uStack_30 = DAT_001199f0;
  uVar2 = *(undefined8 *)(param_1 + -0x88);
  uVar1 = jiffies_to_msecs(500);
  pm_wakeup_ws_event(uVar2,uVar1,0);
  kobject_uevent_env(*(undefined8 *)(param_1 + -0x28),2,&local_38);
  if (___stack_chk_guard != local_28) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}

