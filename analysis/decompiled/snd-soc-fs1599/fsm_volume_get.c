// fsm_volume_get  entry=00106020

undefined8 fsm_volume_get(undefined8 param_1,long param_2)

{
  undefined8 *in_x18;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  *(ulong *)(param_2 + 0x48) = (ulong)DAT_00108bcc;
  printk(&DAT_0010973e,"fsm_volume_get");
  return 0;
}

