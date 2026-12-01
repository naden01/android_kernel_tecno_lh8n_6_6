// cleanup_module  entry=00101ba4

void cleanup_module(void)

{
  undefined8 *in_x18;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  class_destroy(prop_ta_class);
  return;
}

