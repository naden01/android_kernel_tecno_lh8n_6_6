// do_wakeup_set  entry=0010cf80

long do_wakeup_set(void)

{
  long lVar1;
  long in_x3;
  undefined8 *in_x18;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  lVar1 = g_tran_fp_datap;
  if (in_x3 == 0) {
    in_x3 = -0x16;
  }
  else {
    input_event(*(undefined8 *)(g_tran_fp_datap + 0x138),1,0x74,1);
    input_event(*(undefined8 *)(lVar1 + 0x138),1,0x74,0);
    input_event(*(undefined8 *)(lVar1 + 0x138),0,0,0);
  }
  return in_x3;
}

