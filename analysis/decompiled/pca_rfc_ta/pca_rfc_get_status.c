// pca_rfc_get_status  entry=00100788

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int pca_rfc_get_status(long param_1,undefined4 *param_2)

{
  int iVar1;
  undefined *puVar2;
  undefined8 *in_x18;
  undefined8 unaff_x30;
  uint local_3c;
  long local_38;
  
  *in_x18 = unaff_x30;
  local_38 = ___stack_chk_guard;
  local_3c = 0;
  iVar1 = prop_ta_device_get_status(*(undefined8 *)(*(long *)(param_1 + 0x6b0) + 0x18),&local_3c);
  if (iVar1 < 0) {
    puVar2 = &DAT_001014d8;
  }
  else {
    iVar1 = prop_ta_device_get_temp1(*(undefined8 *)(*(long *)(param_1 + 0x6b0) + 0x18),param_2);
    if (-1 < iVar1) {
      printk(&DAT_0010153b,"pca_rfc_get_temperature",*param_2);
      *(byte *)(param_2 + 1) = (byte)(local_3c >> 0x14) & 1;
      *(byte *)((long)param_2 + 6) = (byte)(local_3c >> 0x10) & 1;
      *(byte *)((long)param_2 + 7) = (byte)local_3c & 1;
      *(bool *)((long)param_2 + 5) = (local_3c & 0x60000) != 0;
      *(byte *)((long)param_2 + 9) = (byte)(local_3c >> 8) & 3;
      printk(&DAT_00101333,"pca_rfc_get_status");
      iVar1 = 0;
      goto LAB_0010087c;
    }
    printk(&DAT_00101718,iVar1);
    puVar2 = &DAT_0010141f;
  }
  printk(puVar2,iVar1);
LAB_0010087c:
  if (___stack_chk_guard != local_38) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return iVar1;
}

