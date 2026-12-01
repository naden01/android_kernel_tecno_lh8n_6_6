// water_detect_monitor  entry=00100bdc

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined8 water_detect_monitor(long param_1)

{
  long lVar1;
  ulong uVar2;
  long lVar3;
  undefined8 *in_x18;
  undefined8 unaff_x30;
  undefined8 local_60;
  undefined8 local_58;
  undefined8 uStack_50;
  undefined8 local_48;
  undefined8 uStack_40;
  long local_38;
  
  *in_x18 = unaff_x30;
  local_38 = ___stack_chk_guard;
  uVar2 = kthread_should_stop();
  if ((uVar2 & 1) == 0) {
    lVar1 = param_1 + 0x48;
    do {
      if ((*(int *)(param_1 + 0x60) < 1) && (uVar2 = kthread_should_stop(), (uVar2 & 1) == 0)) {
        local_48 = 0;
        uStack_40 = 0;
        local_58 = 0;
        uStack_50 = 0;
        local_60 = 0;
        init_wait_entry(&local_60,0);
        lVar3 = prepare_to_wait_event(lVar1,&local_60,1);
        if (*(int *)(param_1 + 0x60) < 1) {
          do {
            uVar2 = kthread_should_stop();
            if ((uVar2 & 1) != 0) break;
            if (lVar3 != 0) goto LAB_00100cbc;
            schedule();
            lVar3 = prepare_to_wait_event(lVar1,&local_60,1);
          } while (*(int *)(param_1 + 0x60) < 1);
        }
        finish_wait(lVar1,&local_60);
      }
LAB_00100cbc:
      uVar2 = kthread_should_stop();
      if ((uVar2 & 1) != 0) break;
      __pm_stay_awake(*(undefined8 *)(param_1 + 0xb8));
      mutex_lock(param_1 + 0xc0);
      if ((0 < *(int *)(param_1 + 0x60)) && (*(char *)(param_1 + 0xf4) == '\0')) {
        *(undefined4 *)(param_1 + 0x60) = 0;
        wd_update_status(param_1);
      }
      mutex_unlock(param_1 + 0xc0);
      __pm_relax(*(undefined8 *)(param_1 + 0xb8));
      uVar2 = kthread_should_stop();
    } while ((uVar2 & 1) == 0);
  }
  if (___stack_chk_guard != local_38) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return 0;
}

