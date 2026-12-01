// pca_rfc_is_cc  entry=00100ecc

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int pca_rfc_is_cc(long param_1,byte *param_2)

{
  int iVar1;
  undefined8 *in_x18;
  undefined8 unaff_x30;
  undefined4 local_2c;
  long local_28;
  
  *in_x18 = unaff_x30;
  local_28 = ___stack_chk_guard;
  local_2c = 0;
  iVar1 = prop_ta_device_get_status(*(undefined8 *)(*(long *)(param_1 + 0x6b0) + 0x18),&local_2c);
  if (iVar1 < 0) {
    printk(&DAT_001014d8,iVar1);
  }
  else {
    iVar1 = -iVar1;
    *param_2 = (byte)local_2c & 1;
  }
  if (___stack_chk_guard != local_28) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return iVar1;
}

