// hvdcp20_hal_set_mivr  entry=00103a00

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int hvdcp20_hal_set_mivr(long param_1,undefined8 param_2,int param_3)

{
  int iVar1;
  long lVar2;
  undefined8 *in_x18;
  long lVar3;
  undefined8 *puVar4;
  undefined8 unaff_x30;
  char local_3c [4];
  long local_38;
  
  *in_x18 = unaff_x30;
  local_38 = ___stack_chk_guard;
  local_3c[0] = '\0';
  if (param_1 == 0) {
    iVar1 = -0x16;
  }
  else {
    lVar3 = *(long *)(param_1 + 0xe0);
    puVar4 = *(undefined8 **)(param_1 + 0x6c0);
    iVar1 = *(int *)(lVar3 + 0xe4);
    if (param_3 <= iVar1) {
      param_3 = iVar1;
    }
    iVar1 = charger_dev_set_mivr(*puVar4,param_3);
    if (iVar1 < 0) {
      printk(&DAT_0010554f,"hvdcp20_hal_set_mivr",iVar1);
      lVar2 = puVar4[1];
    }
    else {
      lVar2 = puVar4[1];
    }
    if (((lVar2 != 0) && (charger_dev_is_chip_enabled(lVar2,local_3c), local_3c[0] != '\0')) &&
       (iVar1 = charger_dev_set_mivr(puVar4[1],*(int *)(lVar3 + 0x104) + param_3), iVar1 < 0)) {
      printk(&DAT_001062bb,"hvdcp20_hal_set_mivr",iVar1);
    }
  }
  if (___stack_chk_guard != local_38) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return iVar1;
}

