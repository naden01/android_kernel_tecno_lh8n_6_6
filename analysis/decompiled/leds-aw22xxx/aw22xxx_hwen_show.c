// aw22xxx_hwen_show  entry=001017c8

long aw22xxx_hwen_show(long param_1,undefined8 param_2,char *param_3)

{
  int iVar1;
  undefined8 *in_x18;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  gpio_to_desc(*(undefined4 *)(*(long *)(param_1 + 0x98) + 0x2e0));
  iVar1 = gpiod_get_raw_value();
  iVar1 = snprintf(param_3,0x1000,"hwen=%d\n",iVar1);
  return (long)iVar1;
}

