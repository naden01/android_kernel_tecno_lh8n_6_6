// hvdcp20_hal_get_ibat  entry=00103f40

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void hvdcp20_hal_get_ibat(long param_1)

{
  ulong uVar1;
  undefined8 *in_x18;
  long *plVar2;
  undefined8 unaff_x30;
  ulong local_30;
  long local_28;
  
  *in_x18 = unaff_x30;
  local_28 = ___stack_chk_guard;
  local_30 = 0;
  if (param_1 == 0) {
    uVar1 = 0xffffffea;
    goto LAB_00103fac;
  }
  plVar2 = *(long **)(param_1 + 0xe0);
  if (plVar2 == (long *)0x0) {
    uVar1 = 0xffffffed;
    goto LAB_00103fac;
  }
  uVar1 = plVar2[0x16];
  if ((uVar1 == 0) || (0xfffffffffffff000 < uVar1)) {
    printk(&DAT_001053a4,"hvdcp20_hal_get_ibat");
    uVar1 = devm_power_supply_get_by_phandle(*plVar2 + 0x10,"gauge");
    plVar2[0x16] = uVar1;
    if (uVar1 != 0) goto LAB_00103f84;
  }
  else {
LAB_00103f84:
    if (uVar1 < 0xfffffffffffff001) {
      power_supply_get_property(uVar1,0x11,&local_30);
      uVar1 = local_30 & 0xffffffff;
      goto LAB_00103fac;
    }
  }
  printk(&DAT_001054c4,"hvdcp20_hal_get_ibat");
  uVar1 = 0;
LAB_00103fac:
  if (___stack_chk_guard != local_28) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail(uVar1);
  }
  return;
}

