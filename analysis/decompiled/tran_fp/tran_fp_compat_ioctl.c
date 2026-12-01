// tran_fp_compat_ioctl  entry=0010606c

void tran_fp_compat_ioctl(undefined8 param_1,undefined8 param_2,undefined4 param_3)

{
  undefined8 *in_x18;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  tran_fp_ioctl(param_1,param_2,param_3);
  return;
}

