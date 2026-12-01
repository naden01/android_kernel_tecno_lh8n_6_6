// hvdcp20_hal_get_uisoc  entry=001037e4

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

ulong hvdcp20_hal_get_uisoc(long param_1)

{
  undefined8 *in_x18;
  long *plVar1;
  ulong uVar2;
  undefined8 unaff_x30;
  ulong local_30;
  long local_28;
  
  *in_x18 = unaff_x30;
  local_28 = ___stack_chk_guard;
  local_30 = 0;
  if (param_1 == 0) {
    uVar2 = 0xffffffea;
    goto LAB_00103824;
  }
  plVar1 = *(long **)(param_1 + 0xe0);
  if (plVar1 == (long *)0x0) {
    uVar2 = 0xffffffed;
    goto LAB_00103824;
  }
  uVar2 = plVar1[0x16];
  if ((uVar2 == 0) || (0xfffffffffffff000 < uVar2)) {
    printk(&DAT_001053a4,"hvdcp20_hal_get_uisoc");
    uVar2 = devm_power_supply_get_by_phandle(*plVar1 + 0x10,"gauge");
    plVar1[0x16] = uVar2;
    if (uVar2 != 0) goto LAB_00103894;
LAB_0010389c:
    printk(&DAT_001054c4,"hvdcp20_hal_get_uisoc");
    uVar2 = 0x32;
  }
  else {
LAB_00103894:
    if (0xfffffffffffff000 < uVar2) goto LAB_0010389c;
    power_supply_get_property(uVar2,0x2e,&local_30);
    uVar2 = local_30 & 0xffffffff;
  }
  printk(&DAT_00105c7d,"hvdcp20_hal_get_uisoc",uVar2);
LAB_00103824:
  if (___stack_chk_guard != local_28) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return uVar2;
}

