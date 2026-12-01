// set_jeita_charging_current  entry=001009b8

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void set_jeita_charging_current(long param_1,int *param_2)

{
  int *piVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  undefined *puVar5;
  int iVar6;
  undefined4 uVar7;
  int iVar8;
  undefined8 *in_x18;
  int iVar9;
  int iVar10;
  undefined8 unaff_x30;
  int local_4c;
  long local_48;
  
  *in_x18 = unaff_x30;
  local_48 = ___stack_chk_guard;
  local_4c = -1;
  if ((((param_1 == 0) || (param_2 == (int *)0x0)) || (*(int *)(param_1 + 0x480) == 1)) ||
     (*(char *)(param_1 + 0xb58) == '\0')) goto LAB_00100a10;
  g_ibat_temp_cur = *(int *)(param_1 + 0xa94);
  g_pep_conn = 0;
  iVar4 = charger_current(param_1);
  if (iVar4 != 0) {
    g_ibat_temp_cur = charger_current(param_1);
  }
  printk("g_ibat_temp_cur:%d\n");
  iVar3 = DAT_001036dc;
  iVar6 = DAT_001036d8;
  iVar2 = DAT_001036d4;
  iVar8 = DAT_001036d0;
  iVar4 = DAT_001036c8;
  if (*(int *)(param_1 + 0x47c) == 0xc) {
    iVar10 = param_2[1];
    iVar9 = *param_2;
    g_ibat_temp_cur = iVar10;
  }
  else {
    iVar9 = 0;
    iVar10 = 0;
  }
  switch(*(undefined4 *)(param_1 + 0xb5c)) {
  case 0:
    *param_2 = DAT_001036d8;
    iVar4 = DAT_001036c0;
    param_2[1] = DAT_001036c0;
    if (1 < TRAN_THERMAL_LOG) {
      puVar5 = &DAT_0010508e;
LAB_00100c3c:
      printk(puVar5,iVar6,iVar4);
    }
    break;
  case 1:
    *param_2 = DAT_001036dc;
    iVar4 = DAT_001036c4;
    param_2[1] = DAT_001036c4;
    if (1 < TRAN_THERMAL_LOG) {
      puVar5 = &DAT_001050d1;
      iVar6 = iVar3;
      goto LAB_00100c3c;
    }
    break;
  case 2:
  case 3:
    param_2[1] = DAT_001036c8;
    iVar6 = DAT_001036e0;
    *param_2 = DAT_001036e0;
    if (1 < TRAN_THERMAL_LOG) {
      puVar5 = &DAT_00105293;
      goto LAB_00100c3c;
    }
    break;
  case 4:
    piVar1 = &DAT_001036cc;
    if (g_18w_conn != 0) {
      piVar1 = &g_ibat_temp_cur;
    }
    iVar4 = *piVar1;
    param_2[1] = iVar4;
    iVar6 = DAT_001036e4;
    *param_2 = DAT_001036e4;
    if (1 < TRAN_THERMAL_LOG) {
      puVar5 = &DAT_00104ceb;
      goto LAB_00100c3c;
    }
    break;
  case 5:
    param_2[1] = DAT_001036d0;
    iVar6 = DAT_001036e8;
    *param_2 = DAT_001036e8;
    if (1 < TRAN_THERMAL_LOG) {
      puVar5 = &DAT_001048bc;
      iVar4 = iVar8;
      goto LAB_00100c3c;
    }
    break;
  case 6:
    param_2[1] = DAT_001036d4;
    iVar6 = DAT_001036ec;
    *param_2 = DAT_001036ec;
    if (1 < TRAN_THERMAL_LOG) {
      puVar5 = &DAT_001043d6;
      iVar4 = iVar2;
      goto LAB_00100c3c;
    }
    break;
  default:
    if (1 < TRAN_THERMAL_LOG) {
      puVar5 = &DAT_001042e0;
      iVar4 = param_2[1];
      iVar6 = *param_2;
      goto LAB_00100c3c;
    }
  }
  iVar4 = *(int *)(param_1 + 0x47c);
  if (iVar4 == 4) {
    if ((*(int *)(param_1 + 0x480) == 2) && (*(int *)(param_1 + 0x468) != 3)) {
      iVar8 = param_2[1];
      iVar4 = *(int *)(param_1 + 0xaa0);
      if (*param_2 <= *(int *)(param_1 + 0xaa0)) {
        iVar4 = *param_2;
      }
      *param_2 = iVar4;
      iVar4 = *(int *)(param_1 + 0xaa0);
      goto LAB_00100cf4;
    }
  }
  else if (iVar4 == 6) {
    iVar8 = param_2[1];
    iVar4 = *(int *)(param_1 + 0xa9c);
    if (*param_2 <= *(int *)(param_1 + 0xa9c)) {
      iVar4 = *param_2;
    }
    *param_2 = iVar4;
    iVar4 = *(int *)(param_1 + 0xa9c);
LAB_00100cf4:
    if (iVar8 <= iVar4) {
      iVar4 = iVar8;
    }
    param_2[1] = iVar4;
  }
  else if (iVar4 == 0xc) {
    iVar8 = param_2[1];
    iVar4 = iVar8;
    if (iVar10 <= iVar8) {
      iVar4 = iVar10;
    }
    if (iVar8 <= iVar10) {
      iVar8 = iVar10;
    }
    if (*(int *)(param_1 + 0xb5c) != 4) {
      iVar8 = iVar4;
    }
    iVar4 = *param_2;
    if (iVar9 <= *param_2) {
      iVar4 = iVar9;
    }
    *param_2 = iVar4;
    param_2[1] = iVar8;
    if (0 < TRAN_THERMAL_LOG) {
      printk(&DAT_00104c45,"set_jeita_charging_current");
    }
  }
  g_max_temp_delta = g_ibat_temp_cur - param_2[1];
  if ((((boot_mode & 0xfffffffe) != 8) && (*(int *)(param_1 + 0xb5c) != 6)) &&
     (1 < *(int *)(param_1 + 0xb5c))) {
    change_current_by_temp(param_1,&local_4c);
  }
  if (((*(long *)(param_1 + 0xa28) != 0) && (*(int *)(param_1 + 0x47c) == 5)) &&
     (*(char *)(param_1 + 0xb58) != '\0')) {
    switch(*(undefined4 *)(param_1 + 0xb5c)) {
    case 1:
      uVar7 = DAT_001036f0;
      break;
    case 2:
    case 3:
      uVar7 = DAT_001036f4;
      break;
    case 4:
      uVar7 = DAT_001036fc;
      break;
    case 5:
      uVar7 = DAT_00103700;
      break;
    case 6:
      uVar7 = DAT_00103704;
      break;
    default:
      uVar7 = 4200000;
    }
    *(undefined4 *)(*(long *)(param_1 + 0xa28) + 0x3c) = uVar7;
  }
  if (memtest_input_current != 0) {
    iVar4 = memtest_input_current * 1000;
    *param_2 = iVar4;
    param_2[1] = iVar4;
    if (1 < TRAN_THERMAL_LOG) {
      printk(&DAT_001048fb,iVar4,iVar4);
    }
  }
  if (local_4c != -1) {
    iVar4 = local_4c;
    if (param_2[1] <= local_4c) {
      iVar4 = param_2[1];
    }
    param_2[1] = iVar4;
  }
  set_charger_current(param_1);
  if (1 < TRAN_THERMAL_LOG) {
    printk(&DAT_00104fa7,param_2[1]);
  }
LAB_00100a10:
  if (___stack_chk_guard != local_48) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}

