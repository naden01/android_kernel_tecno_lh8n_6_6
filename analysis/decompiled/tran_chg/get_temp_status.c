// get_temp_status  entry=001019ec

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

ulong get_temp_status(long param_1)

{
  ulong uVar1;
  undefined8 *in_x18;
  int iVar2;
  undefined8 unaff_x30;
  undefined8 local_30;
  long local_28;
  
  *in_x18 = unaff_x30;
  local_28 = ___stack_chk_guard;
  local_30 = 0;
  uVar1 = *(ulong *)(param_1 + 0x410);
  if ((uVar1 == 0) || (0xfffffffffffff000 < uVar1)) {
    printk(&DAT_00104818,"tran_get_battery_temperature");
    iVar2 = 0x1b;
  }
  else {
    power_supply_get_property(uVar1,0x33,&local_30);
    iVar2 = (int)local_30 / 10;
  }
  uVar1 = printk(&DAT_00104a90,"tran_get_battery_temperature",iVar2);
  if (iVar2 == -0x7f) {
    if (___stack_chk_guard != local_28) {
LAB_00101ad8:
                    /* WARNING: Subroutine does not return */
      __stack_chk_fail(uVar1);
    }
    uVar1 = 0;
  }
  else {
    uVar1 = (ulong)(iVar2 < 1);
    if (___stack_chk_guard != local_28) goto LAB_00101ad8;
  }
  return uVar1;
}

