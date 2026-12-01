// rfc_ta_i2c_update8  entry=00102620

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int rfc_ta_i2c_update8(undefined8 *param_1,undefined4 param_2,byte param_3,byte param_4)

{
  byte bVar1;
  int iVar2;
  undefined8 *in_x18;
  int iVar3;
  undefined8 unaff_x30;
  byte local_70 [4];
  byte local_6c [4];
  long local_68;
  
  *in_x18 = unaff_x30;
  local_68 = ___stack_chk_guard;
  local_6c[0] = 0;
  local_70[0] = 0;
  mutex_lock(param_1 + 6);
  param_3 = param_4 & param_3;
  iVar3 = 5;
  do {
    iVar2 = rfc_ta_read_device(param_1[1],param_2,1,local_6c);
    if (-1 < iVar2) {
      bVar1 = local_6c[0] & ~param_4;
      local_6c[0] = bVar1 | param_3;
      iVar2 = rfc_ta_write_device(param_1[1],param_2,1,local_6c);
      if ((-1 < iVar2) && (iVar2 = rfc_ta_read_device(param_1[1],param_2,1,local_70), -1 < iVar2)) {
        if (local_70[0] == (bVar1 | param_3)) break;
        _dev_err(*param_1,"%s check fail(0x%02X,0x%02X)\n","rfc_ta_i2c_update8",bVar1 | param_3);
        iVar2 = -0x16;
      }
    }
    __const_udelay(0x14f8c);
    iVar3 = iVar3 + -1;
  } while (iVar3 != 0);
  mutex_unlock(param_1 + 6);
  if (___stack_chk_guard != local_68) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return iVar2;
}

