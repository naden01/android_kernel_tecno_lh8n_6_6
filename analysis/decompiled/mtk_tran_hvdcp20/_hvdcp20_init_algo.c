// _hvdcp20_init_algo  entry=00101014

undefined8 _hvdcp20_init_algo(long param_1)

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
  iVar2 = hvdcp20_hal_init_hardware(param_1);
  if (iVar2 == 0) {
    *(undefined4 *)(lVar8 + 0x144) = 2;
  }
  else {
    *(undefined4 *)(lVar8 + 0x144) = 1;
    if (0 < hvdcp20_dbg_level) {
      printk(&DAT_00105e80,"_hvdcp20_init_algo");
    }
  }
  if (param_1 != 0) {
    uVar3 = charger_dev_enable_6pin_battery_charging(**(undefined8 **)(param_1 + 0x6c0),0);
    printk(&DAT_00105669,"hvdcp20_hal_vbat_mon_en",0,uVar3);
  }
  *(undefined4 *)(lVar8 + 0x114) = 0;
  *(undefined4 *)(lVar8 + 0x11c) = 0;
  *(undefined1 *)(lVar8 + 0x140) = 0;
  if ((*(long *)(lVar8 + 8) == 0) && (0 < hvdcp20_dbg_level)) {
    printk(&DAT_00105724,"_hvdcp20_init_algo",0xffffffea);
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
      goto LAB_0010116c;
    }
    uRam0000000000000010 = 0;
    uVar6 = 0xffffffea;
  }
  else {
    if ((*(int *)(param_1 + 0x10) == 2) && (0 < hvdcp20_dbg_level)) {
      printk(&DAT_0010551e,"_hvdcp20_init_algo");
    }
    *(undefined4 *)(param_1 + 0x10) = 0;
    if (param_1 == 0) {
      uVar6 = 0xffffffea;
    }
    else {
LAB_0010116c:
      uVar4 = power_supply_get_by_name("mtk-master-charger");
      if ((uVar4 == 0) || (0xfffffffffffff000 < uVar4)) {
        puVar5 = &DAT_00105c1a;
      }
      else {
        uVar4 = power_supply_get_drvdata();
        if ((uVar4 != 0) && (uVar4 < 0xfffffffffffff001)) {
          iVar2 = *(int *)(uVar4 + 0x900);
          printk(&DAT_00105656,"_hvdcp20_init_algo",iVar2);
          if (0 < iVar2) {
            hvdcp20_dbg_level = iVar2;
          }
          goto LAB_001011f8;
        }
        puVar5 = &DAT_001063e3;
      }
      printk(puVar5,"hvdcp20_hal_get_log_level");
      uVar6 = 0xffffffff;
    }
  }
  printk(&DAT_00105656,"_hvdcp20_init_algo",uVar6);
LAB_001011f8:
  mutex_unlock(lVar8 + 0x10);
  pinfo = get_mtk_charger();
  hrtimer_init(&hvdcp20_huawei_hrtimer,1,1);
  DAT_00104c70 = hvdcp20_huawei_hrtimer_func_cfi_jt;
  if (-1 < hvdcp20_dbg_level) {
    printk(&DAT_00105741,"_hvdcp20_init_algo",*(undefined4 *)(param_1 + 0x10));
  }
  return 0;
}

