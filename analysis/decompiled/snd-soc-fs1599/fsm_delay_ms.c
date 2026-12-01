// fsm_delay_ms  entry=001028d0

void fsm_delay_ms(int param_1)

{
  undefined8 *in_x18;
  undefined8 unaff_x30;
  
  if (param_1 != 0) {
    *in_x18 = unaff_x30;
    usleep_range(param_1 * 1000,param_1 * 1000 | 1);
  }
  return;
}

