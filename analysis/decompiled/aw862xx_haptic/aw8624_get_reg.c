// aw8624_get_reg  entry=001045c0

void aw8624_get_reg(undefined8 param_1,undefined8 param_2,undefined8 param_3)

{
  long lVar1;
  undefined8 *in_x18;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  lVar1 = haptic_nv_read_reg_array(param_1,param_3,param_2,0,5);
  if ((lVar1 != 0) && (lVar1 = haptic_nv_read_reg_array(param_1,param_3,lVar1,7,0x41), lVar1 != 0))
  {
    haptic_nv_read_reg_array(param_1,param_3,lVar1,0x43,0x7f);
  }
  return;
}

