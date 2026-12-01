// rfc_ta_can_communicate  entry=001022a0

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void rfc_ta_can_communicate(undefined8 *param_1)

{
  int iVar1;
  undefined8 uVar2;
  long lVar3;
  undefined *puVar4;
  undefined8 *in_x18;
  undefined8 unaff_x30;
  undefined8 local_38;
  undefined8 local_30;
  long local_28;
  
  *in_x18 = unaff_x30;
  local_28 = ___stack_chk_guard;
  local_38 = 0;
  local_30 = 0;
  if (param_1[0x38] == 0) {
    uVar2 = tran_get_by_name("adapter_control");
    param_1[0x38] = uVar2;
  }
  lVar3 = power_supply_get_by_name("charger");
  param_1[0x36] = lVar3;
  if (lVar3 == 0) {
    _dev_err(*param_1,"%s get power supply fail\n","rfc_ta_can_communicate");
  }
  else {
    iVar1 = power_supply_get_property(lVar3,4,&local_30);
    if (iVar1 < 0) {
      _dev_err(*param_1,"%s get psy online fail(%d)\n","rfc_ta_can_communicate",iVar1);
    }
    else {
      if ((int)local_30 == 0) {
        puVar4 = &DAT_00102f69;
      }
      else {
        tran_dev_get_prop(param_1[0x38],0xe,&local_38);
        if ((int)local_38 == 0) {
          uVar2 = 1;
          goto LAB_00102388;
        }
        puVar4 = &DAT_00103211;
      }
      printk(puVar4);
    }
  }
  uVar2 = 0;
LAB_00102388:
  if (___stack_chk_guard != local_28) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail(uVar2);
  }
  return;
}

