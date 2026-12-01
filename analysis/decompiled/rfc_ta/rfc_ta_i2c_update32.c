// rfc_ta_i2c_update32  entry=00102780

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int rfc_ta_i2c_update32(undefined8 *param_1,uint param_2,uint param_3)

{
  uint uVar1;
  int iVar2;
  undefined8 *in_x18;
  int iVar3;
  undefined8 unaff_x30;
  undefined8 local_70;
  long local_68;
  
  *in_x18 = unaff_x30;
  local_68 = ___stack_chk_guard;
  local_70 = 0;
  mutex_lock(param_1 + 6);
  iVar3 = 5;
  do {
    iVar2 = rfc_ta_read_device(param_1[1],0xb2,4,(long)&local_70 + 4);
    if (-1 < iVar2) {
      uVar1 = local_70._4_4_ & ~param_3 | param_3 & param_2;
      local_70 = CONCAT44(uVar1,(uint)local_70);
      iVar2 = rfc_ta_write_device(param_1[1],0xb2,4,(long)&local_70 + 4);
      if ((-1 < iVar2) && (iVar2 = rfc_ta_read_device(param_1[1],0xb2,4,&local_70), -1 < iVar2)) {
        if ((uint)local_70 == uVar1) break;
        _dev_err(*param_1,"%s check fail(0x%08X,0x%08X)\n","rfc_ta_i2c_update32",uVar1);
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

