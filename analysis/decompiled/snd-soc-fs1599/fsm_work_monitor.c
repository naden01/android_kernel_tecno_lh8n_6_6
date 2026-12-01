// fsm_work_monitor  entry=001078d8

void fsm_work_monitor(long param_1)

{
  undefined8 *in_x18;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  if ((param_1 != 0xa8) && ((DAT_00108be0 >> 0xd & 1) == 0)) {
    mutex_lock(&g_fsm_mutex);
    mutex_unlock(&g_fsm_mutex);
    if (*(ushort *)(param_1 + 0x23c) < 5) {
      queue_delayed_work_on(0x20,*(undefined8 *)(param_1 + -0x90),param_1,0x4e2);
    }
  }
  return;
}

