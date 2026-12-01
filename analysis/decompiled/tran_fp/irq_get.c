// irq_get  entry=0010cc00

long irq_get(undefined8 param_1,undefined8 param_2,undefined8 param_3)

{
  undefined4 uVar1;
  int iVar2;
  undefined8 *in_x18;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  gpio_to_desc(*(undefined4 *)(g_tran_fp_datap + 0x1ec));
  uVar1 = gpiod_get_raw_value();
  iVar2 = scnprintf(param_3,0x1000,&DAT_0011454b,uVar1);
  return (long)iVar2;
}

