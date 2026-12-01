// rfc_prop_ta_get_max_power_duration  entry=00101e64

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int rfc_prop_ta_get_max_power_duration(long param_1,uint *param_2)

{
  long lVar1;
  int iVar2;
  undefined8 uVar3;
  uint uVar4;
  undefined8 *in_x18;
  undefined8 unaff_x30;
  undefined8 local_50;
  long local_48;
  
  *in_x18 = unaff_x30;
  lVar1 = param_1 + 0x20;
  local_48 = ___stack_chk_guard;
  local_50 = 0;
  mutex_lock(lVar1);
  iVar2 = rfc_ta_read_device(*(undefined8 *)(param_1 + -8),0xa8,4,(long)&local_50 + 4);
  if (iVar2 < 0) {
    mutex_unlock(lVar1);
    goto LAB_00101ecc;
  }
  uVar4 = local_50._4_4_;
  mutex_unlock(lVar1);
  _dev_info(*(undefined8 *)(param_1 + -0x10),"%s 0x%04X\n","rfc_prop_ta_get_max_power_duration",
            uVar4);
  uVar4 = uVar4 >> 0xc & 0xf;
  *param_2 = uVar4;
  uVar3 = *(undefined8 *)(param_1 + -0x10);
  if (uVar4 == 0) {
    _dev_info(uVar3,"currently using an old unmarked TA");
    iVar2 = rfc_prop_ta_get_power_limit(param_1,&local_50);
    if (iVar2 < 0) goto LAB_00101ecc;
    if ((int)local_50 < 0x44) {
      if ((int)local_50 == 0x19) {
        uVar4 = 0x708;
      }
      else if ((int)local_50 == 0x21) {
        uVar4 = 0x4b0;
      }
      else {
        if ((int)local_50 != 0x2d) goto LAB_00101fd4;
        uVar4 = 900;
      }
    }
    else if ((int)local_50 == 0x44) {
LAB_00101fd4:
      uVar4 = 300;
    }
    else if ((int)local_50 == 0x78) {
      uVar4 = 0xb4;
    }
    else {
      if ((int)local_50 != 0xb4) goto LAB_00101fd4;
      uVar4 = 0x3c;
    }
  }
  else {
    _dev_info(uVar3,"currently using an marked TA");
    uVar4 = *param_2 * 0x3c;
  }
  iVar2 = 0;
  *param_2 = uVar4;
LAB_00101ecc:
  if (___stack_chk_guard != local_48) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return iVar2;
}

