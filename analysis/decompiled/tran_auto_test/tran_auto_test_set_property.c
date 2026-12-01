// tran_auto_test_set_property  entry=0010028c

undefined4 tran_auto_test_set_property(uint param_1,undefined4 param_2)

{
  undefined4 uVar1;
  long lVar2;
  undefined *puVar3;
  code *pcVar4;
  undefined8 *in_x18;
  long lVar5;
  long lVar6;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  lVar2 = power_supply_get_by_name("tran-auto-test");
  if (lVar2 == 0) {
    puVar3 = &DAT_00103550;
  }
  else {
    lVar2 = power_supply_get_drvdata();
    lVar6 = *(long *)(lVar2 + 0xa0);
    if (lVar6 != 0) {
      lVar5 = lVar6 + (ulong)param_1 * 0x38;
      if (*(uint *)(lVar5 + 0x20) != param_1) {
        printk(&DAT_0010329a,"tran_auto_test_set_property",param_1);
        return 0xfffffdf4;
      }
      printk(&DAT_00102f22,"tran_auto_test_set_property");
      mutex_lock(lVar2 + 0xa8);
      pcVar4 = *(code **)(lVar6 + (ulong)param_1 * 0x38 + 0x28);
      if (pcVar4 != __typeid__ZTSFiP14tran_auto_testP26tran_test_sysfs_field_infoiE_global_addr) {
        __cfi_slowpath(0x2a58dd6084607b6e,pcVar4);
      }
      uVar1 = (*pcVar4)(lVar2,lVar5,param_2);
      mutex_unlock(lVar2 + 0xa8);
      return uVar1;
    }
    puVar3 = &DAT_00102fbf;
  }
  printk(puVar3,"tran_auto_test_set_property");
  return 0xffffffed;
}

