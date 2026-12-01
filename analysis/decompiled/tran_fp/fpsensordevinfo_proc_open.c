// fpsensordevinfo_proc_open  entry=0010be94

undefined8 fpsensordevinfo_proc_open(undefined8 param_1,undefined8 param_2)

{
  undefined8 *in_x18;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  printk(&DAT_00111ef2,"fpsensordevinfo_proc_open",0xd4,param_1,param_2);
  return 0;
}

