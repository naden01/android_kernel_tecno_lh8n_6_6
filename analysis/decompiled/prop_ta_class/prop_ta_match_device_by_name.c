// prop_ta_match_device_by_name  entry=00101058

bool prop_ta_match_device_by_name(long param_1,char *param_2)

{
  int iVar1;
  undefined8 *in_x18;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  iVar1 = strcmp((char *)**(undefined8 **)(param_1 + 0x98),param_2);
  return iVar1 == 0;
}

