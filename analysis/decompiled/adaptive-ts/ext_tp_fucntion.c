// ext_tp_fucntion  entry=001050c0

void ext_tp_fucntion(void)

{
  undefined8 *in_x18;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  tran_register_tp_func(tran_call_tp_cmd_handle_cfi_jt,0);
  return;
}

