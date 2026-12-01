// prop_ta_classdev_unregister  entry=00101190

void prop_ta_classdev_unregister(long param_1)

{
  undefined8 *in_x18;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  device_unregister(*(undefined8 *)(param_1 + 8));
  return;
}

