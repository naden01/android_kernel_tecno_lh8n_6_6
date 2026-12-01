// hvdcp20_hal_init_hardware  entry=00103668

undefined8 hvdcp20_hal_init_hardware(long param_1)

{
  undefined *puVar1;
  long lVar2;
  undefined8 uVar3;
  undefined8 *in_x18;
  long *plVar4;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  printk(&DAT_001064e7,"hvdcp20_hal_init_hardware");
  if (param_1 == 0) {
    printk(&DAT_00105751,"hvdcp20_hal_init_hardware");
    uVar3 = 0xffffffea;
  }
  else {
    plVar4 = *(long **)(param_1 + 0x6c0);
    if (plVar4 == (long *)0x0) {
      plVar4 = (long *)devm_kmalloc(**(long **)(param_1 + 0xe0) + 0x10,0x20,0xdc0);
      if (plVar4 == (long *)0x0) {
        return 0xfffffff4;
      }
      *(long **)(param_1 + 0x6c0) = plVar4;
    }
    lVar2 = get_charger_by_name("primary_chg");
    *plVar4 = lVar2;
    if (lVar2 == 0) {
      printk(&DAT_0010537a,"hvdcp20_hal_init_hardware");
      uVar3 = 0xffffffed;
    }
    else {
      printk(&DAT_001064ed,"hvdcp20_hal_init_hardware");
      lVar2 = get_charger_by_name("secondary_chg");
      plVar4[1] = lVar2;
      puVar1 = &DAT_0010567c;
      if (lVar2 != 0) {
        puVar1 = &DAT_00105f5c;
      }
      printk(puVar1,"hvdcp20_hal_init_hardware");
      lVar2 = get_charger_by_name("hvdcp20_chg");
      plVar4[2] = lVar2;
      puVar1 = &DAT_00105764;
      if (lVar2 != 0) {
        puVar1 = &DAT_00105fe5;
      }
      printk(puVar1,"hvdcp20_hal_init_hardware");
      if (plVar4[3] == 0) {
        lVar2 = tran_get_by_name("usb_control");
        uVar3 = 0;
        plVar4[3] = lVar2;
      }
      else {
        uVar3 = 0;
      }
    }
  }
  return uVar3;
}

