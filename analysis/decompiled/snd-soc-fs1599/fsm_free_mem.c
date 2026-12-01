// fsm_free_mem  entry=00102894

void fsm_free_mem(long *param_1)

{
  undefined8 *in_x18;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  if (*param_1 != 0) {
    kfree();
    *param_1 = 0;
  }
  return;
}

