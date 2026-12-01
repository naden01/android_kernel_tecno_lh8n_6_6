// aw36515_release  entry=00100e40

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined8 aw36515_release(void)

{
  undefined8 *in_x18;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  if (_debug_mask != 0) {
    printk(&DAT_001029e9,"aw36515_release",use_count);
  }
  return 0;
}

