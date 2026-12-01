// rfc_prop_ta_set_voltage_current  entry=0010175c

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int rfc_prop_ta_set_voltage_current(long param_1,uint param_2,int param_3)

{
  long lVar1;
  uint uVar2;
  int iVar3;
  undefined8 *in_x18;
  undefined8 *puVar4;
  undefined8 unaff_x30;
  undefined1 local_44 [4];
  uint local_40;
  uint local_3c;
  long local_38;
  
  *in_x18 = unaff_x30;
  local_38 = ___stack_chk_guard;
  local_44[0] = 0;
  puVar4 = (undefined8 *)(param_1 + -0x10);
  uVar2 = param_2 & 0xffff | param_3 << 0x10;
  _dev_info(*puVar4,"%s %d %d\n","rfc_prop_ta_set_voltage_current",param_2,param_3);
  lVar1 = param_1 + 0x20;
  local_40 = 0;
  mutex_lock(lVar1);
  local_3c = uVar2;
  iVar3 = rfc_ta_write_device(*(undefined8 *)(param_1 + -8),0xb2,4,&local_3c);
  if ((-1 < iVar3) &&
     (iVar3 = rfc_ta_read_device(*(undefined8 *)(param_1 + -8),0xb2,4,&local_40), -1 < iVar3)) {
    if (local_40 == uVar2) goto LAB_001019e8;
    _dev_err(*puVar4,"%s check fail(0x%08X,0x%08X)\n","rfc_ta_i2c_write32",uVar2);
  }
  __const_udelay(0x14f8c);
  local_3c = uVar2;
  iVar3 = rfc_ta_write_device(*(undefined8 *)(param_1 + -8),0xb2,4,&local_3c);
  if ((-1 < iVar3) &&
     (iVar3 = rfc_ta_read_device(*(undefined8 *)(param_1 + -8),0xb2,4,&local_40), -1 < iVar3)) {
    if (local_40 == uVar2) goto LAB_001019e8;
    _dev_err(*puVar4,"%s check fail(0x%08X,0x%08X)\n","rfc_ta_i2c_write32",uVar2);
  }
  __const_udelay(0x14f8c);
  local_3c = uVar2;
  iVar3 = rfc_ta_write_device(*(undefined8 *)(param_1 + -8),0xb2,4,&local_3c);
  if ((-1 < iVar3) &&
     (iVar3 = rfc_ta_read_device(*(undefined8 *)(param_1 + -8),0xb2,4,&local_40), -1 < iVar3)) {
    if (local_40 == uVar2) goto LAB_001019e8;
    _dev_err(*puVar4,"%s check fail(0x%08X,0x%08X)\n","rfc_ta_i2c_write32",uVar2);
  }
  __const_udelay(0x14f8c);
  local_3c = uVar2;
  iVar3 = rfc_ta_write_device(*(undefined8 *)(param_1 + -8),0xb2,4,&local_3c);
  if ((-1 < iVar3) &&
     (iVar3 = rfc_ta_read_device(*(undefined8 *)(param_1 + -8),0xb2,4,&local_40), -1 < iVar3)) {
    if (local_40 == uVar2) goto LAB_001019e8;
    _dev_err(*puVar4,"%s check fail(0x%08X,0x%08X)\n","rfc_ta_i2c_write32",uVar2);
  }
  __const_udelay(0x14f8c);
  local_3c = uVar2;
  iVar3 = rfc_ta_write_device(*(undefined8 *)(param_1 + -8),0xb2,4,&local_3c);
  if (-1 < iVar3) {
    iVar3 = rfc_ta_read_device(*(undefined8 *)(param_1 + -8),0xb2,4,&local_40);
    if (-1 < iVar3) {
      if (local_40 == uVar2) goto LAB_001019e8;
      _dev_err(*puVar4,"%s check fail(0x%08X,0x%08X)\n","rfc_ta_i2c_write32",uVar2);
      iVar3 = -0x16;
    }
  }
  __const_udelay(0x14f8c);
LAB_001019e8:
  mutex_unlock(lVar1);
  mutex_lock(lVar1);
  rfc_ta_read_device(*(undefined8 *)(param_1 + -8),0xb1,1,local_44);
  mutex_unlock(lVar1);
  _dev_info(*puVar4,"mode = 0x%02X\n",local_44[0]);
  if (___stack_chk_guard != local_38) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return iVar3;
}

