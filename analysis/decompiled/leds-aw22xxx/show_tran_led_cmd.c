// show_tran_led_cmd  entry=00102f94

long show_tran_led_cmd(long param_1,undefined8 param_2,char *param_3)

{
  int iVar1;
  undefined8 *in_x18;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  iVar1 = sprintf(param_3,"%d\n",(ulong)*(byte *)(*(long *)(param_1 + 0x98) + 0x2f9));
  return (long)iVar1;
}

