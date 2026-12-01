// fsm_work_interrupt  entry=0010794c

void fsm_work_interrupt(long param_1)

{
  undefined8 *in_x18;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  if ((param_1 != 0x130) && ((DAT_00108be0 >> 0xd & 1) == 0)) {
    mutex_lock(&g_fsm_mutex);
    mutex_unlock(&g_fsm_mutex);
  }
  return;
}

