// aw862xx_protect_config  entry=00107d9c

void aw862xx_protect_config(long param_1,byte param_2,undefined4 param_3)

{
  int iVar1;
  undefined1 *puVar2;
  undefined8 uVar3;
  undefined8 uVar4;
  undefined8 *in_x18;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  printk(&DAT_00117f6f,"haptic_nv",0x259,"aw862xx_protect_config");
  if (param_2 < 0x2d) {
    if (param_2 == 0) {
      haptic_nv_i2c_write_bits(param_1,0x51,0xfffffff7,8);
      haptic_nv_i2c_write_bits(param_1,0x4c,0xffffff7f,0);
      uVar3 = 0x4e;
      uVar4 = 0xffffff7f;
      param_3 = 0;
    }
    else {
      if (param_2 != 1) {
        return;
      }
      haptic_nv_i2c_write_bits(param_1,0x51,0xfffffff7,0);
      haptic_nv_i2c_write_bits(param_1,0x4c,0xffffff7f,0x80);
      uVar3 = 0x4e;
      uVar4 = 0xffffff7f;
      param_3 = 0x80;
    }
  }
  else {
    if (param_2 == 0x2d) {
      uVar3 = 0x4c;
    }
    else {
      if (param_2 != 0x3e) {
        if (param_2 != 0x3f) {
          return;
        }
        puVar2 = (undefined1 *)__kmalloc(2,0xcc0);
        *puVar2 = 0x4f;
        puVar2[1] = (char)param_3;
        iVar1 = i2c_transfer_buffer_flags(*(undefined8 *)(param_1 + 0x370),puVar2,2,0);
        if (iVar1 < 0) {
          printk(&DAT_00118375,"haptic_nv",0x81,"haptic_nv_i2c_writes",0x4f);
        }
        kfree(puVar2);
        return;
      }
      uVar3 = 0x4e;
    }
    uVar4 = 0xffffff80;
  }
  haptic_nv_i2c_write_bits(param_1,uVar3,uVar4,param_3);
  return;
}

