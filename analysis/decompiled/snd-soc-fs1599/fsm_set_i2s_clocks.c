// fsm_set_i2s_clocks  entry=0010468c

void fsm_set_i2s_clocks(int param_1,int param_2)

{
  undefined8 *in_x18;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  mutex_lock(&g_fsm_mutex);
  DAT_00108bd8 = param_2;
  if (param_1 == 32000) {
    DAT_00108bd8 = param_2 + 0x20;
  }
  DAT_00108bdc = param_1;
  mutex_unlock(&g_fsm_mutex);
  return;
}

