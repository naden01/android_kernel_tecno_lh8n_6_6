// aw_i2c_resume  entry=0010ca20

undefined8 aw_i2c_resume(void)

{
  undefined8 *in_x18;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  printk(&DAT_00117f6f,"haptic_nv",0xf3d,"aw_i2c_resume");
  return 0;
}

