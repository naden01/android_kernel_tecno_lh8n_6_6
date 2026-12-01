// info_get  entry=0010100c

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int info_get(long param_1,long param_2,int *param_3)

{
  code *pcVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  long lVar5;
  long lVar6;
  long lVar7;
  long lVar8;
  long lVar9;
  long lVar10;
  undefined8 uVar11;
  long lVar12;
  undefined *puVar13;
  ulong uVar14;
  int *piVar15;
  undefined8 *in_x18;
  long lVar16;
  undefined8 unaff_x30;
  undefined4 local_1a8;
  int local_1a4;
  undefined8 local_1a0;
  ulong local_198;
  undefined8 local_190;
  int local_184;
  ulong local_180 [17];
  int aiStack_f8 [34];
  long local_70;
  
  *in_x18 = unaff_x30;
  local_70 = ___stack_chk_guard;
  local_198 = 0;
  lVar5 = get_chg_alg_by_name(&DAT_00102ff2);
  lVar6 = get_chg_alg_by_name(&DAT_00103075);
  lVar7 = power_supply_get_by_name("mtk-gauge");
  if (lVar7 == 0) {
    puVar13 = &DAT_001031f4;
LAB_0010116c:
    printk(puVar13,"tran_get_mtk_battery");
    lVar7 = 0;
  }
  else {
    lVar7 = power_supply_get_drvdata();
    if (lVar7 == 0) {
      puVar13 = &DAT_0010374b;
      goto LAB_0010116c;
    }
    lVar7 = *(long *)(lVar7 + 0xf0);
  }
  lVar8 = tran_get_by_name("tran_batt");
  local_1a0 = 0;
  lVar9 = tran_get_by_name("temp_forecast");
  lVar10 = tran_get_by_name("ambient_detect");
  uVar11 = tran_get_by_name("tran_ntc");
  local_1a8 = 0;
  local_1a4 = -1;
  iVar2 = tran_test_check_psy(param_1);
  if (iVar2 != 0) {
    printk(&DAT_00103882,iVar2);
    goto LAB_001017e0;
  }
  if (lVar5 == 0) {
    lVar16 = 0;
  }
  else {
    lVar16 = *(long *)(lVar5 + 0x6b8);
  }
  lVar12 = power_supply_get_drvdata(*(undefined8 *)(param_1 + 0x80));
  switch(*(undefined4 *)(param_2 + 0x20)) {
  case 0:
    iVar2 = power_supply_get_property(*(undefined8 *)(param_1 + 0x80),0xc,&local_198);
    if (iVar2 < 0) {
      puVar13 = &DAT_0010314a;
LAB_001015dc:
      printk(puVar13,iVar2);
    }
    goto LAB_001015e4;
  case 1:
    if (((lVar16 == 0) || (*(long *)(lVar16 + 0x18) == 0)) ||
       ((lVar5 = get_chg_alg_by_name(&DAT_00102ff2), lVar5 == 0 ||
        (iVar2 = chg_alg_is_algo_running(), iVar2 == 0)))) goto code_r0x00101134;
    iVar2 = 0;
    iVar4 = *(int *)(*(long *)(lVar16 + 0x18) + 0x3d8);
    break;
  case 2:
    if ((((lVar5 != 0) && (lVar5 = get_chg_alg_by_name(&DAT_00102ff2), lVar5 != 0)) &&
        (iVar2 = chg_alg_is_algo_running(), iVar2 != 0)) && (*(long *)(param_1 + 0x90) != 0)) {
      iVar2 = charger_dev_get_adc(*(long *)(param_1 + 0x90),2,&local_1a4,&local_1a4);
      if (iVar2 < 0) {
        puVar13 = &DAT_001032ca;
        goto LAB_00101a60;
      }
      goto LAB_00101760;
    }
LAB_001019e0:
    iVar2 = 0;
    iVar4 = local_1a4;
    break;
  case 3:
    local_1a4 = get_battery_voltage(lVar12);
    iVar4 = local_1a4;
    goto LAB_00101704;
  case 4:
    iVar2 = power_supply_get_property(*(undefined8 *)(param_1 + 0x88),0x11,&local_198);
    if (iVar2 < 0) {
      puVar13 = &DAT_001038f1;
      goto LAB_001015dc;
    }
    goto LAB_001015e4;
  case 5:
    if (((lVar16 == 0) || (*(long *)(lVar16 + 0x18) == 0)) ||
       ((lVar5 = get_chg_alg_by_name(&DAT_00102ff2), lVar5 == 0 ||
        (iVar2 = chg_alg_is_algo_running(), iVar2 == 0)))) goto code_r0x00101134;
    iVar2 = 0;
    iVar4 = *(int *)(*(long *)(lVar16 + 0x18) + 0x198);
    break;
  case 6:
    if (((lVar16 == 0) || (*(long *)(lVar16 + 0x18) == 0)) ||
       ((lVar5 = get_chg_alg_by_name(&DAT_00102ff2), lVar5 == 0 ||
        (iVar2 = chg_alg_is_algo_running(), iVar2 == 0)))) goto code_r0x00101134;
    iVar2 = 0;
    iVar4 = *(int *)(*(long *)(lVar16 + 0x18) + 0x19c);
    break;
  case 7:
    if ((((lVar16 == 0) || (*(long *)(lVar16 + 0x18) == 0)) ||
        (lVar5 = get_chg_alg_by_name(&DAT_00102ff2), lVar5 == 0)) ||
       (iVar2 = chg_alg_is_algo_running(), iVar2 == 0)) goto code_r0x00101134;
    iVar2 = 0;
    iVar4 = *(int *)(*(long *)(lVar16 + 0x18) + 0x1a0);
    break;
  case 8:
    if (((lVar16 == 0) || (*(long *)(lVar16 + 0x18) == 0)) ||
       ((lVar5 = get_chg_alg_by_name(&DAT_00102ff2), lVar5 == 0 ||
        (iVar2 = chg_alg_is_algo_running(), iVar2 == 0)))) goto code_r0x00101134;
    iVar2 = 0;
    iVar4 = *(int *)(*(long *)(lVar16 + 0x18) + 0x1a4);
    break;
  case 9:
    iVar2 = power_supply_get_property(*(undefined8 *)(param_1 + 0x88),0x33,&local_198);
    if (iVar2 < 0) {
      puVar13 = &DAT_00103312;
      goto LAB_001015dc;
    }
    goto LAB_001015e4;
  case 10:
    iVar4 = thermal_get_ap_ntc_temp();
    goto LAB_00101700;
  default:
    goto code_r0x00101134;
  case 0xd:
    iVar2 = tran_dev_get_prop(uVar11,0x28,&local_1a0);
    if (iVar2 < 0) {
      printk(&DAT_00103365,iVar2);
      iVar4 = 0xfa;
      break;
    }
    goto LAB_001017d4;
  case 0xe:
    if (((lVar5 != 0) && (lVar6 = get_chg_alg_by_name(&DAT_00102ff2), lVar6 != 0)) &&
       (iVar2 = chg_alg_is_algo_running(), iVar2 != 0)) {
      iVar2 = chg_alg_get_prop(lVar5,8,&local_1a4);
      if (iVar2 < 0) {
        puVar13 = &DAT_00103577;
        goto LAB_00101a60;
      }
      goto LAB_00101760;
    }
    goto code_r0x00101134;
  case 0xf:
    uVar11 = 0x20;
    goto LAB_001017cc;
  case 0x10:
    uVar11 = 0x1a;
    lVar9 = lVar10;
LAB_001017cc:
    tran_dev_get_prop(lVar9,uVar11,&local_1a0);
    iVar2 = 0;
LAB_001017d4:
    iVar4 = (int)local_1a0;
    break;
  case 0x11:
    iVar4 = thermal_get_4g_md_pa_ntc_temp();
    iVar3 = thermal_get_5g_md_pa_ntc_temp();
    iVar2 = 0;
    if (iVar4 <= iVar3) {
      iVar4 = iVar3;
    }
    break;
  case 0x12:
    tran_get_chg_type(param_1,lVar12,param_3);
    iVar2 = 0;
    goto LAB_001017e0;
  case 0x13:
    iVar2 = power_supply_get_property(*(undefined8 *)(param_1 + 0x88),0,&local_198);
    if (iVar2 < 0) {
      puVar13 = &DAT_00103972;
      goto LAB_001015dc;
    }
    goto LAB_001015e4;
  case 0x14:
    iVar4 = get_uisoc(lVar12);
LAB_00101700:
LAB_00101704:
    iVar2 = 0;
    *param_3 = iVar4;
    goto LAB_001017e0;
  case 0x15:
    if ((((lVar16 == 0) || (*(long *)(lVar16 + 0x18) == 0)) ||
        (lVar5 = get_chg_alg_by_name(&DAT_00102ff2), lVar5 == 0)) ||
       (iVar2 = chg_alg_is_algo_running(), iVar2 == 0)) goto code_r0x00101134;
    iVar2 = 0;
    iVar4 = *(int *)(*(long *)(lVar16 + 0x18) + 0x29c);
    break;
  case 0x17:
    iVar2 = charger_dev_get_constant_voltage(*(undefined8 *)(param_1 + 0x98),&local_1a4);
    if (iVar2 < 0) {
      puVar13 = &DAT_00103386;
LAB_00101a60:
      printk(puVar13,iVar2);
    }
    goto LAB_00101760;
  case 0x18:
    iVar2 = power_supply_get_property(*(undefined8 *)(param_1 + 8),0x43,&local_198);
    if (iVar2 < 0) {
      puVar13 = &DAT_0010358b;
      goto LAB_001015dc;
    }
LAB_001015e4:
    iVar4 = (int)local_198;
    break;
  case 0x19:
    iVar2 = charger_dev_get_mivr(*(undefined8 *)(param_1 + 0x98),&local_1a4);
    if (iVar2 < 0) {
      puVar13 = &DAT_001033a9;
      goto LAB_00101a60;
    }
    goto LAB_00101760;
  case 0x1a:
    iVar2 = charger_dev_get_input_current(*(undefined8 *)(param_1 + 0x98),&local_1a4);
    if (iVar2 < 0) {
      puVar13 = &DAT_00103272;
      goto LAB_00101a60;
    }
LAB_00101760:
    iVar4 = local_1a4;
    break;
  case 0x1b:
    iVar4 = *(int *)(param_1 + 0xf8);
    iVar2 = 0;
    break;
  case 0x1c:
    iVar4 = *(int *)(param_1 + 0xfc);
    iVar2 = 0;
    break;
  case 0x1d:
    lVar5 = of_find_node_by_name(0,"charger");
    iVar4 = 0x80;
    if (lVar5 != 0) {
      lVar5 = of_find_property(lVar5,"battery_drop_cv_en",0);
      iVar4 = 0xa0;
      if (lVar5 == 0) {
        iVar4 = 0x80;
      }
      printk(&DAT_0010352a,lVar5 != 0);
    }
    iVar2 = 0;
    *param_3 = iVar4;
    goto LAB_001017e0;
  case 0x1e:
    local_184 = 0;
    local_180[0] = 0;
    local_190 = 0;
    power_supply_get_property(*(undefined8 *)(param_1 + 8),0x40,local_180);
    power_supply_get_property(*(undefined8 *)(param_1 + 8),0x3f,&local_190);
    if (((int)local_180[0] == 2) && ((int)local_190 != 4)) {
      lVar5 = 0;
      do {
        lVar6 = *(long *)(lVar12 + 0xb88 + lVar5);
        if (lVar6 != 0) {
          iVar2 = chg_alg_is_algo_running(lVar6);
          if ((iVar2 != 0) && (iVar2 != -0x5f)) {
            iVar2 = chg_alg_get_prop(lVar6,9,&local_184);
            if (iVar2 < 0) {
              *param_3 = 0;
              printk(&DAT_0010370c,iVar2);
              iVar2 = 0;
              goto LAB_001017e0;
            }
            *param_3 = local_184;
            break;
          }
          lVar7 = *(long *)(lVar6 + 0xb8);
          if (lVar7 == 0) {
            lVar7 = *(long *)(lVar6 + 0x48);
          }
          printk(&DAT_0010317d,"tran_get_alg_running_vol",lVar7);
        }
        lVar5 = lVar5 + 8;
      } while (lVar5 != 0x50);
      iVar2 = 0;
      goto LAB_001017e0;
    }
switchD_00101204_default:
    iVar2 = 0;
    *param_3 = 0;
    goto LAB_001017e0;
  case 0x1f:
    power_supply_get_property(*(undefined8 *)(param_1 + 0x88),0x2e,&local_198);
    if ((int)local_198 < 0) {
      *param_3 = 0x32;
      printk(&DAT_001037e6,"info_get",local_198 & 0xffffffff,0);
      iVar2 = 0;
    }
    else {
      iVar2 = 0;
      *param_3 = (int)local_198;
    }
    goto LAB_001017e0;
  case 0x20:
    iVar4 = *(int *)(lVar7 + 0x410);
    iVar2 = 0;
    break;
  case 0x21:
    tran_get_chg_type(param_1,lVar12,&local_1a8);
    switch(local_1a8) {
    case 1:
      iVar2 = 0;
      iVar4 = 2;
      break;
    case 2:
      iVar2 = 0;
      iVar4 = 10;
      break;
    case 3:
      iVar2 = 0;
      iVar4 = 7;
      break;
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
      iVar2 = 0;
      iVar4 = 0x12;
      break;
    case 9:
      if ((lVar6 == 0) || (iVar2 = chg_alg_is_algo_running(), iVar2 == 0)) goto code_r0x00101134;
      uVar11 = get_adapter_by_name("pd_adapter");
      memset(local_180,0,0x10c);
      adapter_dev_get_cap(uVar11,2,local_180);
      uVar14 = local_180[0] >> 8 & 0xff;
      if (9 < uVar14) {
                    /* WARNING: Does not return */
        pcVar1 = (code *)SoftwareBreakpoint(0x5512,0x101a94);
        (*pcVar1)();
      }
      lVar5 = uVar14 + 1;
      piVar15 = aiStack_f8;
      iVar2 = 0;
      do {
        iVar4 = *piVar15;
        if (*piVar15 <= iVar2) {
          iVar4 = iVar2;
        }
        lVar5 = lVar5 + -1;
        piVar15 = piVar15 + 1;
        iVar2 = iVar4;
      } while (lVar5 != 0);
      iVar4 = iVar4 / 1000000;
      iVar2 = 0;
      local_1a4 = iVar4;
      break;
    case 10:
      if (((lVar5 != 0) && (lVar6 = get_chg_alg_by_name(&DAT_00102ff2), lVar6 != 0)) &&
         (iVar2 = chg_alg_is_algo_running(), iVar2 != 0)) {
        uVar11 = 0xf;
LAB_001019d8:
        chg_alg_get_prop(lVar5,uVar11,&local_1a4);
        goto LAB_001019e0;
      }
      goto code_r0x00101134;
    case 0xb:
      if (((lVar5 != 0) && (lVar6 = get_chg_alg_by_name(&DAT_00102ff2), lVar6 != 0)) &&
         (iVar2 = chg_alg_is_algo_running(), iVar2 != 0)) {
        uVar11 = 0xe;
        goto LAB_001019d8;
      }
      goto code_r0x00101134;
    case 0xc:
      iVar2 = 0;
      iVar4 = 6;
      break;
    default:
      goto switchD_00101204_default;
    }
    break;
  case 0x23:
    iVar4 = *(int *)(lVar7 + 0xf6c);
    iVar2 = 0;
    break;
  case 0x24:
    iVar4 = *(int *)(lVar7 + 0xf68);
    iVar2 = 0;
    break;
  case 0x25:
    iVar4 = *(int *)(lVar7 + 0xf60);
    iVar2 = 0;
    break;
  case 0x26:
    iVar4 = *(int *)(lVar7 + 0xf64);
    iVar2 = 0;
    break;
  case 0x27:
    iVar4 = *(int *)(lVar7 + 0xf70);
    iVar2 = 0;
    break;
  case 0x28:
    iVar4 = *(int *)(lVar7 + 0xcd8);
    iVar2 = 0;
    break;
  case 0x29:
    if (lVar8 != 0) {
      uVar11 = 0x25;
LAB_001017c8:
      lVar9 = lVar8;
      goto LAB_001017cc;
    }
    goto code_r0x00101134;
  case 0x2a:
    iVar4 = *(int *)(lVar7 + 0xa1c);
    iVar2 = 0;
    break;
  case 0x2b:
    iVar2 = 0;
    iVar4 = *(int *)(lVar7 + 0xcc0) / 10;
    break;
  case 0x2c:
    iVar2 = 0;
    iVar4 = (*(int *)(lVar7 + 0xf68) * *(int *)(lVar7 + 0xcc0)) / 100000;
    break;
  case 0x2d:
    if (lVar8 != 0) {
      uVar11 = 0x24;
      goto LAB_001017c8;
    }
code_r0x00101134:
    iVar2 = 0;
    iVar4 = -1;
    break;
  case 0x2e:
    iVar4 = *(int *)(param_1 + 0x100);
    iVar2 = 0;
    break;
  case 0x2f:
    iVar2 = 0;
    iVar4 = tran_fix_chg_type;
    break;
  case 0x30:
    iVar2 = 0;
    iVar4 = tran_stop_charging;
    break;
  case 0x31:
    iVar2 = 0;
    iVar4 = tran_quick_chg_back;
  }
  *param_3 = iVar4;
LAB_001017e0:
  if (___stack_chk_guard != local_70) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return iVar2;
}

