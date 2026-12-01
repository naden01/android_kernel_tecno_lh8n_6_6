// cdfinger_thread_func  entry=0010c760

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined8 cdfinger_thread_func(long param_1)

{
  undefined4 uVar1;
  ulong uVar2;
  long lVar3;
  undefined8 *in_x18;
  undefined8 uVar4;
  undefined8 unaff_x30;
  undefined8 local_90;
  undefined8 local_88;
  undefined8 uStack_80;
  undefined8 local_78;
  undefined8 uStack_70;
  long local_68;
  
  *in_x18 = unaff_x30;
  local_68 = ___stack_chk_guard;
  do {
    if (*(int *)(param_1 + 0x468) == 0) {
      local_78 = 0;
      uStack_70 = 0;
      local_88 = 0;
      uStack_80 = 0;
      local_90 = 0;
      init_wait_entry(&local_90,0);
      while( true ) {
        lVar3 = prepare_to_wait_event(&waiter,&local_90,1);
        if (*(int *)(param_1 + 0x468) != 0) break;
        if (lVar3 != 0) goto LAB_0010c828;
        schedule();
      }
      finish_wait(&waiter,&local_90);
    }
LAB_0010c828:
    printk(&DAT_001191df,"cdfinger_thread_func",0xf7);
    uVar4 = *(undefined8 *)(param_1 + 0x240);
    *(undefined4 *)(param_1 + 0x468) = 0;
    uVar1 = jiffies_to_msecs(0x2ee);
    pm_wakeup_ws_event(uVar4,uVar1,0);
    if (*(int *)(param_1 + 0x474) == 4) {
      if (*(int *)(param_1 + 0x470) == 0) {
        input_event(*(undefined8 *)(param_1 + 0x138),1,0xfe,1);
        input_event(*(undefined8 *)(param_1 + 0x138),0,0,0);
        *(undefined4 *)(param_1 + 0x470) = 1;
      }
    }
    else if (*(int *)(param_1 + 0x474) == 2) {
      *(undefined4 *)(param_1 + 0x46c) = 0;
      *(undefined4 *)(param_1 + 0x410) = 1;
      __wake_up(param_1 + 0x248,1,1,0);
      lVar3 = g_tran_fp_datap;
      printk(&DAT_001191bd,"cdfinger_async_Report",0x49);
      kill_fasync(lVar3 + 0x460,0x1d,1);
      printk(&DAT_00118618,"cdfinger_async_Report",0x4b);
      del_timer_sync(param_1 + 0x418);
    }
    uVar2 = kthread_should_stop();
    if ((uVar2 & 1) != 0) {
      printk(&DAT_00114947,"cdfinger_thread_func",0x10d);
      if (___stack_chk_guard != local_68) {
                    /* WARNING: Subroutine does not return */
        __stack_chk_fail();
      }
      return 0xffffffff;
    }
  } while( true );
}

