// rfc_prop_ta_set_mode  entry=0010136c

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int rfc_prop_ta_set_mode(long param_1,char param_2)

{
  int iVar1;
  undefined8 *in_x18;
  undefined8 *puVar2;
  undefined8 unaff_x30;
  char local_50 [4];
  char local_4c [4];
  long local_48;
  
  *in_x18 = unaff_x30;
  local_48 = ___stack_chk_guard;
  puVar2 = (undefined8 *)(param_1 + -0x10);
  _dev_info(*puVar2,"%s 0x%02X\n","rfc_prop_ta_set_mode",param_2);
  local_50[0] = '\0';
  local_4c[0] = param_2;
  mutex_lock(param_1 + 0x20);
  iVar1 = rfc_ta_write_device(*(undefined8 *)(param_1 + -8),0xb1,1,local_4c);
  if ((-1 < iVar1) &&
     (iVar1 = rfc_ta_read_device(*(undefined8 *)(param_1 + -8),0xb1,1,local_50), -1 < iVar1)) {
    if (local_50[0] == param_2) goto LAB_001015e8;
    _dev_err(*puVar2,"%s check fail(0x%02X,0x%02X)\n","rfc_ta_i2c_write8",param_2);
  }
  __const_udelay(0x14f8c);
  iVar1 = rfc_ta_write_device(*(undefined8 *)(param_1 + -8),0xb1,1,local_4c);
  if ((-1 < iVar1) &&
     (iVar1 = rfc_ta_read_device(*(undefined8 *)(param_1 + -8),0xb1,1,local_50), -1 < iVar1)) {
    if (local_50[0] == param_2) goto LAB_001015e8;
    _dev_err(*puVar2,"%s check fail(0x%02X,0x%02X)\n","rfc_ta_i2c_write8",param_2);
  }
  __const_udelay(0x14f8c);
  iVar1 = rfc_ta_write_device(*(undefined8 *)(param_1 + -8),0xb1,1,local_4c);
  if ((-1 < iVar1) &&
     (iVar1 = rfc_ta_read_device(*(undefined8 *)(param_1 + -8),0xb1,1,local_50), -1 < iVar1)) {
    if (local_50[0] == param_2) goto LAB_001015e8;
    _dev_err(*puVar2,"%s check fail(0x%02X,0x%02X)\n","rfc_ta_i2c_write8",param_2);
  }
  __const_udelay(0x14f8c);
  iVar1 = rfc_ta_write_device(*(undefined8 *)(param_1 + -8),0xb1,1,local_4c);
  if ((-1 < iVar1) &&
     (iVar1 = rfc_ta_read_device(*(undefined8 *)(param_1 + -8),0xb1,1,local_50), -1 < iVar1)) {
    if (local_50[0] == param_2) goto LAB_001015e8;
    _dev_err(*puVar2,"%s check fail(0x%02X,0x%02X)\n","rfc_ta_i2c_write8",param_2);
  }
  __const_udelay(0x14f8c);
  iVar1 = rfc_ta_write_device(*(undefined8 *)(param_1 + -8),0xb1,1,local_4c);
  if ((-1 < iVar1) &&
     (iVar1 = rfc_ta_read_device(*(undefined8 *)(param_1 + -8),0xb1,1,local_50), -1 < iVar1)) {
    if (local_50[0] == param_2) goto LAB_001015e8;
    _dev_err(*puVar2,"%s check fail(0x%02X,0x%02X)\n","rfc_ta_i2c_write8",param_2);
    iVar1 = -0x16;
  }
  __const_udelay(0x14f8c);
LAB_001015e8:
  mutex_unlock(param_1 + 0x20);
  if (___stack_chk_guard != local_48) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return iVar1;
}

