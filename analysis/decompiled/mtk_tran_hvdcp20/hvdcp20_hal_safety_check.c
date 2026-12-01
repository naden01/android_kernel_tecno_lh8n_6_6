// hvdcp20_hal_safety_check  entry=00104890

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void hvdcp20_hal_safety_check(long param_1,int param_2)

{
  int iVar1;
  int iVar2;
  ulong uVar3;
  undefined8 uVar4;
  undefined8 *in_x18;
  long *plVar5;
  undefined8 *puVar6;
  undefined8 unaff_x30;
  undefined8 local_40;
  long local_38;
  
  *in_x18 = unaff_x30;
  local_38 = ___stack_chk_guard;
  if (param_1 == 0) {
    uVar4 = 0xffffffea;
    goto LAB_00104944;
  }
  puVar6 = *(undefined8 **)(param_1 + 0x6c0);
  iVar2 = charger_dev_safety_check(*puVar6);
  if (iVar2 != -0x5f) {
    uVar4 = 0;
    goto LAB_00104944;
  }
  local_40 = 0;
  plVar5 = *(long **)(param_1 + 0xe0);
  if (plVar5 == (long *)0x0) {
    iVar2 = -0x13;
  }
  else {
    uVar3 = plVar5[0x16];
    if ((uVar3 == 0) || (0xfffffffffffff000 < uVar3)) {
      printk(&DAT_001053a4,"hvdcp20_hal_get_ibat");
      uVar3 = devm_power_supply_get_by_phandle(*plVar5 + 0x10,"gauge");
      plVar5[0x16] = uVar3;
      if (uVar3 != 0) goto LAB_001048f4;
    }
    else {
LAB_001048f4:
      if (uVar3 < 0xfffffffffffff001) {
        power_supply_get_property(uVar3,0x11,&local_40);
        iVar2 = (int)local_40;
        goto LAB_00104924;
      }
    }
    printk(&DAT_001054c4,"hvdcp20_hal_get_ibat");
    iVar2 = 0;
  }
LAB_00104924:
  uVar4 = 0;
  iVar1 = 0;
  if (iVar2 <= param_2) {
    iVar1 = hvdcp20_hal_safety_check_eoc_cnt + 1;
  }
  hvdcp20_hal_safety_check_eoc_cnt = iVar1;
  if (iVar1 == 3) {
    printk(&DAT_00105932,"hvdcp20_hal_safety_check",param_2);
    charger_dev_notify(*puVar6,2);
    uVar4 = 0;
    hvdcp20_hal_safety_check_eoc_cnt = 0;
  }
LAB_00104944:
  if (___stack_chk_guard != local_38) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail(uVar4);
  }
  return;
}

