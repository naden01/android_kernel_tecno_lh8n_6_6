// aw862xx_get_reg  entry=0010948c

void aw862xx_get_reg(undefined8 param_1,undefined8 param_2,undefined8 param_3)

{
  long lVar1;
  undefined8 *in_x18;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  lVar1 = haptic_nv_read_reg_array(param_1,param_3,param_2,0,0x31);
  if ((lVar1 != 0) &&
     (lVar1 = haptic_nv_read_reg_array(param_1,param_3,lVar1,0x33,0x41), lVar1 != 0)) {
    haptic_nv_read_reg_array(param_1,param_3,lVar1,0x43,0x77);
  }
  return;
}

