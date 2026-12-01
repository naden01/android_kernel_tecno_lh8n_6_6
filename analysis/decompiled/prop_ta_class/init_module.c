// init_module  entry=00101b48

ulong init_module(void)

{
  ulong uVar1;
  undefined8 *in_x18;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  uVar1 = __class_create(&__this_module,"prop_ta",&prop_ta_init___key);
  prop_ta_class = uVar1;
  if (uVar1 < 0xfffffffffffff001) {
    *(undefined1 **)(uVar1 + 0x68) = &prop_ta_class_pm_ops;
    uVar1 = 0;
  }
  return uVar1;
}

