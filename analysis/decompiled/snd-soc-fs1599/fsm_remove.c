// fsm_remove  entry=00104ca4

void fsm_remove(long param_1)

{
  long lVar1;
  long *plVar2;
  ulong uVar3;
  undefined8 *in_x18;
  undefined8 unaff_x30;
  
  if (param_1 != 0) {
    *in_x18 = unaff_x30;
    mutex_lock(&g_fsm_mutex);
    uVar3 = __list_del_entry_valid(param_1 + 8);
    if ((uVar3 & 1) != 0) {
      lVar1 = *(long *)(param_1 + 8);
      plVar2 = *(long **)(param_1 + 0x10);
      *(long **)(lVar1 + 8) = plVar2;
      *plVar2 = lVar1;
    }
    *(undefined8 *)(param_1 + 8) = 0xdead000000000100;
    *(undefined8 *)(param_1 + 0x10) = 0xdead000000000122;
    if (*(long *)(param_1 + 0x2c0) != 0) {
      kfree();
      *(undefined8 *)(param_1 + 0x2c0) = 0;
    }
    g_fsm_config = g_fsm_config + -1;
    mutex_unlock(&g_fsm_mutex);
  }
  return;
}

