// store_CHG_CAPACITY_TEST  entry=001031b0

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined8
store_CHG_CAPACITY_TEST(undefined8 param_1,undefined8 param_2,undefined8 param_3,undefined8 param_4)

{
  int iVar1;
  undefined8 *in_x18;
  undefined8 unaff_x30;
  undefined4 local_2c;
  long local_28;
  
  *in_x18 = unaff_x30;
  local_28 = ___stack_chk_guard;
  local_2c = 0;
  iVar1 = kstrtouint(param_3,10,&local_2c);
  if (iVar1 == 0) {
    monkey_flag = local_2c;
    if (0 < TRAN_THERMAL_LOG) {
      printk(&DAT_00104a0f,"store_CHG_CAPACITY_TEST");
    }
  }
  if (___stack_chk_guard != local_28) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return param_4;
}

