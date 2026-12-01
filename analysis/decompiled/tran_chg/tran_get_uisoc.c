// tran_get_uisoc  entry=00101854

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void tran_get_uisoc(long param_1)

{
  ulong uVar1;
  undefined8 *in_x18;
  undefined8 unaff_x30;
  ulong local_30;
  long local_28;
  
  *in_x18 = unaff_x30;
  local_28 = ___stack_chk_guard;
  local_30 = 0;
  uVar1 = *(ulong *)(param_1 + 0x410);
  if ((uVar1 == 0) || (0xfffffffffffff000 < uVar1)) {
    printk(&DAT_0010534d,"tran_get_uisoc");
    uVar1 = devm_power_supply_get_by_phandle(*(long *)(param_1 + 0x18) + 0x10,"gauge");
    *(ulong *)(param_1 + 0x410) = uVar1;
    if (uVar1 != 0) goto LAB_00101890;
  }
  else {
LAB_00101890:
    if (uVar1 < 0xfffffffffffff001) {
      power_supply_get_property(uVar1,0x2e,&local_30);
      uVar1 = local_30 & 0xffffffff;
      goto LAB_001018a8;
    }
  }
  printk(&DAT_00104818,"tran_get_uisoc");
  uVar1 = 0x32;
LAB_001018a8:
  if (___stack_chk_guard != local_28) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail(uVar1);
  }
  return;
}

