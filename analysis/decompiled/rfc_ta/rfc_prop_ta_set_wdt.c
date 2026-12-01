// rfc_prop_ta_set_wdt  entry=00101bf0

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int rfc_prop_ta_set_wdt(long param_1,uint param_2)

{
  int iVar1;
  undefined8 uVar2;
  char *pcVar3;
  undefined8 *in_x18;
  undefined8 *puVar4;
  int iVar5;
  undefined8 unaff_x30;
  ushort local_70 [2];
  undefined2 local_6c [2];
  long local_68;
  
  *in_x18 = unaff_x30;
  local_68 = ___stack_chk_guard;
  puVar4 = (undefined8 *)(param_1 + -0x10);
  _dev_info(*puVar4,"%s %d\n","rfc_prop_ta_set_wdt",param_2);
  local_70[0] = 0;
  mutex_lock(param_1 + 0x20);
  iVar5 = 5;
  do {
    local_6c[0] = (undefined2)param_2;
    iVar1 = rfc_ta_write_device(*(undefined8 *)(param_1 + -8),0xb3,2,local_6c);
    if (iVar1 < 0) {
      uVar2 = *puVar4;
      pcVar3 = "%s data=%d, ret=%d aa\n";
LAB_00101d0c:
      _dev_err(uVar2,pcVar3,"rfc_ta_i2c_write16",param_2 & 0xffff,iVar1);
    }
    else {
      iVar1 = rfc_ta_read_device(*(undefined8 *)(param_1 + -8),0xb3,2,local_70);
      if (iVar1 < 0) {
        uVar2 = *puVar4;
        pcVar3 = "%s data=%d, ret=%d BB\n";
        goto LAB_00101d0c;
      }
      if ((uint)local_70[0] == (param_2 & 0xffff)) break;
      _dev_err(*puVar4,"%s check fail(0x%04X,0x%04X)\n","rfc_ta_i2c_write16",param_2 & 0xffff);
      iVar1 = -0x16;
    }
    __const_udelay(0x14f8c);
    iVar5 = iVar5 + -1;
  } while (iVar5 != 0);
  mutex_unlock(param_1 + 0x20);
  if (___stack_chk_guard != local_68) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return iVar1;
}

