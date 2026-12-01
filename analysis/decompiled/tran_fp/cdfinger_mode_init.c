// cdfinger_mode_init  entry=0010c274

undefined8 cdfinger_mode_init(long param_1,undefined8 param_2,undefined4 param_3)

{
  undefined8 *in_x18;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  printk(&DAT_00114922,"cdfinger_mode_init",0x5b,param_3);
  *(undefined8 *)(param_1 + 0x46c) = 1;
  *(undefined4 *)(param_1 + 0x474) = param_3;
  return 0;
}

