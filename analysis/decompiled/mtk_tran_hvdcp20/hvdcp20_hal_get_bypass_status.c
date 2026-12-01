// hvdcp20_hal_get_bypass_status  entry=00104b18

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void hvdcp20_hal_get_bypass_status(void)

{
  undefined4 uVar1;
  ulong uVar2;
  undefined8 *in_x18;
  undefined8 unaff_x30;
  undefined8 local_20;
  long local_18;
  
  *in_x18 = unaff_x30;
  local_18 = ___stack_chk_guard;
  local_20 = 0;
  uVar2 = tran_get_by_name("smart_charging");
  if ((uVar2 == 0) || (0xfffffffffffff000 < uVar2)) {
    printk(&DAT_00106524,"hvdcp20_hal_get_bypass_status");
    uVar1 = 0;
  }
  else {
    tran_dev_get_prop(uVar2,7,&local_20);
    uVar1 = (undefined4)local_20;
  }
  if (___stack_chk_guard != local_18) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail(uVar1);
  }
  return;
}

