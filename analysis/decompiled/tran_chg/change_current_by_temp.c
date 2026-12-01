// change_current_by_temp  entry=001010c0

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void change_current_by_temp(long param_1,uint *param_2)

{
  uint uVar1;
  ulong uVar2;
  uint uVar3;
  undefined8 *in_x18;
  undefined8 unaff_x30;
  undefined8 local_50;
  long local_48;
  
  *in_x18 = unaff_x30;
  local_48 = ___stack_chk_guard;
  local_50 = 0;
  if (((param_1 == 0) || (param_1 == -0x90)) || (chg == '\0')) goto LAB_001012ac;
  change_current_by_pcb_temp(param_1);
  if (1 < TRAN_THERMAL_LOG) {
    printk(&DAT_00104852,0x18c,"change_current_by_temp",g_ibat_temp_cur,g_max_temp_delta);
  }
  if (g_max_temp_delta < g_ibat_temp_cur) {
    if (g_max_temp_delta < 1) {
      g_max_temp_delta = 0;
    }
  }
  else {
    if (Tpcb_store_ok == 0) {
      uVar3 = DAT_00103694;
    }
    else {
      uVar3 = Tmin_curr;
    }
    g_max_temp_delta = g_ibat_temp_cur - uVar3;
  }
  uVar3 = g_ibat_temp_cur - g_max_temp_delta;
  if (TRAN_THERMAL_LOG < 2) {
    if (Tpcb_store_ok == 0) goto LAB_001011ec;
LAB_00101190:
    uVar1 = Tmin_curr;
    if (Tmin_curr <= uVar3) {
      uVar1 = uVar3;
    }
    uVar3 = uVar1;
  }
  else {
    printk(&DAT_0010493c,0x19d,"change_current_by_temp",uVar3);
    if (Tpcb_store_ok != 0) goto LAB_00101190;
LAB_001011ec:
    if (((int)uVar3 < (int)DAT_00103694) &&
       (uVar3 = DAT_001036c8, (*(uint *)(param_1 + 0xb5c) & 0xfffffffe) != 2)) {
      uVar3 = DAT_00103694;
    }
  }
  if (0 < TRAN_THERMAL_LOG) {
    printk(&DAT_00104db1,0x1ad,"change_current_by_temp",uVar3,g_max_temp_delta);
  }
  uVar2 = tran_get_by_name("smart_charging");
  if ((uVar2 == 0) || (0xfffffffffffff000 < uVar2)) {
    if (1 < TRAN_THERMAL_LOG) {
      printk(&DAT_0010496a,"change_current_by_temp");
    }
  }
  else {
    tran_dev_get_prop(uVar2,8,&local_50);
    if ((int)(uint)local_50 <= (int)uVar3) {
      uVar3 = (uint)local_50;
    }
    if (uVar3 != 0) {
      *(uint *)(param_1 + 0x94) = uVar3;
    }
    if (0 < TRAN_THERMAL_LOG) {
      printk(&DAT_00104ba0,"change_current_by_temp",uVar3);
    }
  }
  set_charger_current(param_1,uVar3);
  if (*(int *)(param_1 + 0x47c) == 0xc) {
    *(uint *)(param_1 + 0x94) = uVar3;
  }
  *param_2 = uVar3;
LAB_001012ac:
  if (___stack_chk_guard != local_48) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}

