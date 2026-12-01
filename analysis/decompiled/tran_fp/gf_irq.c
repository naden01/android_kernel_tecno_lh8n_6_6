// gf_irq  entry=0010a168

undefined8 gf_irq(undefined8 param_1,long param_2)

{
  undefined8 *in_x18;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  pm_wakeup_ws_event(*(undefined8 *)(g_tran_fp_datap + 0x240),0x177,0);
  tran_netlink_send(param_2,1);
  *(char *)(param_2 + 0x1db) = *(char *)(param_2 + 0x1db) + '\x01';
  return 1;
}

