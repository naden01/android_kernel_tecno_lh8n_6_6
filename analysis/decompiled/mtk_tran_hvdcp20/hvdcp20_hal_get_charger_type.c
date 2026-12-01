// hvdcp20_hal_get_charger_type  entry=001038e8

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void hvdcp20_hal_get_charger_type(long param_1)

{
  ulong uVar1;
  ulong uVar2;
  undefined8 *in_x18;
  undefined8 unaff_x30;
  undefined8 local_40;
  ulong local_38;
  ulong local_30;
  long local_28;
  
  *in_x18 = unaff_x30;
  local_28 = ___stack_chk_guard;
  local_38 = 0;
  local_30 = 0;
  local_40 = 0;
  if (param_1 == 0) {
    uVar1 = 0xffffffea;
    goto LAB_0010391c;
  }
  uVar1 = power_supply_get_by_name("charger");
  if ((uVar1 == 0) || (0xfffffffffffff000 < uVar1)) {
    printk(&DAT_00105c1a,"hvdcp20_hal_get_charger_type");
    uVar1 = local_30 & 0xffffffff;
    uVar2 = local_38 & 0xffffffff;
  }
  else {
    power_supply_get_property(uVar1,4,&local_30);
    power_supply_get_property(uVar1,0x3f,&local_38);
    power_supply_get_property(uVar1,0x40,&local_40);
    uVar1 = local_30 & 0xffffffff;
    if ((int)local_30 == 0) {
LAB_0010399c:
      uVar2 = 0;
      local_38 = local_38 & 0xffffffff00000000;
    }
    else {
      uVar2 = local_38 & 0xffffffff;
      if ((int)local_38 == 4) {
        if ((int)local_40 == 0) goto LAB_0010399c;
        uVar2 = 4;
      }
    }
  }
  printk(&DAT_001062a3,"hvdcp20_hal_get_charger_type",uVar1,uVar2);
  uVar1 = local_38 & 0xffffffff;
LAB_0010391c:
  if (___stack_chk_guard != local_28) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail(uVar1);
  }
  return;
}

