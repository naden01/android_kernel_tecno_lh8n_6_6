// _hvdcp20_start_algo  entry=001013dc

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int _hvdcp20_start_algo(long param_1)

{
  long *plVar1;
  uint uVar2;
  undefined4 uVar3;
  undefined4 uVar4;
  bool bVar5;
  undefined4 uVar6;
  undefined4 uVar7;
  int iVar8;
  int iVar9;
  int iVar10;
  int iVar11;
  int iVar12;
  int iVar13;
  int iVar14;
  undefined4 uVar15;
  undefined4 uVar16;
  undefined4 uVar17;
  undefined *puVar18;
  ulong uVar19;
  char *pcVar20;
  long lVar21;
  undefined8 *in_x18;
  long lVar22;
  long lVar23;
  undefined8 uVar24;
  long lVar25;
  long lVar26;
  undefined8 unaff_x30;
  int local_7c;
  ulong local_78;
  char local_6c [4];
  long local_68;
  
  *in_x18 = unaff_x30;
  local_68 = ___stack_chk_guard;
  lVar23 = *(long *)(param_1 + 0xe0);
  mutex_lock();
  __pm_stay_awake(*(undefined8 *)(lVar23 + 0x40));
  iVar14 = 0;
  uVar24 = 0;
  plVar1 = (long *)(param_1 + 0x6c0);
  do {
    if (1 < hvdcp20_dbg_level) {
      uVar2 = *(uint *)(lVar23 + 0x144);
      if (uVar2 < 7) {
        pcVar20 = (&PTR_s_hvdcp20_HW_UNINIT_001066d8)[(int)uVar2];
      }
      else {
        printk(&DAT_00105825,"hvdcp20_state_to_str",uVar2);
        pcVar20 = "hvdcp20_UNKNOWN";
      }
      printk(&DAT_00105d09,"_hvdcp20_start_algo",uVar2,pcVar20,uVar24);
    }
    uVar2 = *(uint *)(lVar23 + 0x144);
    if (uVar2 - 4 < 3) {
      lVar22 = *(long *)(param_1 + 0xe0);
      if (*(char *)(lVar22 + 0xa8) == '\0') {
        iVar9 = hvdcp20_hal_get_vbat(param_1);
        iVar10 = hvdcp20_hal_get_vbus(param_1);
        iVar11 = hvdcp20_hal_get_ibat(param_1);
        uVar17 = *(undefined4 *)(lVar22 + 0xc0);
        iVar8 = *(int *)(lVar22 + 0xc4);
        iVar12 = hvdcp20_hal_get_vbus(param_1);
        iVar13 = iVar12 - *(int *)(lVar22 + 0xb8);
        iVar14 = -iVar13;
        if (-1 < iVar13) {
          iVar14 = iVar13;
        }
        if (iVar14 < 1000000) {
          if (0 < hvdcp20_dbg_level) {
            printk(&DAT_00105be6,"__hvdcp20_run",iVar12);
          }
          iVar13 = hvdcp20_leave(param_1);
          *(int *)(lVar22 + 0xb8) = iVar12;
          iVar14 = 1;
          goto joined_r0x00101664;
        }
        iVar11 = hvdcp20_hal_get_ibat(param_1);
        iVar14 = hvdcp20_hal_get_uisoc(param_1);
        if (((0 < iVar11) && (*(int *)(lVar22 + 0xe0) < iVar14)) &&
           (iVar11 < *(int *)(lVar22 + 0xd8))) {
          iVar13 = hvdcp20_leave(param_1);
          if (hvdcp20_dbg_level < 1) {
            iVar14 = 7;
          }
          else {
            printk(&DAT_001060cf,"__hvdcp20_run",iVar14,*(undefined4 *)(lVar22 + 0xe0));
            iVar14 = 7;
          }
          goto joined_r0x00101664;
        }
        iVar13 = *(int *)(lVar22 + 0xbc);
        iVar10 = iVar10 - iVar13;
        iVar14 = -iVar10;
        if (-1 < iVar10) {
          iVar14 = iVar10;
        }
        *(int *)(lVar22 + 0xc4) = iVar13;
        if (iVar14 < 1000000) {
          hvdcp20_hal_set_mivr(param_1,0,iVar13 + -800000);
          iVar13 = 0;
LAB_001017a8:
          iVar14 = 0;
        }
        else {
          iVar13 = hvdcp20_set_ta_vchr(param_1);
          if (iVar13 == 0) {
            hvdcp20_hal_set_mivr(param_1,0,*(int *)(lVar22 + 0xc4) + -800000);
            goto LAB_001017a8;
          }
          hvdcp20_leave(param_1);
          iVar14 = 2;
        }
        if (*(int *)(param_1 + 0x10) != 1) {
          local_7c = -1;
          local_78 = CONCAT44(local_78._4_4_,0xffffffff);
          lVar25 = *(long *)(param_1 + 0xe0);
          if ((*(int *)(lVar25 + 0x120) == 0) || (*(int *)(lVar25 + 0x128) == 0)) {
            printk(&DAT_001060f6);
          }
          else {
            mutex_lock(lVar25 + 0x78);
            iVar10 = *(int *)(lVar25 + 0x128);
            iVar12 = *(int *)(lVar25 + 0xf0);
            if (iVar10 == -1) {
LAB_00101954:
              *(int *)(lVar25 + 0x134) = iVar12;
            }
            else {
              if (iVar10 < iVar12) {
                *(int *)(lVar25 + 0x134) = iVar10;
              }
              if (param_1 != 0) {
                if (*(long *)*plVar1 != 0) {
                  charger_dev_get_min_charging_current(*(long *)*plVar1,&local_78);
                }
                printk(&DAT_00105245,"hvdcp20_hal_get_min_charging_current",0,local_78 & 0xffffffff)
                ;
                iVar10 = *(int *)(lVar25 + 0x128);
              }
              if (iVar10 < (int)local_78) {
                iVar12 = 0;
                goto LAB_00101954;
              }
            }
            iVar10 = *(int *)(lVar25 + 0x120);
            iVar12 = *(int *)(lVar25 + 0xec);
            if ((iVar10 == -1) || (iVar12 <= iVar10)) {
LAB_00101988:
              *(int *)(lVar25 + 0x130) = iVar12;
            }
            else {
              *(int *)(lVar25 + 0x130) = iVar10;
              if (param_1 != 0) {
                if (*(long *)*plVar1 != 0) {
                  charger_dev_get_min_input_current(*(long *)*plVar1,&local_7c);
                }
                printk(&DAT_00105245,"hvdcp20_hal_get_min_input_current",0,local_7c);
                iVar10 = *(int *)(lVar25 + 0x120);
              }
              if (iVar10 < local_7c) {
                iVar12 = 0;
                goto LAB_00101988;
              }
            }
            mutex_unlock(lVar25 + 0x78);
            if ((*(int *)(lVar25 + 0x130) != 0) && (*(int *)(lVar25 + 0x134) != 0)) {
              if (param_1 == 0) {
                iVar10 = *(int *)(lVar25 + 0x114);
                if (iVar10 != 0) goto LAB_001019b4;
LAB_001023b4:
                if (param_1 != 0) {
                  uVar15 = charger_dev_enable_6pin_battery_charging(*(undefined8 *)*plVar1,0);
                  printk(&DAT_00105669,"hvdcp20_hal_vbat_mon_en",0,uVar15);
                  if (*(long *)*plVar1 != 0) {
                    charger_dev_set_constant_voltage
                              (*(long *)*plVar1,*(undefined4 *)(lVar25 + 0x110));
                  }
                }
                if (((*(int *)(lVar25 + 0x118) != 0) && (*(int *)(lVar25 + 0x11c) != 1)) &&
                   (param_1 != 0)) {
                  uVar15 = charger_dev_enable_6pin_battery_charging(*(undefined8 *)*plVar1,1);
                  printk(&DAT_00105669,"hvdcp20_hal_vbat_mon_en",1,uVar15);
                }
                if (-1 < hvdcp20_dbg_level) {
                  printk(&DAT_00105ab1,"hvdcp20_sc_set_charger",*(undefined4 *)(lVar25 + 0x114),
                         *(undefined4 *)(lVar25 + 0x110),*(undefined4 *)(lVar25 + 0x118));
                }
                *(undefined4 *)(lVar25 + 0x114) = *(undefined4 *)(lVar25 + 0x110);
              }
              else {
                uVar19 = power_supply_get_by_name("mtk-master-charger");
                if (uVar19 == 0) {
                  puVar18 = &DAT_00105c1a;
LAB_0010232c:
                  printk(puVar18,"hvdcp20_hal_get_bypass_energy");
LAB_00102338:
                  iVar12 = *(int *)(lVar25 + 0x134);
                }
                else {
                  puVar18 = &DAT_00105c1a;
                  if (0xfffffffffffff000 < uVar19) goto LAB_0010232c;
                  uVar19 = power_supply_get_drvdata(uVar19);
                  if (uVar19 == 0) {
                    puVar18 = &DAT_001063e3;
                    goto LAB_0010232c;
                  }
                  puVar18 = &DAT_001063e3;
                  if (0xfffffffffffff000 < uVar19) goto LAB_0010232c;
                  iVar10 = *(int *)(uVar19 + 0x10);
                  printk(&DAT_001057b0,"hvdcp20_hal_get_bypass_energy",iVar10);
                  if ((iVar10 != 0x1e) && (iVar10 != 0x32)) goto LAB_00102338;
                  iVar10 = *(int *)(lVar25 + 0x134) * iVar10;
                  iVar12 = 500000;
                  if (49999999 < iVar10) {
                    iVar12 = iVar10 / 100;
                  }
                  *(int *)(lVar25 + 0x134) = iVar12;
                }
                if (*(long *)*plVar1 != 0) {
                  charger_dev_set_charging_current(*(long *)*plVar1,iVar12);
                }
                printk(&DAT_00105245,"hvdcp20_hal_set_charging_current",0,iVar12);
                uVar15 = *(undefined4 *)(lVar25 + 0x130);
                if (*(long *)*plVar1 != 0) {
                  charger_dev_set_input_current(*(long *)*plVar1,uVar15);
                }
                printk(&DAT_00105245,"hvdcp20_hal_set_input_current",0,uVar15);
                iVar10 = *(int *)(lVar25 + 0x114);
                if (iVar10 == 0) goto LAB_001023b4;
LAB_001019b4:
                if ((iVar10 != *(int *)(lVar25 + 0x110)) || (*(int *)(lVar25 + 0x118) == 0))
                goto LAB_001023b4;
                if ((*(int *)(lVar25 + 0x11c) != 1) &&
                   (*(undefined4 *)(lVar25 + 0x11c) = 1, param_1 != 0)) {
                  uVar15 = charger_dev_enable_6pin_battery_charging(*(undefined8 *)*plVar1,1);
                  printk(&DAT_00105669,"hvdcp20_hal_vbat_mon_en",1,uVar15);
                }
              }
              if (-1 < hvdcp20_dbg_level) {
                uVar3 = *(undefined4 *)(param_1 + 0x10);
                uVar7 = *(undefined4 *)(lVar25 + 0x144);
                uVar6 = *(undefined4 *)(lVar25 + 0x110);
                uVar16 = *(undefined4 *)(lVar25 + 0x130);
                uVar15 = *(undefined4 *)(lVar25 + 0x134);
                puVar18 = &DAT_0010562b;
                pcVar20 = "hvdcp20_sc_set_charger";
                uVar4 = (int)local_78;
                iVar10 = local_7c;
                goto LAB_00102450;
              }
              goto LAB_001023e8;
            }
            if (0 < hvdcp20_dbg_level) {
              printk(&DAT_0010522c,*(int *)(lVar25 + 0x130),*(undefined4 *)(lVar25 + 0x134));
            }
          }
          iVar13 = hvdcp20_leave(param_1);
          iVar14 = 7;
          goto joined_r0x00101664;
        }
        local_7c = -1;
        local_78 = CONCAT44(local_78._4_4_,0xffffffff);
        lVar25 = *(long *)(param_1 + 0xe0);
        if (((*(int *)(lVar25 + 0x120) == 0) || (*(int *)(lVar25 + 0x128) == 0)) ||
           (*(int *)(lVar25 + 300) == 0)) {
          printk(&DAT_001060f6);
LAB_00101bdc:
          iVar13 = hvdcp20_leave(param_1);
          iVar14 = 7;
          goto joined_r0x00101664;
        }
        mutex_lock(lVar25 + 0x78);
        iVar10 = *(int *)(lVar25 + 0x120);
        iVar12 = *(int *)(lVar25 + 0xf4);
        if ((iVar10 == -1) || (iVar12 <= iVar10)) {
LAB_00101818:
          *(int *)(lVar25 + 0x130) = iVar12;
        }
        else {
          *(int *)(lVar25 + 0x130) = iVar10;
          if (param_1 != 0) {
            if (*(long *)*plVar1 != 0) {
              charger_dev_get_min_input_current(*(long *)*plVar1,&local_7c);
            }
            printk(&DAT_00105245,"hvdcp20_hal_get_min_input_current",0,local_7c);
            iVar10 = *(int *)(lVar25 + 0x120);
          }
          if (iVar10 < local_7c) {
            iVar12 = 0;
            goto LAB_00101818;
          }
        }
        iVar10 = *(int *)(lVar25 + 0x128);
        iVar12 = *(int *)(lVar25 + 0xf8);
        if ((iVar10 == -1) || (iVar12 <= iVar10)) {
LAB_0010184c:
          *(int *)(lVar25 + 0x134) = iVar12;
        }
        else {
          *(int *)(lVar25 + 0x134) = iVar10;
          if (param_1 != 0) {
            if (*(long *)*plVar1 != 0) {
              charger_dev_get_min_charging_current(*(long *)*plVar1,&local_78);
            }
            printk(&DAT_00105245,"hvdcp20_hal_get_min_charging_current",0,local_78 & 0xffffffff);
            iVar10 = *(int *)(lVar25 + 0x128);
          }
          if (iVar10 < (int)local_78) {
            iVar12 = 0;
            goto LAB_0010184c;
          }
        }
        if (*(int *)(lVar25 + 0x144) == 4) {
          *(undefined4 *)(lVar25 + 0x13c) = *(undefined4 *)(lVar25 + 0xfc);
          *(undefined4 *)(lVar25 + 0x138) = *(undefined4 *)(lVar25 + 0x130);
        }
        iVar10 = *(int *)(lVar25 + 300);
        if ((iVar10 != -1) && (iVar10 < *(int *)(lVar25 + 0x13c))) {
          *(int *)(lVar25 + 0x13c) = iVar10;
          if (param_1 != 0) {
            if (*(long *)(*plVar1 + 8) != 0) {
              charger_dev_get_min_charging_current(*(long *)(*plVar1 + 8),&local_78);
            }
            printk(&DAT_00105245,"hvdcp20_hal_get_min_charging_current",1,local_78 & 0xffffffff);
            iVar10 = *(int *)(lVar25 + 300);
          }
          if (iVar10 < (int)local_78) {
            *(undefined4 *)(lVar25 + 0x13c) = 0;
          }
        }
        mutex_unlock(lVar25 + 0x78);
        if (((*(int *)(lVar25 + 0x130) == 0) || (*(int *)(lVar25 + 0x134) == 0)) ||
           (*(int *)(lVar25 + 0x13c) == 0)) {
          if (0 < hvdcp20_dbg_level) {
            printk(&DAT_0010638e,*(int *)(lVar25 + 0x130),*(undefined4 *)(lVar25 + 0x134),
                   *(undefined4 *)(lVar25 + 0x13c));
          }
          if (param_1 != 0) {
            if (*(long *)(*plVar1 + 8) != 0) {
              charger_dev_enable(*(long *)(*plVar1 + 8),0);
            }
            printk(&DAT_00105245,"hvdcp20_hal_enable_charger",1,0);
            lVar21 = *plVar1;
            lVar25 = 0;
            if (*(long *)(lVar21 + 8) != 0) {
              printk(&DAT_00105266,"hvdcp20_hal_charger_enable_chip",1,0);
              charger_dev_enable_chip(*(undefined8 *)(lVar21 + 8),0);
              lVar25 = *(long *)(lVar21 + 8);
            }
            printk(&DAT_001055e2,"hvdcp20_hal_charger_enable_chip",1,0,lVar25 != 0);
          }
          goto LAB_00101bdc;
        }
        if (param_1 == 0) {
          bVar5 = true;
        }
        else {
          uVar19 = power_supply_get_by_name("mtk-master-charger");
          if (uVar19 == 0) {
            puVar18 = &DAT_00105c1a;
LAB_00102614:
            printk(puVar18,"hvdcp20_hal_get_bypass_energy");
          }
          else {
            puVar18 = &DAT_00105c1a;
            if (0xfffffffffffff000 < uVar19) goto LAB_00102614;
            uVar19 = power_supply_get_drvdata(uVar19);
            if (uVar19 == 0) {
              puVar18 = &DAT_001063e3;
              goto LAB_00102614;
            }
            puVar18 = &DAT_001063e3;
            if (0xfffffffffffff000 < uVar19) goto LAB_00102614;
            iVar10 = *(int *)(uVar19 + 0x10);
            printk(&DAT_001057b0,"hvdcp20_hal_get_bypass_energy",iVar10);
            if ((iVar10 == 0x32) || (iVar10 == 0x1e)) {
              iVar12 = *(int *)(lVar25 + 0x134) * iVar10;
              if (*(int *)(lVar25 + 0x144) == 4) {
                iVar10 = (*(int *)(lVar25 + 0x13c) * iVar10) / 100;
                *(int *)(lVar25 + 0x134) = iVar12 / 100;
                *(int *)(lVar25 + 0x13c) = iVar10;
                if (iVar10 + iVar12 / 100 < 0x1312d0) {
                  *(undefined4 *)(lVar25 + 0x134) = 0x98968;
                  *(undefined4 *)(lVar25 + 0x13c) = 0x98968;
                }
              }
              else {
                iVar10 = iVar12 / 100;
                if (iVar12 < 0x77359a4) {
                  iVar10 = 0x1312d0;
                }
                *(int *)(lVar25 + 0x134) = iVar10;
              }
            }
          }
          local_6c[0] = '\0';
          charger_dev_is_chip_enabled(*(undefined8 *)(*plVar1 + 8),local_6c);
          bVar5 = local_6c[0] != '\0';
        }
        if (0 < hvdcp20_dbg_level) {
          printk(&DAT_001057f2,1,bVar5,*(undefined4 *)(lVar25 + 0x144));
        }
        iVar10 = *(int *)(lVar25 + 0x144);
        if (iVar10 == 6) {
          if (param_1 != 0) {
            if (*(long *)*plVar1 != 0) {
              charger_dev_enable_termination(*(long *)*plVar1,1);
            }
            printk(&DAT_00105245,"hvdcp20_hal_enable_termination",0,1);
            goto LAB_00102268;
          }
        }
        else {
          if (iVar10 == 5) {
            if (bVar5 == false) {
              if (param_1 != 0) {
                lVar26 = *plVar1;
                lVar21 = 0;
                if (*(long *)(lVar26 + 8) != 0) {
                  printk(&DAT_00105266,"hvdcp20_hal_charger_enable_chip",1,1);
                  charger_dev_enable_chip(*(undefined8 *)(lVar26 + 8),1);
                  lVar21 = *(long *)(lVar26 + 8);
                }
                printk(&DAT_001055e2,"hvdcp20_hal_charger_enable_chip",1,1,lVar21 != 0);
                goto LAB_00102564;
              }
            }
            else if (param_1 != 0) {
LAB_00102564:
              if (*(long *)(*plVar1 + 8) != 0) {
                charger_dev_enable(*(long *)(*plVar1 + 8),1);
              }
              uVar15 = 1;
              pcVar20 = "hvdcp20_hal_enable_charger";
LAB_00102594:
              printk(&DAT_00105245,pcVar20,1,uVar15);
              uVar15 = *(undefined4 *)(lVar25 + 0x100);
              if (*(long *)*plVar1 != 0) {
                charger_dev_set_eoc_current(*(long *)*plVar1,uVar15);
              }
              printk(&DAT_00105245,"hvdcp20_hal_set_eoc_current",0,uVar15);
              if (*(long *)*plVar1 != 0) {
                charger_dev_enable_termination(*(long *)*plVar1,0);
              }
              printk(&DAT_00105245,"hvdcp20_hal_enable_termination",0,0);
            }
          }
          else {
            if (iVar10 != 4) {
              if (0 < hvdcp20_dbg_level) {
                printk(&DAT_00105fc4,"hvdcp20_dcs_set_charger");
              }
              goto LAB_00101bdc;
            }
            if (bVar5 == false) {
              if (param_1 != 0) {
                lVar26 = *plVar1;
                lVar21 = 0;
                if (*(long *)(lVar26 + 8) != 0) {
                  printk(&DAT_00105266,"hvdcp20_hal_charger_enable_chip",1,1);
                  charger_dev_enable_chip(*(undefined8 *)(lVar26 + 8),1);
                  lVar21 = *(long *)(lVar26 + 8);
                }
                printk(&DAT_001055e2,"hvdcp20_hal_charger_enable_chip",1,1,lVar21 != 0);
                goto LAB_00101dc8;
              }
            }
            else if (param_1 != 0) {
LAB_00101dc8:
              if (*(long *)(*plVar1 + 8) != 0) {
                charger_dev_enable(*(long *)(*plVar1 + 8),1);
              }
              printk(&DAT_00105245,"hvdcp20_hal_enable_charger",1,1);
              uVar15 = *(undefined4 *)(lVar25 + 0x138);
              if (*(long *)(*plVar1 + 8) != 0) {
                charger_dev_set_input_current(*(long *)(*plVar1 + 8),uVar15);
              }
              printk(&DAT_00105245,"hvdcp20_hal_set_input_current",1,uVar15);
              uVar15 = *(undefined4 *)(lVar25 + 0x13c);
              if (*(long *)(*plVar1 + 8) != 0) {
                charger_dev_set_charging_current(*(long *)(*plVar1 + 8),uVar15);
              }
              pcVar20 = "hvdcp20_hal_set_charging_current";
              goto LAB_00102594;
            }
          }
          hvdcp20_hal_safety_check(param_1,*(undefined4 *)(lVar25 + 0x100));
          if (param_1 != 0) {
LAB_00102268:
            uVar15 = *(undefined4 *)(lVar25 + 0x134);
            if (*(long *)*plVar1 != 0) {
              charger_dev_set_charging_current(*(long *)*plVar1,uVar15);
            }
            printk(&DAT_00105245,"hvdcp20_hal_set_charging_current",0,uVar15);
            uVar15 = *(undefined4 *)(lVar25 + 0x130);
            if (*(long *)*plVar1 != 0) {
              charger_dev_set_input_current(*(long *)*plVar1,uVar15);
            }
            printk(&DAT_00105245,"hvdcp20_hal_set_input_current",0,uVar15);
            if (*(long *)*plVar1 != 0) {
              charger_dev_set_constant_voltage(*(long *)*plVar1,*(undefined4 *)(lVar25 + 0x110));
            }
          }
        }
        if (-1 < hvdcp20_dbg_level) {
          uVar3 = *(undefined4 *)(param_1 + 0x10);
          uVar7 = *(undefined4 *)(lVar25 + 0x144);
          uVar6 = *(undefined4 *)(lVar25 + 0x110);
          uVar16 = *(undefined4 *)(lVar25 + 0x130);
          uVar15 = *(undefined4 *)(lVar25 + 0x134);
          puVar18 = &DAT_0010616a;
          pcVar20 = "hvdcp20_dcs_set_charger";
          uVar4 = *(undefined4 *)(lVar25 + 0x138);
          iVar10 = *(int *)(lVar25 + 0x13c);
LAB_00102450:
          printk(puVar18,pcVar20,uVar3,uVar7,uVar6,uVar16,uVar15,uVar4,iVar10);
        }
LAB_001023e8:
        if (-1 < hvdcp20_dbg_level) {
          printk(&DAT_001058a7,"__hvdcp20_run",*(undefined4 *)(lVar22 + 0x110),
                 *(undefined4 *)(lVar22 + 0x130),*(undefined4 *)(lVar22 + 0x134),
                 *(undefined4 *)(lVar22 + 0x138),*(undefined4 *)(lVar22 + 0x13c));
          goto joined_r0x00101664;
        }
      }
      else {
        iVar8 = 0;
        uVar17 = 0;
        iVar13 = 0;
        iVar11 = 0;
        iVar9 = 0;
        iVar14 = 2;
joined_r0x00101664:
        if ((-1 < hvdcp20_dbg_level) &&
           (printk(&DAT_00105d1e,"__hvdcp20_run",iVar8 / 1000,*(int *)(lVar22 + 0xc4) / 1000,uVar17,
                   *(undefined4 *)(lVar22 + 0xc0),iVar11 / 1000,*(undefined1 *)(lVar22 + 0xa8)),
           -1 < hvdcp20_dbg_level)) {
          uVar17 = hvdcp20_hal_get_uisoc(param_1);
          uVar2 = *(uint *)(lVar22 + 0x144);
          if (uVar2 < 7) {
            pcVar20 = (&PTR_s_hvdcp20_HW_UNINIT_001066d8)[(int)uVar2];
          }
          else {
            pcVar20 = "hvdcp20_UNKNOWN";
            if (0 < hvdcp20_dbg_level) {
              printk(&DAT_00105825,"hvdcp20_state_to_str",(long)(int)uVar2,"hvdcp20_UNKNOWN");
              pcVar20 = "hvdcp20_UNKNOWN";
            }
          }
          printk(&DAT_0010544f,"__hvdcp20_run",uVar17,pcVar20,iVar9 / 1000,iVar13,iVar14);
        }
      }
      if (iVar14 != 1) break;
      uVar17 = 2;
    }
    else {
      if (uVar2 != 2) {
        if (uVar2 < 2) {
LAB_00102728:
          iVar14 = 0;
        }
        else {
          if (uVar2 != 3) {
            if (0 < hvdcp20_dbg_level) {
              printk(&DAT_00105d58);
            }
            goto LAB_00102728;
          }
LAB_00102754:
          iVar14 = 2;
        }
        goto LAB_00102774;
      }
      hvdcp20_hal_get_uisoc(param_1);
      lVar22 = *(long *)(param_1 + 0xe0);
      iVar8 = hvdcp20_hal_get_uisoc(param_1);
      if (-1 < hvdcp20_dbg_level) {
        uVar17 = *(undefined4 *)(lVar22 + 0xdc);
        uVar15 = *(undefined4 *)(lVar22 + 0xe0);
        uVar16 = hvdcp20_hal_get_charger_type(param_1);
        printk(&DAT_001059cb,"__hvdcp20_check_charger",iVar8,uVar17,uVar15,uVar16);
      }
      iVar13 = hvdcp20_hal_get_charger_type(param_1);
      if ((iVar13 == 5) && (g_huawei_charger_detected == '\0' && *(char *)(lVar22 + 0xa8) == '\0'))
      {
        if (((iVar8 < *(int *)(lVar22 + 0xdc)) && (*(int *)(lVar22 + 200) < *(int *)(lVar22 + 0xcc))
            ) || (*(int *)(lVar22 + 0xe0) <= iVar8)) {
LAB_00101738:
          iVar8 = 0;
          iVar13 = 1;
          goto LAB_00101570;
        }
        local_78 = 0;
        uVar19 = tran_get_by_name("smart_charging");
        if ((uVar19 == 0) || (0xfffffffffffff000 < uVar19)) {
          printk(&DAT_00106524,"hvdcp20_hal_get_bypass_status");
        }
        else {
          tran_dev_get_prop(uVar19,7,&local_78);
          if ((int)local_78 == 1) goto LAB_00101738;
        }
        iVar8 = hvdcp20_reset_ta_vchr(param_1);
        if (iVar8 != 0) goto LAB_0010156c;
        if (*(char *)(lVar22 + 0xa8) != '\0') goto LAB_00101568;
        if (-1 < hvdcp20_dbg_level) {
          printk(&DAT_00105407,"hvdcp20_detect_ta");
        }
        lVar25 = *(long *)(param_1 + 0xe0);
        uVar17 = hvdcp20_hal_get_vbus(param_1);
        *(undefined4 *)(lVar25 + 0xb8) = uVar17;
        mtk_chg_enable_vbus_ovp(0);
        iVar8 = hvdcp20_set_ta_vchr(param_1,*(undefined4 *)(lVar25 + 0xbc));
        if (iVar8 < 0) {
          mtk_chg_enable_vbus_ovp(1);
          if (0 < hvdcp20_dbg_level) {
            printk(&DAT_0010554f,"hvdcp20_detect_ta",iVar8);
          }
          iVar13 = 2;
          goto LAB_00101570;
        }
        *(undefined1 *)(lVar25 + 0x140) = 1;
        mtk_chgstat_pump(pinfo);
        if (-1 < hvdcp20_dbg_level) {
          printk(&DAT_00105f42,"hvdcp20_detect_ta",0);
          if (-1 < hvdcp20_dbg_level) {
            printk(&DAT_0010583c,"__hvdcp20_check_charger",*(undefined4 *)(lVar22 + 0x144));
          }
          goto LAB_001014c0;
        }
        iVar14 = 5;
        uVar17 = 4;
      }
      else {
LAB_00101568:
        iVar8 = 0;
LAB_0010156c:
        iVar13 = 2;
LAB_00101570:
        hvdcp20_reset_ta_vchr(param_1);
        if (-1 < hvdcp20_dbg_level) {
          uVar6 = hvdcp20_hal_get_uisoc(param_1);
          uVar17 = *(undefined4 *)(lVar22 + 0xdc);
          uVar15 = *(undefined4 *)(lVar22 + 0xe0);
          uVar16 = *(undefined4 *)(lVar22 + 0x144);
          uVar7 = hvdcp20_hal_get_charger_type(param_1);
          printk(&DAT_00106451,"__hvdcp20_check_charger",uVar6,uVar17,uVar15,uVar16,uVar7,iVar8,
                 *(undefined1 *)(lVar22 + 0xa8),*(undefined4 *)(lVar22 + 0xcc),
                 g_huawei_charger_detected);
        }
        if (iVar13 != 0) {
          if (iVar13 == 1) {
            iVar14 = 1;
          }
          else {
            if (iVar13 == 2) {
              *(undefined4 *)(lVar23 + 0x144) = 3;
              goto LAB_00102754;
            }
            if ((*(int *)(lVar23 + 0x128) != -1) ||
               ((*(int *)(lVar23 + 300) != -1 && (*(int *)(param_1 + 0x10) == 1)))) {
              iVar14 = 3;
            }
          }
          goto LAB_00102774;
        }
LAB_001014c0:
        iVar14 = 5;
        uVar17 = 4;
      }
    }
    *(undefined4 *)(lVar23 + 0x144) = uVar17;
    uVar24 = 1;
  } while( true );
  if (iVar14 == 7) {
    uVar17 = 2;
  }
  else {
    if (iVar14 != 2) goto LAB_00102774;
    uVar17 = 3;
  }
  *(undefined4 *)(lVar23 + 0x144) = uVar17;
LAB_00102774:
  __pm_relax(*(undefined8 *)(lVar23 + 0x40));
  mutex_unlock(lVar23 + 0x10);
  if (___stack_chk_guard != local_68) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return iVar14;
}

