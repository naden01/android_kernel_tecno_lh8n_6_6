// aw8624_protect_config  entry=00102ff0

void aw8624_protect_config(undefined8 param_1,byte param_2,undefined4 param_3)

{
  undefined8 uVar1;
  undefined8 uVar2;
  undefined8 *in_x18;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  if (param_2 < 0x2d) {
    if (param_2 == 0) {
      haptic_nv_i2c_write_bits(param_1,0x5f,0xffffffdf,0x20);
      haptic_nv_i2c_write_bits(param_1,0x2d,0xffffff7f,0);
      uVar1 = 0x3e;
      uVar2 = 0xffffff7f;
      param_3 = 0;
    }
    else {
      if (param_2 != 1) {
        return;
      }
      haptic_nv_i2c_write_bits(param_1,0x5f,0xffffffdf,0);
      haptic_nv_i2c_write_bits(param_1,0x2d,0xffffff7f,0x80);
      uVar1 = 0x3e;
      uVar2 = 0xffffff7f;
      param_3 = 0x80;
    }
  }
  else {
    if (param_2 == 0x2d) {
      uVar1 = 0x2d;
    }
    else {
      if (param_2 != 0x3e) {
        if (param_2 != 0x3f) {
          return;
        }
        uVar1 = 0x3f;
        uVar2 = 0xffffff00;
        goto LAB_001030d0;
      }
      uVar1 = 0x3e;
    }
    uVar2 = 0xffffff80;
  }
LAB_001030d0:
  haptic_nv_i2c_write_bits(param_1,uVar1,uVar2,param_3);
  return;
}

