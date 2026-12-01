// wd_tid_state_change  entry=0010121c

undefined8 wd_tid_state_change(void)

{
  undefined8 *in_x18;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  g_tid_state = is_tid_enable(0xd1cb5c7901);
  printk(&DAT_00101cb1,"wd_tid_state_change","wd_tid_state_change",g_tid_state);
  return 0;
}

