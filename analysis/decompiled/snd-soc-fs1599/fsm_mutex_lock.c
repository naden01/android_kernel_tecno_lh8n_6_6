// fsm_mutex_lock  entry=00107e3c

void fsm_mutex_lock(void)

{
  undefined8 *in_x18;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  mutex_lock(&g_fsm_mutex);
  return;
}

