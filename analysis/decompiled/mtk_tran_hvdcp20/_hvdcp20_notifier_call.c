// _hvdcp20_notifier_call  entry=00102978

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint _hvdcp20_notifier_call(long param_1,undefined4 *param_2)

{
  uint uVar1;
  bool bVar2;
  int iVar3;
  int iVar4;
  undefined4 uVar5;
  long lVar6;
  long lVar7;
  char *pcVar8;
  undefined8 *in_x18;
  undefined8 *puVar9;
  uint uVar10;
  long lVar11;
  undefined8 unaff_x30;
  undefined8 local_68;
  char local_60 [4];
  char local_5c [4];
  long local_58;
  
  *in_x18 = unaff_x30;
  local_58 = ___stack_chk_guard;
  lVar11 = *(long *)(param_1 + 0xe0);
  if (0 < hvdcp20_dbg_level) {
    uVar5 = *param_2;
    if (*(uint *)(lVar11 + 0x144) < 7) {
      pcVar8 = (&PTR_s_hvdcp20_HW_UNINIT_001066d8)[(int)*(uint *)(lVar11 + 0x144)];
    }
    else {
      printk(&DAT_00105825,"hvdcp20_state_to_str");
      pcVar8 = "hvdcp20_UNKNOWN";
    }
    printk(&DAT_00105973,"_hvdcp20_notifier_call",uVar5,pcVar8);
  }
  uVar10 = 0xffffffea;
  switch(*param_2) {
  case 0:
    if (*(char *)(pinfo + 0x164) != '\0') {
      g_huawei_charger_detected = 1;
    }
    mutex_lock(lVar11 + 0x48);
    *(undefined1 *)(lVar11 + 0xa8) = 0;
    mutex_unlock(lVar11 + 0x48);
    uVar10 = 0;
    break;
  case 1:
    *(undefined4 *)(lVar11 + 0x11c) = 0;
    if (-1 < hvdcp20_dbg_level) {
      printk(&DAT_001064e7,"hvdcp20_plugout_reset");
    }
    lVar11 = *(long *)(param_1 + 0xe0);
    switch(*(undefined4 *)(lVar11 + 0x144)) {
    case 0:
    case 1:
      break;
    case 2:
      lVar6 = lVar11 + 0x48;
      mutex_lock(lVar6);
      *(undefined1 *)(lVar11 + 0xa8) = 1;
      goto LAB_00102d98;
    case 3:
      *(undefined4 *)(lVar11 + 0x144) = 2;
      break;
    case 4:
    case 5:
    case 6:
      lVar7 = lVar11 + 0x48;
      mutex_lock(lVar7);
      *(undefined1 *)(lVar11 + 0xa8) = 1;
      mutex_unlock(lVar7);
      lVar6 = lVar11 + 0x10;
      iVar3 = mutex_trylock(lVar6);
      if (iVar3 == 0) {
        iVar3 = 0;
        do {
          if (0 < hvdcp20_dbg_level) {
            printk(&DAT_00105989,"hvdcp20_plugout_reset",*(undefined4 *)(lVar11 + 0x144),iVar3);
          }
          iVar3 = iVar3 + 1;
          msleep(100);
          iVar4 = mutex_trylock(lVar6);
        } while (iVar4 == 0);
      }
      mutex_lock(lVar7);
      *(undefined1 *)(lVar11 + 0xa8) = 0;
      mutex_unlock(lVar7);
      *(undefined8 *)(lVar11 + 0xc0) = 0x4c4b40ffffffff;
      if (param_1 != 0) {
        uVar5 = charger_dev_enable_6pin_battery_charging(**(undefined8 **)(param_1 + 0x6c0),0);
        printk(&DAT_00105669,"hvdcp20_hal_vbat_mon_en",0,uVar5);
      }
      *(undefined4 *)(lVar11 + 0x114) = 0;
      mtk_chg_enable_vbus_ovp(1);
      iVar3 = hvdcp20_hal_set_mivr(param_1,0,*(undefined4 *)(lVar11 + 0xe4));
      if ((iVar3 < 0) && (0 < hvdcp20_dbg_level)) {
        printk(&DAT_0010585e,"hvdcp20_plugout_reset",iVar3);
      }
      if (*(int *)(param_1 + 0x10) == 1) {
        if (param_1 != 0) {
          lVar7 = *(long *)(*(long *)(param_1 + 0x6c0) + 8);
          if (lVar7 != 0) {
            charger_dev_enable(lVar7,0);
          }
          printk(&DAT_00105245,"hvdcp20_hal_enable_charger",1,0);
          lVar7 = *(long *)(param_1 + 0x6c0);
          bVar2 = false;
          if (*(long *)(lVar7 + 8) != 0) {
            printk(&DAT_00105266,"hvdcp20_hal_charger_enable_chip",1,0,0);
            charger_dev_enable_chip(*(undefined8 *)(lVar7 + 8),0);
            bVar2 = *(long *)(lVar7 + 8) != 0;
          }
          printk(&DAT_001055e2,"hvdcp20_hal_charger_enable_chip",1,0,bVar2);
LAB_00102c2c:
          puVar9 = *(undefined8 **)(param_1 + 0x6c0);
          if (puVar9[2] == 0) {
            charger_dev_set_dm_dp_dm_recover(*puVar9);
          }
          else {
            charger_dev_set_dm_dp_dm_recover();
            charger_dev_set_dp_3_0_v(*puVar9,0);
          }
        }
      }
      else if (param_1 != 0) goto LAB_00102c2c;
      if (-1 < hvdcp20_dbg_level) {
        printk(&DAT_0010520f,"hvdcp20_plugout_reset");
      }
      *(undefined4 *)(lVar11 + 0x144) = 2;
LAB_00102d98:
      mutex_unlock(lVar6);
      break;
    default:
      if (-1 < hvdcp20_dbg_level) {
        printk(&DAT_0010587a,"hvdcp20_plugout_reset");
      }
    }
    uVar10 = 0;
    *(undefined1 *)(lVar11 + 0x140) = 0;
    g_huawei_charger_detected = 0;
    break;
  case 2:
    *(undefined4 *)(lVar11 + 0x11c) = 1;
    local_60[0] = '\0';
    local_68 = 0;
    lVar11 = *(long *)(param_1 + 0xe0);
    uVar10 = 0;
    uVar1 = *(uint *)(lVar11 + 0x144);
    if (3 < uVar1) {
      if (uVar1 - 4 < 3) {
        if (*(int *)(param_1 + 0x10) == 1) {
          if (param_1 == 0) {
            bVar2 = true;
          }
          else {
            lVar7 = *(long *)(*(long *)(param_1 + 0x6c0) + 8);
            if (lVar7 != 0) {
              charger_dev_is_enabled(lVar7,local_60);
            }
            printk(&DAT_00105245,"hvdcp20_hal_is_charger_enable",1,local_60[0]);
            local_5c[0] = '\0';
            charger_dev_is_chip_enabled(*(undefined8 *)(*(long *)(param_1 + 0x6c0) + 8),local_5c);
            bVar2 = local_5c[0] != '\0';
            if ((local_60[0] != '\0') && (local_5c[0] != '\0')) {
              lVar7 = *(long *)(*(long *)(param_1 + 0x6c0) + 8);
              if (lVar7 != 0) {
                charger_dev_get_charging_current(lVar7,(long)&local_68 + 4,local_60[0],bVar2);
              }
              printk(&DAT_00105245,"hvdcp20_hal_get_charging_current",1,local_68._4_4_);
              lVar7 = *(long *)(*(long *)(param_1 + 0x6c0) + 8);
              if (lVar7 != 0) {
                charger_dev_get_min_charging_current(lVar7,&local_68);
              }
              printk(&DAT_00105245,"hvdcp20_hal_get_min_charging_current",1,local_68 & 0xffffffff);
              if (0 < hvdcp20_dbg_level) {
                printk(&DAT_0010635d,local_68._4_4_,local_68 & 0xffffffff,
                       *(undefined4 *)(lVar11 + 0x144));
              }
              if ((int)local_68 < local_68._4_4_ + -500000) {
                *(undefined4 *)(lVar11 + 0x144) = 5;
                mutex_lock(lVar11 + 0x78);
                iVar3 = *(int *)(lVar11 + 0x13c);
                if (499999 < iVar3) {
                  iVar3 = local_68._4_4_ + -500000;
                  *(int *)(lVar11 + 0x13c) = iVar3;
                }
                lVar7 = *(long *)(*(long *)(param_1 + 0x6c0) + 8);
                if (lVar7 != 0) {
                  charger_dev_set_charging_current(lVar7,iVar3);
                }
                uVar10 = 1;
                printk(&DAT_00105245,"hvdcp20_hal_set_charging_current",1,iVar3);
                mutex_unlock(lVar11 + 0x78);
              }
              else {
                *(undefined4 *)(lVar11 + 0x144) = 6;
                lVar11 = *(long *)(*(long *)(param_1 + 0x6c0) + 8);
                if (lVar11 != 0) {
                  charger_dev_enable(lVar11,0);
                }
                printk(&DAT_00105245,"hvdcp20_hal_enable_charger",1,0);
                if (**(long **)(param_1 + 0x6c0) != 0) {
                  charger_dev_enable_termination(**(long **)(param_1 + 0x6c0),1);
                }
                uVar10 = 1;
                printk(&DAT_00105245,"hvdcp20_hal_enable_termination",0,1);
              }
              break;
            }
          }
          *(undefined4 *)(lVar11 + 0x144) = 2;
          if (0 < hvdcp20_dbg_level) {
            printk(&DAT_00105e3b,"hvdcp20_full_event",local_60[0],bVar2);
          }
          hvdcp20_leave(param_1);
          uVar10 = *(byte *)(param_1 + 0x6c8) ^ 1;
          break;
        }
        if (uVar1 == 4) {
          if (0 < hvdcp20_dbg_level) {
            printk(&DAT_00105d98,"hvdcp20_full_event");
          }
          hvdcp20_leave(param_1);
          uVar10 = 0;
          *(undefined4 *)(lVar11 + 0x144) = 2;
          break;
        }
      }
      else if (-1 < hvdcp20_dbg_level) {
        printk(&DAT_0010587a,"hvdcp20_full_event");
      }
      uVar10 = 0;
    }
    break;
  case 0xf:
    uVar10 = 0;
    *(undefined4 *)(lVar11 + 0x118) = 0;
  }
  if (___stack_chk_guard != local_58) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return uVar10;
}

