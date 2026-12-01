// rfc_prop_ta_get_output_voltage_current  entry=00101a60

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int rfc_prop_ta_get_output_voltage_current(long param_1,uint *param_2,uint *param_3)

{
  long lVar1;
  uint uVar2;
  int iVar3;
  undefined8 *in_x18;
  undefined8 unaff_x30;
  uint local_4c;
  long local_48;
  
  *in_x18 = unaff_x30;
  lVar1 = param_1 + 0x20;
  local_48 = ___stack_chk_guard;
  local_4c = 0;
  mutex_lock(lVar1);
  iVar3 = rfc_ta_read_device(*(undefined8 *)(param_1 + -8),0xa7,4,&local_4c);
  uVar2 = local_4c;
  if (iVar3 < 0) {
    mutex_unlock(lVar1);
  }
  else {
    mutex_unlock(lVar1);
    *param_2 = uVar2 & 0xffff;
    *param_3 = uVar2 >> 0x10;
    _dev_info(*(undefined8 *)(param_1 + -0x10),"%s %d %d\n","rfc_prop_ta_get_output_voltage_current"
              ,*param_2);
    iVar3 = 0;
  }
  if (___stack_chk_guard != local_48) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return iVar3;
}

