// _tc30_notifier_call  entry=0010293c

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint _tc30_notifier_call(long param_1,undefined4 *param_2)

{
  long lVar1;
  uint uVar2;
  bool bVar3;
  int iVar4;
  int iVar5;
  undefined4 uVar6;
  long lVar7;
  undefined8 extraout_x1;
  char *pcVar8;
  undefined8 *in_x18;
  uint uVar9;
  long lVar10;
  undefined8 unaff_x30;
  undefined8 local_68;
  char local_60 [4];
  char local_5c [4];
  long local_58;
  
  *in_x18 = unaff_x30;
  local_58 = ___stack_chk_guard;
  lVar10 = *(long *)(param_1 + 0xe0);
  if (0 < tc30_dbg_level) {
    uVar6 = *param_2;
    if (*(uint *)(lVar10 + 0x144) < 7) {
      pcVar8 = (&PTR_s_tc30_HW_UNINIT_001062f0)[(int)*(uint *)(lVar10 + 0x144)];
    }
    else {
      printk(&DAT_00105568,"tc30_state_to_str");
      pcVar8 = "tc30_UNKNOWN";
    }
    printk(&DAT_001056b8,"_tc30_notifier_call",uVar6,pcVar8);
  }
  uVar9 = 0xffffffea;
  switch(*param_2) {
  case 0:
    mutex_lock(lVar10 + 0x48);
    *(undefined1 *)(lVar10 + 0xa8) = 0;
    mutex_unlock(lVar10 + 0x48);
    uVar9 = 0;
    break;
  case 1:
    *(undefined4 *)(lVar10 + 0x11c) = 0;
    if (-1 < tc30_dbg_level) {
      printk(&DAT_0010611d,"tc30_plugout_reset");
    }
    lVar10 = *(long *)(param_1 + 0xe0);
    switch(*(undefined4 *)(lVar10 + 0x144)) {
    case 0:
    case 1:
      break;
    case 2:
      mutex_lock(lVar10 + 0x48);
      *(undefined1 *)(lVar10 + 0xa8) = 1;
      mutex_unlock(lVar10 + 0x48);
      break;
    case 3:
      *(undefined4 *)(lVar10 + 0x144) = 2;
      break;
    case 4:
    case 5:
    case 6:
      lVar7 = lVar10 + 0x48;
      mutex_lock(lVar7);
      *(undefined1 *)(lVar10 + 0xa8) = 1;
      mutex_unlock(lVar7);
      lVar1 = lVar10 + 0x10;
      iVar4 = mutex_trylock(lVar1);
      if (iVar4 == 0) {
        iVar4 = 0;
        do {
          if (0 < tc30_dbg_level) {
            printk(&DAT_0010557f,"tc30_plugout_reset",*(undefined4 *)(lVar10 + 0x144),iVar4);
          }
          iVar4 = iVar4 + 1;
          msleep(100);
          iVar5 = mutex_trylock(lVar1);
        } while (iVar5 == 0);
      }
      mutex_lock(lVar7);
      *(undefined1 *)(lVar10 + 0xa8) = 0;
      mutex_unlock(lVar7);
      *(undefined8 *)(lVar10 + 0xc0) = 0x4c4b40ffffffff;
      if (param_1 != 0) {
        uVar6 = charger_dev_enable_6pin_battery_charging(**(undefined8 **)(param_1 + 0x6c0),0);
        printk(&DAT_0010541a,"tc30_hal_vbat_mon_en",0,uVar6);
      }
      *(undefined4 *)(lVar10 + 0x114) = 0;
      mtk_chg_enable_vbus_ovp(1);
      iVar4 = tc30_hal_set_mivr(param_1,extraout_x1,*(undefined4 *)(lVar10 + 0xe4));
      if ((iVar4 < 0) && (0 < tc30_dbg_level)) {
        printk(&DAT_001055bb,"tc30_plugout_reset",iVar4);
      }
      if (*(int *)(param_1 + 0x10) == 1) {
        if (param_1 != 0) {
          lVar7 = *(long *)(*(long *)(param_1 + 0x6c0) + 8);
          if (lVar7 != 0) {
            charger_dev_enable(lVar7,0);
          }
          printk(&DAT_00104faf,"tc30_hal_enable_charger",1,0);
          lVar7 = *(long *)(param_1 + 0x6c0);
          bVar3 = false;
          if (*(long *)(lVar7 + 8) != 0) {
            printk(&DAT_00104fd0,"tc30_hal_charger_enable_chip",1,0,0);
            charger_dev_enable_chip(*(undefined8 *)(lVar7 + 8),0);
            bVar3 = *(long *)(lVar7 + 8) != 0;
          }
          printk(&DAT_0010537c,"tc30_hal_charger_enable_chip",1,0,bVar3);
LAB_00102bd0:
          charger_dev_set_tc30_gpio_enable(**(undefined8 **)(param_1 + 0x6c0),0);
        }
      }
      else if (param_1 != 0) goto LAB_00102bd0;
      if (-1 < tc30_dbg_level) {
        printk(&DAT_00104f77,"tc30_plugout_reset");
      }
      *(undefined4 *)(lVar10 + 0x144) = 2;
      mutex_unlock(lVar1);
      break;
    default:
      if (-1 < tc30_dbg_level) {
        printk(&DAT_001055d7,"tc30_plugout_reset");
      }
    }
    uVar9 = 0;
    *(undefined1 *)(lVar10 + 0x140) = 0;
    break;
  case 2:
    *(undefined4 *)(lVar10 + 0x11c) = 1;
    local_60[0] = '\0';
    local_68 = 0;
    lVar10 = *(long *)(param_1 + 0xe0);
    uVar9 = 0;
    uVar2 = *(uint *)(lVar10 + 0x144);
    if (3 < uVar2) {
      if (uVar2 - 4 < 3) {
        if (*(int *)(param_1 + 0x10) == 1) {
          if (param_1 == 0) {
            bVar3 = true;
          }
          else {
            lVar7 = *(long *)(*(long *)(param_1 + 0x6c0) + 8);
            if (lVar7 != 0) {
              charger_dev_is_enabled(lVar7,local_60);
            }
            printk(&DAT_00104faf,"tc30_hal_is_charger_enable",1,local_60[0]);
            local_5c[0] = '\0';
            charger_dev_is_chip_enabled(*(undefined8 *)(*(long *)(param_1 + 0x6c0) + 8),local_5c);
            bVar3 = local_5c[0] != '\0';
            if ((local_60[0] != '\0') && (local_5c[0] != '\0')) {
              lVar7 = *(long *)(*(long *)(param_1 + 0x6c0) + 8);
              if (lVar7 != 0) {
                charger_dev_get_charging_current(lVar7,(long)&local_68 + 4,local_60[0],bVar3);
              }
              printk(&DAT_00104faf,"tc30_hal_get_charging_current",1,local_68._4_4_);
              lVar7 = *(long *)(*(long *)(param_1 + 0x6c0) + 8);
              if (lVar7 != 0) {
                charger_dev_get_min_charging_current(lVar7,&local_68);
              }
              printk(&DAT_00104faf,"tc30_hal_get_min_charging_current",1,local_68 & 0xffffffff);
              if (0 < tc30_dbg_level) {
                printk(&DAT_00105fb3,local_68._4_4_,local_68 & 0xffffffff,
                       *(undefined4 *)(lVar10 + 0x144));
              }
              if ((int)local_68 < local_68._4_4_ + -500000) {
                *(undefined4 *)(lVar10 + 0x144) = 5;
                mutex_lock(lVar10 + 0x78);
                iVar4 = *(int *)(lVar10 + 0x13c);
                if (499999 < iVar4) {
                  iVar4 = local_68._4_4_ + -500000;
                  *(int *)(lVar10 + 0x13c) = iVar4;
                }
                lVar7 = *(long *)(*(long *)(param_1 + 0x6c0) + 8);
                if (lVar7 != 0) {
                  charger_dev_set_charging_current(lVar7,iVar4);
                }
                uVar9 = 1;
                printk(&DAT_00104faf,"tc30_hal_set_charging_current",1,iVar4);
                mutex_unlock(lVar10 + 0x78);
              }
              else {
                *(undefined4 *)(lVar10 + 0x144) = 6;
                lVar10 = *(long *)(*(long *)(param_1 + 0x6c0) + 8);
                if (lVar10 != 0) {
                  charger_dev_enable(lVar10,0);
                }
                printk(&DAT_00104faf,"tc30_hal_enable_charger",1,0);
                if (**(long **)(param_1 + 0x6c0) != 0) {
                  charger_dev_enable_termination(**(long **)(param_1 + 0x6c0),1);
                }
                uVar9 = 1;
                printk(&DAT_00104faf,"tc30_hal_enable_termination",0,1);
              }
              break;
            }
          }
          *(undefined4 *)(lVar10 + 0x144) = 2;
          if (0 < tc30_dbg_level) {
            printk(&DAT_00105b4a,"tc30_full_event",local_60[0],bVar3);
          }
          tc30_leave(param_1);
          uVar9 = *(byte *)(param_1 + 0x6c8) ^ 1;
          break;
        }
        if (uVar2 == 4) {
          if (0 < tc30_dbg_level) {
            printk(&DAT_00105a68,"tc30_full_event");
          }
          tc30_leave(param_1);
          uVar9 = 0;
          *(undefined4 *)(lVar10 + 0x144) = 2;
          break;
        }
      }
      else if (-1 < tc30_dbg_level) {
        printk(&DAT_001055d7,"tc30_full_event");
      }
      uVar9 = 0;
    }
    break;
  case 0xf:
    uVar9 = 0;
    *(undefined4 *)(lVar10 + 0x118) = 0;
  }
  if (___stack_chk_guard != local_58) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return uVar9;
}

