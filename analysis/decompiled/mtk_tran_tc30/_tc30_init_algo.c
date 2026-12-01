// _tc30_init_algo  entry=00100ff8

undefined8 _tc30_init_algo(long param_1)

{
  char cVar1;
  int iVar2;
  undefined4 uVar3;
  ulong uVar4;
  undefined *puVar5;
  undefined8 uVar6;
  char cVar7;
  undefined8 *in_x18;
  long lVar8;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  lVar8 = *(long *)(param_1 + 0xe0);
  mutex_lock(lVar8 + 0x10);
  iVar2 = tc30_hal_init_hardware(param_1);
  if (iVar2 == 0) {
    *(undefined4 *)(lVar8 + 0x144) = 2;
  }
  else {
    *(undefined4 *)(lVar8 + 0x144) = 1;
    if (0 < tc30_dbg_level) {
      printk(&DAT_00105b76,"_tc30_init_algo");
    }
  }
  if (param_1 != 0) {
    uVar3 = charger_dev_enable_6pin_battery_charging(**(undefined8 **)(param_1 + 0x6c0),0);
    printk(&DAT_0010541a,"tc30_hal_vbat_mon_en",0,uVar3);
  }
  *(undefined4 *)(lVar8 + 0x114) = 0;
  *(undefined4 *)(lVar8 + 0x11c) = 0;
  *(undefined1 *)(lVar8 + 0x140) = 0;
  if ((*(long *)(lVar8 + 8) == 0) && (0 < tc30_dbg_level)) {
    printk(&DAT_00105514,"_tc30_init_algo",0xffffffea);
  }
  if (*(int *)(param_1 + 0x10) == 1) {
    if (param_1 != 0) {
      cVar1 = **(long **)(param_1 + 0x6c0) != 0;
      cVar7 = '\x01';
      if ((bool)cVar1) {
        cVar7 = '\x02';
      }
      if ((*(long **)(param_1 + 0x6c0))[1] != 0) {
        cVar1 = cVar7;
      }
      *(uint *)(param_1 + 0x10) = (uint)(cVar1 == '\x02');
      goto LAB_00101150;
    }
    uRam0000000000000010 = 0;
    uVar6 = 0xffffffea;
  }
  else {
    if ((*(int *)(param_1 + 0x10) == 2) && (0 < tc30_dbg_level)) {
      printk(&DAT_0010529e,"_tc30_init_algo");
    }
    *(undefined4 *)(param_1 + 0x10) = 0;
    if (param_1 == 0) {
      uVar6 = 0xffffffea;
    }
    else {
LAB_00101150:
      uVar4 = power_supply_get_by_name("mtk-master-charger");
      if ((uVar4 == 0) || (0xfffffffffffff000 < uVar4)) {
        puVar5 = &DAT_00105959;
      }
      else {
        uVar4 = power_supply_get_drvdata();
        if ((uVar4 != 0) && (uVar4 < 0xfffffffffffff001)) {
          iVar2 = *(int *)(uVar4 + 0x900);
          printk(&DAT_001053c9,"_tc30_init_algo",iVar2);
          if (0 < iVar2) {
            tc30_dbg_level = iVar2;
          }
          goto LAB_001011dc;
        }
        puVar5 = &DAT_00105ff2;
      }
      printk(puVar5,"tc30_hal_get_log_level");
      uVar6 = 0xffffffff;
    }
  }
  printk(&DAT_001053c9,"_tc30_init_algo",uVar6);
LAB_001011dc:
  mutex_unlock(lVar8 + 0x10);
  if (-1 < tc30_dbg_level) {
    printk(&DAT_00105531,"_tc30_init_algo",*(undefined4 *)(param_1 + 0x10));
  }
  return 0;
}

