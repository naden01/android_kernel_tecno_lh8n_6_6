// exfsm_i2c_remove  entry=0010628c

void exfsm_i2c_remove(void)

{
  undefined8 *in_x18;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  fsm_i2c_remove();
  return;
}

