// fsm_mutex_unlock  entry=00107e68

void fsm_mutex_unlock(void)

{
  undefined8 *in_x18;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  mutex_unlock(&g_fsm_mutex);
  return;
}

