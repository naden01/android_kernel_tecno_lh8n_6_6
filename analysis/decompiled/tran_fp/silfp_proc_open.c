// silfp_proc_open  entry=0010f1dc

void silfp_proc_open(undefined8 param_1,undefined8 param_2)

{
  undefined8 *in_x18;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  single_open(param_2,silfp_proc_show_cfi_jt,0);
  return;
}

