// store_tran_call_state  entry=00102c3c

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined8
store_tran_call_state(undefined8 param_1,undefined8 param_2,undefined8 param_3,undefined8 param_4)

{
  int iVar1;
  ulong uVar2;
  undefined8 *in_x18;
  undefined8 unaff_x30;
  undefined4 local_3c;
  long local_38;
  
  *in_x18 = unaff_x30;
  local_38 = ___stack_chk_guard;
  local_3c = 0;
  uVar2 = power_supply_get_by_name("mtk-master-charger");
  if ((((uVar2 == 0) || (0xfffffffffffff000 < uVar2)) ||
      (uVar2 = power_supply_get_drvdata(), uVar2 == 0)) || (0xfffffffffffff000 < uVar2)) {
    if (0 < TRAN_THERMAL_LOG) {
      printk(&DAT_00105331,"store_tran_call_state");
    }
  }
  else {
    iVar1 = kstrtouint(param_3,10,&local_3c);
    if (iVar1 == 0) {
      *(undefined4 *)(uVar2 + 8) = local_3c;
      if (0 < TRAN_THERMAL_LOG) {
        printk(&DAT_0010500a,"store_tran_call_state");
      }
    }
    else if (0 < TRAN_THERMAL_LOG) {
      printk(&DAT_001049e9);
    }
  }
  if (___stack_chk_guard != local_38) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return param_4;
}

