// tran_test_check_psy  entry=001006b8

undefined8 tran_test_check_psy(long param_1)

{
  long lVar1;
  undefined8 uVar2;
  undefined *puVar3;
  undefined8 *in_x18;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  if (*(long *)(param_1 + 0x88) == 0) {
    lVar1 = power_supply_get_by_name("battery");
    *(long *)(param_1 + 0x88) = lVar1;
    if (lVar1 != 0) goto LAB_001006ec;
    puVar3 = &DAT_00102f6c;
LAB_001007e8:
    printk(puVar3,"tran_test_check_psy");
    uVar2 = 0xffffffed;
  }
  else {
LAB_001006ec:
    if (*(long *)(param_1 + 8) == 0) {
      lVar1 = power_supply_get_by_name("charger");
      *(long *)(param_1 + 8) = lVar1;
      if (lVar1 == 0) {
        puVar3 = &DAT_001034e3;
        goto LAB_001007e8;
      }
    }
    if (*(long *)(param_1 + 0x80) == 0) {
      lVar1 = power_supply_get_by_name("mtk-master-charger");
      *(long *)(param_1 + 0x80) = lVar1;
      if (lVar1 == 0) {
        puVar3 = &DAT_001030bb;
        goto LAB_001007e8;
      }
    }
    if (*(long *)(param_1 + 0x98) == 0) {
      lVar1 = get_charger_by_name("primary_chg");
      *(long *)(param_1 + 0x98) = lVar1;
      if (lVar1 == 0) {
        puVar3 = &DAT_00103479;
        goto LAB_001007e8;
      }
    }
    if (*(long *)(param_1 + 0x90) == 0) {
      lVar1 = get_charger_by_name("primary_dvchg");
      *(long *)(param_1 + 0x90) = lVar1;
      if (lVar1 != 0) goto LAB_0010075c;
      printk(&DAT_001034fd,"tran_test_check_psy");
      lVar1 = *(long *)(param_1 + 0xd8);
    }
    else {
LAB_0010075c:
      lVar1 = *(long *)(param_1 + 0xd8);
    }
    if (lVar1 == 0) {
      lVar1 = tcpc_dev_get_by_name("type_c_port0");
      *(long *)(param_1 + 0xd8) = lVar1;
      if (lVar1 == 0) {
        puVar3 = &DAT_00103107;
        goto LAB_001007e8;
      }
    }
    uVar2 = 0;
  }
  return uVar2;
}

