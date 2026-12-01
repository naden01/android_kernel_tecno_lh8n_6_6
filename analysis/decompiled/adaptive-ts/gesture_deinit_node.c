// gesture_deinit_node  entry=00101968

void gesture_deinit_node(void)

{
  undefined8 *in_x18;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  remove_proc_entry("gesture_state",0);
  remove_proc_entry("gesture_function",0);
  return;
}

