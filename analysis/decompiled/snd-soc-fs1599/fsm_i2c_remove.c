// fsm_i2c_remove  entry=001062b0

undefined8 fsm_i2c_remove(long param_1)

{
  long lVar1;
  long *plVar2;
  undefined8 uVar3;
  ulong uVar4;
  undefined8 *in_x18;
  long lVar5;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  lVar5 = *(long *)(param_1 + 0xb8);
  if (lVar5 == 0) {
    printk(&DAT_001094e3,"fsm_i2c_remove");
    uVar3 = 0xffffffea;
  }
  else {
    if (*(long *)(lVar5 + 0x18) != 0) {
      cancel_delayed_work_sync(lVar5 + 0x130);
      cancel_delayed_work_sync(lVar5 + 0xa8);
      destroy_workqueue(*(undefined8 *)(lVar5 + 0x18));
    }
    if (*(int *)(lVar5 + 0x2f0) == 0) {
      if (DAT_00108c78 != 0) {
        misc_deregister(&g_fsm_misc);
      }
      g_fsm_pdev = 0;
    }
    mutex_lock(&g_fsm_mutex);
    uVar4 = __list_del_entry_valid(lVar5 + 8);
    if ((uVar4 & 1) != 0) {
      lVar1 = *(long *)(lVar5 + 8);
      plVar2 = *(long **)(lVar5 + 0x10);
      *(long **)(lVar1 + 8) = plVar2;
      *plVar2 = lVar1;
    }
    *(undefined8 *)(lVar5 + 8) = 0xdead000000000100;
    *(undefined8 *)(lVar5 + 0x10) = 0xdead000000000122;
    if (*(long *)(lVar5 + 0x2c0) != 0) {
      kfree();
      *(undefined8 *)(lVar5 + 0x2c0) = 0;
    }
    g_fsm_config = g_fsm_config + -1;
    mutex_unlock(&g_fsm_mutex);
    if (*(uint *)(lVar5 + 0x2ec) < 0x200) {
      devm_gpio_free(param_1 + 0x20);
    }
    if (*(uint *)(lVar5 + 0x2e8) < 0x200) {
      devm_gpio_free(param_1 + 0x20);
    }
    devm_kfree(param_1 + 0x20,lVar5);
    _dev_info(param_1 + 0x20,"i2c removed");
    uVar3 = 0;
  }
  return uVar3;
}

