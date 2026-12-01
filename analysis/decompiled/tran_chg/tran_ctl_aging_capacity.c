// tran_ctl_aging_capacity  entry=00100228

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void tran_ctl_aging_capacity(undefined8 param_1,uint param_2)

{
  int iVar1;
  int iVar2;
  int iVar3;
  bool bVar4;
  ulong uVar5;
  long lVar6;
  undefined *puVar7;
  undefined8 *in_x18;
  undefined8 unaff_x30;
  ulong local_50;
  long local_48;
  
  *in_x18 = unaff_x30;
  local_48 = ___stack_chk_guard;
  if (tran_ctl_aging_capacity_info == 0) {
    lVar6 = power_supply_get_by_name("mtk-master-charger");
    if (lVar6 == 0) {
      if (TRAN_THERMAL_LOG < 1) goto LAB_001005c4;
      puVar7 = &DAT_0010456c;
    }
    else {
      tran_ctl_aging_capacity_info = power_supply_get_drvdata();
      if (tran_ctl_aging_capacity_info != 0) goto LAB_00100268;
      if (TRAN_THERMAL_LOG < 1) goto LAB_001005c4;
      puVar7 = &DAT_001047ed;
    }
    printk(puVar7,"tran_ctl_aging_capacity");
    goto LAB_001005c4;
  }
LAB_00100268:
  lVar6 = tran_ctl_aging_capacity_info;
  if ((monkey_flag != 2) && (tran_is_aging_mode != 1)) {
    if (monkey_flag == 6) {
      charger_dev_enable(param_1,1);
      charger_dev_enable_hz(param_1,0);
      iVar1 = monkey_flag;
      lVar6 = tran_ctl_aging_capacity_info;
      if (TRAN_THERMAL_LOG < 1) goto LAB_001005c4;
      local_50 = 0;
      uVar5 = *(ulong *)(tran_ctl_aging_capacity_info + 0x410);
      if ((uVar5 == 0) || (0xfffffffffffff000 < uVar5)) {
        printk(&DAT_0010534d,"tran_get_uisoc");
        uVar5 = devm_power_supply_get_by_phandle(*(long *)(lVar6 + 0x18) + 0x10,"gauge");
        *(ulong *)(lVar6 + 0x410) = uVar5;
        if (uVar5 != 0) goto LAB_0010049c;
LAB_001004a4:
        printk(&DAT_00104818,"tran_get_uisoc");
        uVar5 = 0x32;
      }
      else {
LAB_0010049c:
        if (0xfffffffffffff000 < uVar5) goto LAB_001004a4;
        power_supply_get_property(uVar5,0x2e,&local_50);
        uVar5 = local_50 & 0xffffffff;
      }
      printk(&DAT_00104aeb,iVar1,uVar5,1);
      goto LAB_001005c4;
    }
    if (monkey_flag == 5) {
      charger_dev_enable(param_1,0);
      charger_dev_enable_hz(param_1,1);
      iVar1 = monkey_flag;
      lVar6 = tran_ctl_aging_capacity_info;
      if (TRAN_THERMAL_LOG < 1) goto LAB_001005c4;
      local_50 = 0;
      uVar5 = *(ulong *)(tran_ctl_aging_capacity_info + 0x410);
      if ((uVar5 == 0) || (0xfffffffffffff000 < uVar5)) {
        printk(&DAT_0010534d,"tran_get_uisoc");
        uVar5 = devm_power_supply_get_by_phandle(*(long *)(lVar6 + 0x18) + 0x10,"gauge");
        *(ulong *)(lVar6 + 0x410) = uVar5;
        if (uVar5 != 0) goto LAB_00100404;
LAB_0010040c:
        printk(&DAT_00104818,"tran_get_uisoc");
        uVar5 = 0x32;
      }
      else {
LAB_00100404:
        if (0xfffffffffffff000 < uVar5) goto LAB_0010040c;
        power_supply_get_property(uVar5,0x2e,&local_50);
        uVar5 = local_50 & 0xffffffff;
      }
      printk(&DAT_00104f84,iVar1,uVar5,0);
      goto LAB_001005c4;
    }
    if (monkey_flag != 4) {
      if (kick_to_80 == 1) {
        charger_dev_enable_hz(param_1,0);
        if (0 < TRAN_THERMAL_LOG) {
          printk(&DAT_00104b0f);
        }
      }
      kick_to_80 = 0;
      charger_dev_enable(param_1,param_2 & 1);
      goto LAB_001005c4;
    }
    local_50 = 0;
    uVar5 = *(ulong *)(tran_ctl_aging_capacity_info + 0x410);
    if ((uVar5 == 0) || (0xfffffffffffff000 < uVar5)) {
      printk(&DAT_0010534d,"tran_get_uisoc");
      uVar5 = devm_power_supply_get_by_phandle(*(long *)(lVar6 + 0x18) + 0x10,"gauge");
      *(ulong *)(lVar6 + 0x410) = uVar5;
      if (uVar5 != 0) goto LAB_001002b4;
LAB_00100714:
      printk(&DAT_00104818,"tran_get_uisoc");
LAB_00100728:
      lVar6 = tran_ctl_aging_capacity_info;
      local_50 = 0;
      uVar5 = *(ulong *)(tran_ctl_aging_capacity_info + 0x410);
      if ((uVar5 == 0) || (0xfffffffffffff000 < uVar5)) {
        printk(&DAT_0010534d,"tran_get_uisoc");
        uVar5 = devm_power_supply_get_by_phandle(*(long *)(lVar6 + 0x18) + 0x10,"gauge");
        *(ulong *)(lVar6 + 0x410) = uVar5;
        if (uVar5 != 0) goto LAB_00100740;
      }
      else {
LAB_00100740:
        if (uVar5 < 0xfffffffffffff001) {
          power_supply_get_property(uVar5,0x2e,&local_50);
          if ((int)local_50 < 0x29) {
            kick_to_80 = 0;
          }
          goto LAB_00100768;
        }
      }
      printk(&DAT_00104818,"tran_get_uisoc");
    }
    else {
LAB_001002b4:
      if (0xfffffffffffff000 < uVar5) goto LAB_00100714;
      power_supply_get_property(uVar5,0x2e,&local_50);
      if ((int)local_50 < 0x46) goto LAB_00100728;
      kick_to_80 = 1;
    }
LAB_00100768:
    iVar2 = kick_to_80;
    bVar4 = kick_to_80 == 0;
    charger_dev_enable(param_1,bVar4);
    charger_dev_enable_hz(param_1,!bVar4);
    iVar3 = kick_to_80;
    iVar1 = monkey_flag;
    lVar6 = tran_ctl_aging_capacity_info;
    if (TRAN_THERMAL_LOG < 1) goto LAB_001005c4;
    local_50 = 0;
    uVar5 = *(ulong *)(tran_ctl_aging_capacity_info + 0x410);
    if ((uVar5 == 0) || (0xfffffffffffff000 < uVar5)) {
      printk(&DAT_0010534d,"tran_get_uisoc");
      uVar5 = devm_power_supply_get_by_phandle(*(long *)(lVar6 + 0x18) + 0x10,"gauge");
      *(ulong *)(lVar6 + 0x410) = uVar5;
      if (uVar5 != 0) goto LAB_001007f0;
LAB_001007f8:
      printk(&DAT_00104818,"tran_get_uisoc");
      uVar5 = 0x32;
    }
    else {
LAB_001007f0:
      if (0xfffffffffffff000 < uVar5) goto LAB_001007f8;
      power_supply_get_property(uVar5,0x2e,&local_50);
      uVar5 = local_50 & 0xffffffff;
    }
    printk(&DAT_00103f03,iVar1,iVar3,uVar5,iVar2 == 0);
    goto LAB_001005c4;
  }
  local_50 = 0;
  uVar5 = *(ulong *)(tran_ctl_aging_capacity_info + 0x410);
  if ((uVar5 == 0) || (0xfffffffffffff000 < uVar5)) {
    printk(&DAT_0010534d,"tran_get_uisoc");
    uVar5 = devm_power_supply_get_by_phandle(*(long *)(lVar6 + 0x18) + 0x10,"gauge");
    *(ulong *)(lVar6 + 0x410) = uVar5;
    if (uVar5 != 0) goto LAB_001002f8;
LAB_00100530:
    printk(&DAT_00104818,"tran_get_uisoc");
LAB_00100544:
    lVar6 = tran_ctl_aging_capacity_info;
    local_50 = 0;
    uVar5 = *(ulong *)(tran_ctl_aging_capacity_info + 0x410);
    if ((uVar5 == 0) || (0xfffffffffffff000 < uVar5)) {
      printk(&DAT_0010534d,"tran_get_uisoc");
      uVar5 = devm_power_supply_get_by_phandle(*(long *)(lVar6 + 0x18) + 0x10,"gauge");
      *(ulong *)(lVar6 + 0x410) = uVar5;
      if (uVar5 != 0) goto LAB_0010055c;
LAB_001006a0:
      printk(&DAT_00104818,"tran_get_uisoc");
    }
    else {
LAB_0010055c:
      if (0xfffffffffffff000 < uVar5) goto LAB_001006a0;
      power_supply_get_property(uVar5,0x2e,&local_50);
      if (0x46 < (int)local_50) {
        bVar4 = kick_to_80 == 0;
        goto LAB_0010059c;
      }
    }
    kick_to_80 = 0;
    bVar4 = true;
  }
  else {
LAB_001002f8:
    if (0xfffffffffffff000 < uVar5) goto LAB_00100530;
    power_supply_get_property(uVar5,0x2e,&local_50);
    if ((int)local_50 < 0x4b) goto LAB_00100544;
    bVar4 = false;
    kick_to_80 = 1;
  }
LAB_0010059c:
  charger_dev_enable(param_1,bVar4);
  charger_dev_enable_hz(param_1,bVar4 ^ 1);
  iVar2 = kick_to_80;
  iVar1 = monkey_flag;
  lVar6 = tran_ctl_aging_capacity_info;
  if (TRAN_THERMAL_LOG < 1) goto LAB_001005c4;
  local_50 = 0;
  uVar5 = *(ulong *)(tran_ctl_aging_capacity_info + 0x410);
  if ((uVar5 == 0) || (0xfffffffffffff000 < uVar5)) {
    printk(&DAT_0010534d,"tran_get_uisoc");
    uVar5 = devm_power_supply_get_by_phandle(*(long *)(lVar6 + 0x18) + 0x10,"gauge");
    *(ulong *)(lVar6 + 0x410) = uVar5;
    if (uVar5 != 0) goto LAB_0010064c;
LAB_00100654:
    printk(&DAT_00104818,"tran_get_uisoc");
    uVar5 = 0x32;
  }
  else {
LAB_0010064c:
    if (0xfffffffffffff000 < uVar5) goto LAB_00100654;
    power_supply_get_property(uVar5,0x2e,&local_50);
    uVar5 = local_50 & 0xffffffff;
  }
  printk(&DAT_001042b0,iVar1,iVar2,uVar5,bVar4);
LAB_001005c4:
  if (___stack_chk_guard != local_48) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}

