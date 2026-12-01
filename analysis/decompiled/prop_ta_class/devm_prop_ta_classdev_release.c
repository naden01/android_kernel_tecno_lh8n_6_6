// devm_prop_ta_classdev_release  entry=001012e0

void devm_prop_ta_classdev_release(undefined8 param_1,long *param_2)

{
  undefined8 *in_x18;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  device_unregister(*(undefined8 *)(*param_2 + 8));
  return;
}

