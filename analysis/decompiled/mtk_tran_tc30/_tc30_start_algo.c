// _tc30_start_algo  entry=001013a4

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int _tc30_start_algo(long param_1)

{
  long *plVar1;
  uint uVar2;
  undefined4 uVar3;
  undefined4 uVar4;
  undefined4 uVar5;
  undefined4 uVar6;
  bool bVar7;
  undefined4 uVar8;
  undefined4 uVar9;
  int iVar10;
  int iVar11;
  int iVar12;
  int iVar13;
  int iVar14;
  int iVar15;
  int iVar16;
  undefined4 uVar17;
  undefined4 uVar18;
  undefined *puVar19;
  ulong uVar20;
  char *pcVar21;
  long lVar22;
  undefined8 *in_x18;
  long lVar23;
  long lVar24;
  undefined8 uVar25;
  long lVar26;
  ulong uVar27;
  long lVar28;
  undefined8 unaff_x30;
  undefined1 auVar29 [16];
  undefined4 uVar30;
  int local_7c;
  ulong local_78;
  char local_6c [4];
  long local_68;
  
  *in_x18 = unaff_x30;
  local_68 = ___stack_chk_guard;
  lVar24 = *(long *)(param_1 + 0xe0);
  mutex_lock();
  __pm_stay_awake(*(undefined8 *)(lVar24 + 0x40));
  iVar16 = 0;
  uVar25 = 0;
  plVar1 = (long *)(param_1 + 0x6c0);
  do {
    if (1 < tc30_dbg_level) {
      uVar2 = *(uint *)(lVar24 + 0x144);
      if (uVar2 < 7) {
        pcVar21 = (&PTR_s_tc30_HW_UNINIT_001062f0)[(int)uVar2];
      }
      else {
        printk(&DAT_00105568,"tc30_state_to_str",uVar2);
        pcVar21 = "tc30_UNKNOWN";
      }
      printk(&DAT_001059e0,"_tc30_start_algo",uVar2,pcVar21,uVar25);
    }
    uVar2 = *(uint *)(lVar24 + 0x144);
    if (uVar2 - 4 < 3) {
      lVar23 = *(long *)(param_1 + 0xe0);
      if (*(char *)(lVar23 + 0xa8) == '\0') {
        iVar12 = tc30_hal_get_vbat(param_1);
        iVar13 = tc30_hal_get_vbus(param_1);
        iVar14 = tc30_hal_get_ibat(param_1);
        uVar18 = *(undefined4 *)(lVar23 + 0xc0);
        iVar10 = *(int *)(lVar23 + 0xc4);
        iVar15 = tc30_hal_get_vbus(param_1);
        iVar11 = iVar15 - *(int *)(lVar23 + 0xb8);
        iVar16 = -iVar11;
        if (-1 < iVar11) {
          iVar16 = iVar11;
        }
        if (iVar16 < 1000000) {
          if (0 < tc30_dbg_level) {
            printk(&DAT_0010602c,"__tc30_run",iVar15);
          }
          uVar27 = tc30_leave(param_1);
          uVar27 = uVar27 & 0xffffffff;
          *(int *)(lVar23 + 0xb8) = iVar15;
          iVar16 = 1;
          goto joined_r0x0010160c;
        }
        iVar14 = tc30_hal_get_ibat(param_1);
        iVar16 = tc30_hal_get_uisoc(param_1);
        if (((0 < iVar14) && (*(int *)(lVar23 + 0xe0) < iVar16)) &&
           (iVar14 < *(int *)(lVar23 + 0xd8))) {
          uVar27 = tc30_leave(param_1);
          uVar27 = uVar27 & 0xffffffff;
          if (tc30_dbg_level < 1) {
            iVar16 = 7;
          }
          else {
            printk(&DAT_00105a80,"__tc30_run",iVar16,*(undefined4 *)(lVar23 + 0xe0));
            iVar16 = 7;
          }
          goto joined_r0x0010160c;
        }
        iVar11 = *(int *)(lVar23 + 0xbc);
        iVar13 = iVar13 - iVar11;
        iVar16 = -iVar13;
        if (-1 < iVar13) {
          iVar16 = iVar13;
        }
        *(int *)(lVar23 + 0xc4) = iVar11;
        if (iVar16 < 1000000) {
          tc30_hal_set_mivr(param_1,iVar11,iVar11 + -800000);
          uVar27 = 0;
LAB_00101748:
          iVar16 = 0;
        }
        else {
          auVar29 = tc30_set_ta_vchr(param_1);
          uVar27 = auVar29._0_8_ & 0xffffffff;
          if (auVar29._0_4_ == 0) {
            tc30_hal_set_mivr(param_1,auVar29._8_8_,*(int *)(lVar23 + 0xc4) + -800000);
            goto LAB_00101748;
          }
          tc30_leave(param_1);
          iVar16 = 2;
        }
        if (*(int *)(param_1 + 0x10) != 1) {
          local_7c = -1;
          local_78 = CONCAT44(local_78._4_4_,0xffffffff);
          lVar26 = *(long *)(param_1 + 0xe0);
          if ((*(int *)(lVar26 + 0x120) == 0) || (*(int *)(lVar26 + 0x128) == 0)) {
            printk(&DAT_00105d42);
          }
          else {
            mutex_lock(lVar26 + 0x78);
            iVar11 = *(int *)(lVar26 + 0x128);
            iVar13 = *(int *)(lVar26 + 0xf0);
            if (iVar11 == -1) {
LAB_001018f4:
              *(int *)(lVar26 + 0x134) = iVar13;
            }
            else {
              if (iVar11 < iVar13) {
                *(int *)(lVar26 + 0x134) = iVar11;
              }
              if (param_1 != 0) {
                if (*(long *)*plVar1 != 0) {
                  charger_dev_get_min_charging_current(*(long *)*plVar1,&local_78);
                }
                printk(&DAT_00104faf,"tc30_hal_get_min_charging_current",0,local_78 & 0xffffffff);
                iVar11 = *(int *)(lVar26 + 0x128);
              }
              if (iVar11 < (int)local_78) {
                iVar13 = 0;
                goto LAB_001018f4;
              }
            }
            iVar11 = *(int *)(lVar26 + 0x120);
            iVar13 = *(int *)(lVar26 + 0xec);
            if ((iVar11 == -1) || (iVar13 <= iVar11)) {
LAB_00101928:
              *(int *)(lVar26 + 0x130) = iVar13;
            }
            else {
              *(int *)(lVar26 + 0x130) = iVar11;
              if (param_1 != 0) {
                if (*(long *)*plVar1 != 0) {
                  charger_dev_get_min_input_current(*(long *)*plVar1,&local_7c);
                }
                printk(&DAT_00104faf,"tc30_hal_get_min_input_current",0,local_7c);
                iVar11 = *(int *)(lVar26 + 0x120);
              }
              if (iVar11 < local_7c) {
                iVar13 = 0;
                goto LAB_00101928;
              }
            }
            mutex_unlock(lVar26 + 0x78);
            if ((*(int *)(lVar26 + 0x130) != 0) && (*(int *)(lVar26 + 0x134) != 0)) {
              if (param_1 == 0) {
                iVar11 = *(int *)(lVar26 + 0x114);
                if (iVar11 != 0) goto LAB_00101954;
LAB_00102384:
                if (param_1 != 0) {
                  uVar30 = charger_dev_enable_6pin_battery_charging(*(undefined8 *)*plVar1,0);
                  printk(&DAT_0010541a,"tc30_hal_vbat_mon_en",0,uVar30);
                  if (*(long *)*plVar1 != 0) {
                    charger_dev_set_constant_voltage
                              (*(long *)*plVar1,*(undefined4 *)(lVar26 + 0x110));
                  }
                }
                if (((*(int *)(lVar26 + 0x118) != 0) && (*(int *)(lVar26 + 0x11c) != 1)) &&
                   (param_1 != 0)) {
                  uVar30 = charger_dev_enable_6pin_battery_charging(*(undefined8 *)*plVar1,1);
                  printk(&DAT_0010541a,"tc30_hal_vbat_mon_en",1,uVar30);
                }
                if (-1 < tc30_dbg_level) {
                  printk(&DAT_00105eba,"tc30_sc_set_charger",*(undefined4 *)(lVar26 + 0x114),
                         *(undefined4 *)(lVar26 + 0x110),*(undefined4 *)(lVar26 + 0x118));
                }
                *(undefined4 *)(lVar26 + 0x114) = *(undefined4 *)(lVar26 + 0x110);
              }
              else {
                uVar20 = power_supply_get_by_name("mtk-master-charger");
                if (uVar20 == 0) {
                  puVar19 = &DAT_00105959;
LAB_001022fc:
                  printk(puVar19,"tc30_hal_get_bypass_energy");
LAB_00102308:
                  iVar13 = *(int *)(lVar26 + 0x134);
                }
                else {
                  puVar19 = &DAT_00105959;
                  if (0xfffffffffffff000 < uVar20) goto LAB_001022fc;
                  uVar20 = power_supply_get_drvdata(uVar20);
                  if (uVar20 == 0) {
                    puVar19 = &DAT_00105ff2;
                    goto LAB_001022fc;
                  }
                  puVar19 = &DAT_00105ff2;
                  if (0xfffffffffffff000 < uVar20) goto LAB_001022fc;
                  iVar11 = *(int *)(uVar20 + 0x10);
                  printk(&DAT_00105f7b,"tc30_hal_get_bypass_energy",iVar11);
                  if ((iVar11 != 0x1e) && (iVar11 != 0x32)) goto LAB_00102308;
                  iVar11 = *(int *)(lVar26 + 0x134) * iVar11;
                  iVar13 = 500000;
                  if (49999999 < iVar11) {
                    iVar13 = iVar11 / 100;
                  }
                  *(int *)(lVar26 + 0x134) = iVar13;
                }
                if (*(long *)*plVar1 != 0) {
                  charger_dev_set_charging_current(*(long *)*plVar1,iVar13);
                }
                printk(&DAT_00104faf,"tc30_hal_set_charging_current",0,iVar13);
                uVar30 = *(undefined4 *)(lVar26 + 0x130);
                if (*(long *)*plVar1 != 0) {
                  charger_dev_set_input_current(*(long *)*plVar1,uVar30);
                }
                printk(&DAT_00104faf,"tc30_hal_set_input_current",0,uVar30);
                iVar11 = *(int *)(lVar26 + 0x114);
                if (iVar11 == 0) goto LAB_00102384;
LAB_00101954:
                if ((iVar11 != *(int *)(lVar26 + 0x110)) || (*(int *)(lVar26 + 0x118) == 0))
                goto LAB_00102384;
                if ((*(int *)(lVar26 + 0x11c) != 1) &&
                   (*(undefined4 *)(lVar26 + 0x11c) = 1, param_1 != 0)) {
                  uVar30 = charger_dev_enable_6pin_battery_charging(*(undefined8 *)*plVar1,1);
                  printk(&DAT_0010541a,"tc30_hal_vbat_mon_en",1,uVar30);
                }
              }
              if (-1 < tc30_dbg_level) {
                uVar3 = *(undefined4 *)(param_1 + 0x10);
                uVar4 = *(undefined4 *)(lVar26 + 0x144);
                uVar5 = *(undefined4 *)(lVar26 + 0x110);
                uVar9 = *(undefined4 *)(lVar26 + 0x130);
                uVar8 = *(undefined4 *)(lVar26 + 0x134);
                uVar30 = *(undefined4 *)(lVar26 + 0x118);
                uVar17 = *(undefined4 *)(lVar26 + 0x11c);
                puVar19 = &DAT_0010584a;
                pcVar21 = "tc30_sc_set_charger";
                uVar6 = (int)local_78;
                iVar11 = local_7c;
                goto LAB_00102430;
              }
              goto LAB_001023b8;
            }
            if (0 < tc30_dbg_level) {
              printk(&DAT_00104f96,*(int *)(lVar26 + 0x130),*(undefined4 *)(lVar26 + 0x134));
            }
          }
          uVar27 = tc30_leave(param_1);
          uVar27 = uVar27 & 0xffffffff;
          iVar16 = 7;
          goto joined_r0x0010160c;
        }
        local_7c = -1;
        local_78 = CONCAT44(local_78._4_4_,0xffffffff);
        lVar26 = *(long *)(param_1 + 0xe0);
        if (((*(int *)(lVar26 + 0x120) == 0) || (*(int *)(lVar26 + 0x128) == 0)) ||
           (*(int *)(lVar26 + 300) == 0)) {
          printk(&DAT_00105d42);
LAB_00101b7c:
          uVar27 = tc30_leave(param_1);
          uVar27 = uVar27 & 0xffffffff;
          iVar16 = 7;
          goto joined_r0x0010160c;
        }
        mutex_lock(lVar26 + 0x78);
        iVar11 = *(int *)(lVar26 + 0x120);
        iVar13 = *(int *)(lVar26 + 0xf4);
        if ((iVar11 == -1) || (iVar13 <= iVar11)) {
LAB_001017b8:
          *(int *)(lVar26 + 0x130) = iVar13;
        }
        else {
          *(int *)(lVar26 + 0x130) = iVar11;
          if (param_1 != 0) {
            if (*(long *)*plVar1 != 0) {
              charger_dev_get_min_input_current(*(long *)*plVar1,&local_7c);
            }
            printk(&DAT_00104faf,"tc30_hal_get_min_input_current",0,local_7c);
            iVar11 = *(int *)(lVar26 + 0x120);
          }
          if (iVar11 < local_7c) {
            iVar13 = 0;
            goto LAB_001017b8;
          }
        }
        iVar11 = *(int *)(lVar26 + 0x128);
        iVar13 = *(int *)(lVar26 + 0xf8);
        if ((iVar11 == -1) || (iVar13 <= iVar11)) {
LAB_001017ec:
          *(int *)(lVar26 + 0x134) = iVar13;
        }
        else {
          *(int *)(lVar26 + 0x134) = iVar11;
          if (param_1 != 0) {
            if (*(long *)*plVar1 != 0) {
              charger_dev_get_min_charging_current(*(long *)*plVar1,&local_78);
            }
            printk(&DAT_00104faf,"tc30_hal_get_min_charging_current",0,local_78 & 0xffffffff);
            iVar11 = *(int *)(lVar26 + 0x128);
          }
          if (iVar11 < (int)local_78) {
            iVar13 = 0;
            goto LAB_001017ec;
          }
        }
        if (*(int *)(lVar26 + 0x144) == 4) {
          *(undefined4 *)(lVar26 + 0x13c) = *(undefined4 *)(lVar26 + 0xfc);
          *(undefined4 *)(lVar26 + 0x138) = *(undefined4 *)(lVar26 + 0x130);
        }
        iVar11 = *(int *)(lVar26 + 300);
        if ((iVar11 != -1) && (iVar11 < *(int *)(lVar26 + 0x13c))) {
          *(int *)(lVar26 + 0x13c) = iVar11;
          if (param_1 != 0) {
            if (*(long *)(*plVar1 + 8) != 0) {
              charger_dev_get_min_charging_current(*(long *)(*plVar1 + 8),&local_78);
            }
            printk(&DAT_00104faf,"tc30_hal_get_min_charging_current",1,local_78 & 0xffffffff);
            iVar11 = *(int *)(lVar26 + 300);
          }
          if (iVar11 < (int)local_78) {
            *(undefined4 *)(lVar26 + 0x13c) = 0;
          }
        }
        mutex_unlock(lVar26 + 0x78);
        if (((*(int *)(lVar26 + 0x130) == 0) || (*(int *)(lVar26 + 0x134) == 0)) ||
           (*(int *)(lVar26 + 0x13c) == 0)) {
          if (0 < tc30_dbg_level) {
            printk(&DAT_00105fd6,*(int *)(lVar26 + 0x130),*(undefined4 *)(lVar26 + 0x134),
                   *(undefined4 *)(lVar26 + 0x13c));
          }
          if (param_1 != 0) {
            if (*(long *)(*plVar1 + 8) != 0) {
              charger_dev_enable(*(long *)(*plVar1 + 8),0);
            }
            printk(&DAT_00104faf,"tc30_hal_enable_charger",1,0);
            lVar22 = *plVar1;
            lVar26 = 0;
            if (*(long *)(lVar22 + 8) != 0) {
              printk(&DAT_00104fd0,"tc30_hal_charger_enable_chip",1,0);
              charger_dev_enable_chip(*(undefined8 *)(lVar22 + 8),0);
              lVar26 = *(long *)(lVar22 + 8);
            }
            printk(&DAT_0010537c,"tc30_hal_charger_enable_chip",1,0,lVar26 != 0);
          }
          goto LAB_00101b7c;
        }
        if (param_1 == 0) {
          bVar7 = true;
        }
        else {
          uVar20 = power_supply_get_by_name("mtk-master-charger");
          if (uVar20 == 0) {
            puVar19 = &DAT_00105959;
LAB_001025f4:
            printk(puVar19,"tc30_hal_get_bypass_energy");
          }
          else {
            puVar19 = &DAT_00105959;
            if (0xfffffffffffff000 < uVar20) goto LAB_001025f4;
            uVar20 = power_supply_get_drvdata(uVar20);
            if (uVar20 == 0) {
              puVar19 = &DAT_00105ff2;
              goto LAB_001025f4;
            }
            puVar19 = &DAT_00105ff2;
            if (0xfffffffffffff000 < uVar20) goto LAB_001025f4;
            iVar11 = *(int *)(uVar20 + 0x10);
            printk(&DAT_00105f7b,"tc30_hal_get_bypass_energy",iVar11);
            if ((iVar11 == 0x32) || (iVar11 == 0x1e)) {
              iVar13 = *(int *)(lVar26 + 0x134) * iVar11;
              if (*(int *)(lVar26 + 0x144) == 4) {
                iVar11 = (*(int *)(lVar26 + 0x13c) * iVar11) / 100;
                *(int *)(lVar26 + 0x134) = iVar13 / 100;
                *(int *)(lVar26 + 0x13c) = iVar11;
                if (iVar11 + iVar13 / 100 < 0x1312d0) {
                  *(undefined4 *)(lVar26 + 0x134) = 0x98968;
                  *(undefined4 *)(lVar26 + 0x13c) = 0x98968;
                }
              }
              else {
                iVar11 = iVar13 / 100;
                if (iVar13 < 0x77359a4) {
                  iVar11 = 0x1312d0;
                }
                *(int *)(lVar26 + 0x134) = iVar11;
              }
            }
          }
          local_6c[0] = '\0';
          charger_dev_is_chip_enabled(*(undefined8 *)(*plVar1 + 8),local_6c);
          bVar7 = local_6c[0] != '\0';
        }
        if (0 < tc30_dbg_level) {
          printk(&DAT_00105554,1,bVar7,*(undefined4 *)(lVar26 + 0x144));
        }
        iVar11 = *(int *)(lVar26 + 0x144);
        if (iVar11 == 6) {
          if (param_1 != 0) {
            if (*(long *)*plVar1 != 0) {
              charger_dev_enable_termination(*(long *)*plVar1,1);
            }
            printk(&DAT_00104faf,"tc30_hal_enable_termination",0,1);
            goto LAB_00102238;
          }
        }
        else {
          if (iVar11 == 5) {
            if (bVar7 == false) {
              if (param_1 != 0) {
                lVar28 = *plVar1;
                lVar22 = 0;
                if (*(long *)(lVar28 + 8) != 0) {
                  printk(&DAT_00104fd0,"tc30_hal_charger_enable_chip",1,1);
                  charger_dev_enable_chip(*(undefined8 *)(lVar28 + 8),1);
                  lVar22 = *(long *)(lVar28 + 8);
                }
                printk(&DAT_0010537c,"tc30_hal_charger_enable_chip",1,1,lVar22 != 0);
                goto LAB_00102544;
              }
            }
            else if (param_1 != 0) {
LAB_00102544:
              if (*(long *)(*plVar1 + 8) != 0) {
                charger_dev_enable(*(long *)(*plVar1 + 8),1);
              }
              uVar30 = 1;
              pcVar21 = "tc30_hal_enable_charger";
LAB_00102574:
              printk(&DAT_00104faf,pcVar21,1,uVar30);
              uVar30 = *(undefined4 *)(lVar26 + 0x100);
              if (*(long *)*plVar1 != 0) {
                charger_dev_set_eoc_current(*(long *)*plVar1,uVar30);
              }
              printk(&DAT_00104faf,"tc30_hal_set_eoc_current",0,uVar30);
              if (*(long *)*plVar1 != 0) {
                charger_dev_enable_termination(*(long *)*plVar1,0);
              }
              printk(&DAT_00104faf,"tc30_hal_enable_termination",0,0);
            }
          }
          else {
            if (iVar11 != 4) {
              if (0 < tc30_dbg_level) {
                printk(&DAT_00105c50,"tc30_dcs_set_charger");
              }
              goto LAB_00101b7c;
            }
            if (bVar7 == false) {
              if (param_1 != 0) {
                lVar28 = *plVar1;
                lVar22 = 0;
                if (*(long *)(lVar28 + 8) != 0) {
                  printk(&DAT_00104fd0,"tc30_hal_charger_enable_chip",1,1);
                  charger_dev_enable_chip(*(undefined8 *)(lVar28 + 8),1);
                  lVar22 = *(long *)(lVar28 + 8);
                }
                printk(&DAT_0010537c,"tc30_hal_charger_enable_chip",1,1,lVar22 != 0);
                goto LAB_00101d68;
              }
            }
            else if (param_1 != 0) {
LAB_00101d68:
              if (*(long *)(*plVar1 + 8) != 0) {
                charger_dev_enable(*(long *)(*plVar1 + 8),1);
              }
              printk(&DAT_00104faf,"tc30_hal_enable_charger",1,1);
              uVar30 = *(undefined4 *)(lVar26 + 0x138);
              if (*(long *)(*plVar1 + 8) != 0) {
                charger_dev_set_input_current(*(long *)(*plVar1 + 8),uVar30);
              }
              printk(&DAT_00104faf,"tc30_hal_set_input_current",1,uVar30);
              uVar30 = *(undefined4 *)(lVar26 + 0x13c);
              if (*(long *)(*plVar1 + 8) != 0) {
                charger_dev_set_charging_current(*(long *)(*plVar1 + 8),uVar30);
              }
              pcVar21 = "tc30_hal_set_charging_current";
              goto LAB_00102574;
            }
          }
          tc30_hal_safety_check(param_1,*(undefined4 *)(lVar26 + 0x100));
          if (param_1 != 0) {
LAB_00102238:
            uVar30 = *(undefined4 *)(lVar26 + 0x134);
            if (*(long *)*plVar1 != 0) {
              charger_dev_set_charging_current(*(long *)*plVar1,uVar30);
            }
            printk(&DAT_00104faf,"tc30_hal_set_charging_current",0,uVar30);
            uVar30 = *(undefined4 *)(lVar26 + 0x130);
            if (*(long *)*plVar1 != 0) {
              charger_dev_set_input_current(*(long *)*plVar1,uVar30);
            }
            printk(&DAT_00104faf,"tc30_hal_set_input_current",0,uVar30);
            if (*(long *)*plVar1 != 0) {
              charger_dev_set_constant_voltage(*(long *)*plVar1,*(undefined4 *)(lVar26 + 0x110));
            }
          }
        }
        if (-1 < tc30_dbg_level) {
          uVar3 = *(undefined4 *)(param_1 + 0x10);
          uVar4 = *(undefined4 *)(lVar26 + 0x144);
          uVar5 = *(undefined4 *)(lVar26 + 0x110);
          uVar9 = *(undefined4 *)(lVar26 + 0x130);
          uVar8 = *(undefined4 *)(lVar26 + 0x134);
          uVar30 = 1;
          puVar19 = &DAT_00105da1;
          pcVar21 = "tc30_dcs_set_charger";
          uVar6 = *(undefined4 *)(lVar26 + 0x138);
          iVar11 = *(int *)(lVar26 + 0x13c);
          uVar17 = (int)local_78;
LAB_00102430:
          printk(puVar19,pcVar21,uVar3,uVar4,uVar5,uVar9,uVar8,uVar6,iVar11,uVar30,uVar17);
        }
LAB_001023b8:
        if (-1 < tc30_dbg_level) {
          printk(&DAT_001055fd,"__tc30_run",*(undefined4 *)(lVar23 + 0x110),
                 *(undefined4 *)(lVar23 + 0x130),*(undefined4 *)(lVar23 + 0x134),
                 *(undefined4 *)(lVar23 + 0x138),*(undefined4 *)(lVar23 + 0x13c));
          goto joined_r0x0010160c;
        }
      }
      else {
        iVar10 = 0;
        uVar18 = 0;
        uVar27 = 0;
        iVar14 = 0;
        iVar12 = 0;
        iVar16 = 2;
joined_r0x0010160c:
        if ((-1 < tc30_dbg_level) &&
           (printk(&DAT_001059f5,"__tc30_run",iVar10 / 1000,*(int *)(lVar23 + 0xc4) / 1000,uVar18,
                   *(undefined4 *)(lVar23 + 0xc0),iVar14 / 1000,*(undefined1 *)(lVar23 + 0xa8)),
           -1 < tc30_dbg_level)) {
          uVar18 = tc30_hal_get_uisoc(param_1);
          uVar2 = *(uint *)(lVar23 + 0x144);
          if (uVar2 < 7) {
            pcVar21 = (&PTR_s_tc30_HW_UNINIT_001062f0)[(int)uVar2];
          }
          else {
            pcVar21 = "tc30_UNKNOWN";
            if (0 < tc30_dbg_level) {
              printk(&DAT_00105568,"tc30_state_to_str",(long)(int)uVar2,"tc30_UNKNOWN");
              pcVar21 = "tc30_UNKNOWN";
            }
          }
          printk(&DAT_00105199,"__tc30_run",uVar18,pcVar21,iVar12 / 1000,uVar27,iVar16);
        }
      }
      if (iVar16 != 1) break;
      uVar18 = 2;
    }
    else {
      if (uVar2 != 2) {
        if (uVar2 < 2) {
LAB_001026ec:
          iVar16 = 0;
        }
        else {
          if (uVar2 != 3) {
            if (0 < tc30_dbg_level) {
              printk(&DAT_0010501f);
            }
            goto LAB_001026ec;
          }
LAB_00102718:
          iVar16 = 2;
        }
        goto LAB_00102738;
      }
      lVar23 = *(long *)(param_1 + 0xe0);
      iVar10 = tc30_hal_get_uisoc(param_1);
      if (-1 < tc30_dbg_level) {
        uVar18 = *(undefined4 *)(lVar23 + 0xdc);
        uVar30 = *(undefined4 *)(lVar23 + 0xe0);
        uVar17 = tc30_hal_get_charger_type(param_1);
        printk(&DAT_001056ce,"__tc30_check_charger",iVar10,uVar18,uVar30,uVar17);
      }
      iVar11 = tc30_hal_get_charger_type(param_1);
      if ((iVar11 == 5) && (*(char *)(lVar23 + 0xa8) == '\0')) {
        if (((iVar10 < *(int *)(lVar23 + 0xdc)) &&
            (*(int *)(lVar23 + 200) < *(int *)(lVar23 + 0xcc))) ||
           (*(int *)(lVar23 + 0xe0) <= iVar10)) {
LAB_001016dc:
          iVar10 = 0;
          iVar11 = 1;
          goto LAB_00101518;
        }
        local_78 = 0;
        uVar27 = tran_get_by_name("smart_charging");
        if ((uVar27 == 0) || (0xfffffffffffff000 < uVar27)) {
          printk(&DAT_00106140,"tc30_hal_get_bypass_status");
        }
        else {
          tran_dev_get_prop(uVar27,7,&local_78);
          if ((int)local_78 == 1) goto LAB_001016dc;
        }
        iVar10 = tc30_reset_ta_vchr(param_1);
        if (iVar10 != 0) goto LAB_00101514;
        if (*(char *)(lVar23 + 0xa8) != '\0') goto LAB_00101510;
        uVar25 = get_mtk_charger();
        if (-1 < tc30_dbg_level) {
          printk(&DAT_0010515f,"tc30_detect_ta");
        }
        lVar26 = *(long *)(param_1 + 0xe0);
        uVar18 = tc30_hal_get_vbus(param_1);
        *(undefined4 *)(lVar26 + 0xb8) = uVar18;
        mtk_chg_enable_vbus_ovp(0);
        iVar10 = tc30_set_ta_vchr(param_1,*(undefined4 *)(lVar26 + 0xbc));
        if (iVar10 < 0) {
          if (param_1 != 0) {
            charger_dev_set_tc30_gpio_enable(*(undefined8 *)*plVar1,0);
          }
          mtk_chg_enable_vbus_ovp(1);
          if (0 < tc30_dbg_level) {
            printk(&DAT_001052cf,"tc30_detect_ta",iVar10);
          }
          goto LAB_00101514;
        }
        *(undefined1 *)(lVar26 + 0x140) = 1;
        mtk_chgstat_pump(uVar25);
        if (-1 < tc30_dbg_level) {
          printk(&DAT_00105bf6,"tc30_detect_ta",0);
          if (-1 < tc30_dbg_level) {
            printk(&DAT_001055a5,"__tc30_check_charger",*(undefined4 *)(lVar23 + 0x144));
          }
          goto LAB_0010147c;
        }
        iVar16 = 5;
        uVar18 = 4;
      }
      else {
LAB_00101510:
        iVar10 = 0;
LAB_00101514:
        iVar11 = 2;
LAB_00101518:
        tc30_reset_ta_vchr(param_1);
        if (-1 < tc30_dbg_level) {
          uVar8 = tc30_hal_get_uisoc(param_1);
          uVar18 = *(undefined4 *)(lVar23 + 0xdc);
          uVar30 = *(undefined4 *)(lVar23 + 0xe0);
          uVar17 = *(undefined4 *)(lVar23 + 0x144);
          uVar9 = tc30_hal_get_charger_type(param_1);
          printk(&DAT_001060b6,"__tc30_check_charger",uVar8,uVar18,uVar30,uVar17,uVar9,iVar10,
                 *(undefined1 *)(lVar23 + 0xa8),*(undefined4 *)(lVar23 + 0xcc));
        }
        if (iVar11 != 0) {
          if (iVar11 == 1) {
            iVar16 = 1;
          }
          else {
            if (iVar11 == 2) {
              *(undefined4 *)(lVar24 + 0x144) = 3;
              goto LAB_00102718;
            }
            if ((*(int *)(lVar24 + 0x128) != -1) ||
               ((*(int *)(lVar24 + 300) != -1 && (*(int *)(param_1 + 0x10) == 1)))) {
              iVar16 = 3;
            }
          }
          goto LAB_00102738;
        }
LAB_0010147c:
        iVar16 = 5;
        uVar18 = 4;
      }
    }
    *(undefined4 *)(lVar24 + 0x144) = uVar18;
    uVar25 = 1;
  } while( true );
  if (iVar16 == 7) {
    uVar18 = 2;
  }
  else {
    if (iVar16 != 2) goto LAB_00102738;
    uVar18 = 3;
  }
  *(undefined4 *)(lVar24 + 0x144) = uVar18;
LAB_00102738:
  __pm_relax(*(undefined8 *)(lVar24 + 0x40));
  mutex_unlock(lVar24 + 0x10);
  if (___stack_chk_guard != local_68) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return iVar16;
}

