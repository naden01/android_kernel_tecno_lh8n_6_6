// hvdcp20_hal_is_chip_enable  entry=00103b40

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void hvdcp20_hal_is_chip_enable(long param_1,int param_2)

{
  bool bVar1;
  undefined8 *puVar2;
  undefined8 *in_x18;
  undefined8 unaff_x30;
  char local_1c [4];
  long local_18;
  
  *in_x18 = unaff_x30;
  local_18 = ___stack_chk_guard;
  local_1c[0] = '\0';
  if (param_1 == 0) {
    bVar1 = true;
  }
  else {
    puVar2 = *(undefined8 **)(param_1 + 0x6c0);
    if (param_2 != 0) {
      if (param_2 != 1) {
        bVar1 = false;
        goto LAB_00103ba4;
      }
      puVar2 = puVar2 + 1;
    }
    charger_dev_is_chip_enabled(*puVar2,local_1c);
    bVar1 = local_1c[0] != '\0';
  }
LAB_00103ba4:
  if (___stack_chk_guard != local_18) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail(bVar1);
  }
  return;
}

