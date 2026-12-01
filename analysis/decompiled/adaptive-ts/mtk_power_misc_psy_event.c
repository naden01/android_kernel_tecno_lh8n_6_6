// mtk_power_misc_psy_event  entry=001057f0

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined8 mtk_power_misc_psy_event(undefined8 param_1,undefined8 param_2,undefined8 *param_3)

{
  int iVar1;
  undefined8 *in_x18;
  undefined8 unaff_x30;
  undefined8 local_30;
  long local_28;
  
  *in_x18 = unaff_x30;
  local_28 = ___stack_chk_guard;
  local_30 = 0;
  iVar1 = strcmp(*(char **)*param_3,"battery");
  if (iVar1 == 0) {
    power_supply_get_property(param_3,0,&local_30);
    if (((int)local_30 == 1) && (DAT_00106744 == '\0')) {
      printk("[tran_touch-INFO]%s %d:notif charger mode in\n","mtk_power_misc_psy_event",0x33);
      DAT_00106744 = '\x01';
    }
    else {
      if (((int)local_30 != 2) || (DAT_00106744 == '\0')) goto LAB_001058d4;
      printk("[tran_touch-INFO]%s %d:notif charger mode out\n","mtk_power_misc_psy_event",0x37);
      DAT_00106744 = '\0';
    }
    queue_work_on(0x20,_system_wq,&DAT_00106900);
  }
LAB_001058d4:
  if (___stack_chk_guard != local_28) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return 0;
}

