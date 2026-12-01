// rfc_prop_ta_set_output_control  entry=0010111c

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int rfc_prop_ta_set_output_control(long param_1,byte param_2)

{
  int iVar1;
  undefined8 *in_x18;
  undefined8 unaff_x30;
  byte local_3c [4];
  long local_38;
  
  *in_x18 = unaff_x30;
  local_38 = ___stack_chk_guard;
  _dev_info(*(undefined8 *)(param_1 + -0x10),"%s 0x%02X\n","rfc_prop_ta_set_output_control",
            param_2 & 1);
  local_3c[0] = param_2 & 1;
  mutex_lock(param_1 + 0x20);
  iVar1 = rfc_ta_write_device(*(undefined8 *)(param_1 + -8),0xb0,1,local_3c);
  if (iVar1 < 0) {
    __const_udelay(0x14f8c);
    iVar1 = rfc_ta_write_device(*(undefined8 *)(param_1 + -8),0xb0,1,local_3c);
    if (iVar1 < 0) {
      __const_udelay(0x14f8c);
      iVar1 = rfc_ta_write_device(*(undefined8 *)(param_1 + -8),0xb0,1,local_3c);
      if (iVar1 < 0) {
        __const_udelay(0x14f8c);
        iVar1 = rfc_ta_write_device(*(undefined8 *)(param_1 + -8),0xb0,1,local_3c);
        if (iVar1 < 0) {
          __const_udelay(0x14f8c);
          iVar1 = rfc_ta_write_device(*(undefined8 *)(param_1 + -8),0xb0,1,local_3c);
          if (iVar1 < 0) {
            __const_udelay(0x14f8c);
          }
        }
      }
    }
  }
  mutex_unlock(param_1 + 0x20);
  if (___stack_chk_guard != local_38) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return iVar1;
}

