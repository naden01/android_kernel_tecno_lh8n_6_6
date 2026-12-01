// fpsensor_dev_cleanup  entry=0010bda8

void fpsensor_dev_cleanup(long param_1)

{
  undefined8 *in_x18;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  printk(&DAT_001185ee,"fpsensor_dev_cleanup",0xca,"fpsensor_dev_cleanup",0xca);
  misc_deregister(param_1 + 0x270);
  printk(&DAT_00111ec9,"fpsensor_dev_cleanup",0xce,"fpsensor_dev_cleanup",0xce);
  return;
}

