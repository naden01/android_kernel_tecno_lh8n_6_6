// aw36515_set_driver  entry=00101a2c

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 aw36515_set_driver(int param_1)

{
  undefined4 uVar1;
  undefined8 *in_x18;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  mutex_lock(&aw36515_mutex);
  if (param_1 == 0) {
    use_count = use_count + -1;
    if (use_count == 0) {
      aw36515_uninit();
    }
    if (use_count < 0) {
      use_count = 0;
    }
    if (_debug_mask != 0) {
      printk(&DAT_001028b5,"aw36515_set_driver",use_count);
    }
    uVar1 = 0;
  }
  else {
    if (use_count == 0) {
      uVar1 = aw36515_init();
    }
    else {
      uVar1 = 0;
    }
    use_count = use_count + 1;
    if (_debug_mask != 0) {
      printk(&DAT_00102cd7,"aw36515_set_driver");
    }
  }
  mutex_unlock(&aw36515_mutex);
  return uVar1;
}

