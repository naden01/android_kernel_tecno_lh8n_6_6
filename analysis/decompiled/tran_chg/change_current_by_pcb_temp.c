// change_current_by_pcb_temp  entry=001014d0

void change_current_by_pcb_temp(long param_1)

{
  uint uVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int *piVar5;
  undefined8 *in_x18;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  uVar1 = thermal_get_ap_ntc_temp();
  if (uVar1 == 0xfffe0fe8) {
    return;
  }
  if (Tpcb_store_ok == 0) {
    if (*(int *)(param_1 + 0x47c) != 0xc) {
      if (monkey_flag == 4) {
        if ((uVar1 - DAT_00103698 == 0 || (int)uVar1 < DAT_00103698) || (DAT_001036a0 < (int)uVar1))
        {
          iVar4 = uVar1 - DAT_001036a0;
          if (iVar4 == 0 || (int)uVar1 < DAT_001036a0) goto LAB_00101664;
          piVar5 = &DAT_0010369c;
          iVar2 = DAT_00103698;
          iVar3 = DAT_001036a0;
LAB_00101648:
          iVar4 = *piVar5 * (iVar3 - iVar2) + piVar5[2] * iVar4;
        }
        else {
          iVar4 = DAT_0010369c * (uVar1 - DAT_00103698);
        }
      }
      else {
        if ((uVar1 - DAT_00103684 == 0 || (int)uVar1 < DAT_00103684) || (DAT_0010368c < (int)uVar1))
        {
          iVar4 = uVar1 - DAT_0010368c;
          if (iVar4 != 0 && DAT_0010368c <= (int)uVar1) {
            piVar5 = &DAT_00103688;
            iVar2 = DAT_00103684;
            iVar3 = DAT_0010368c;
            goto LAB_00101648;
          }
          goto LAB_00101664;
        }
        iVar4 = DAT_00103688 * (uVar1 - DAT_00103684);
      }
      goto LAB_0010165c;
    }
    if ((uVar1 - DAT_001036ac != 0 && DAT_001036ac <= (int)uVar1) && ((int)uVar1 <= DAT_001036b4)) {
      iVar4 = DAT_001036b0 * (uVar1 - DAT_001036ac);
      goto LAB_0010165c;
    }
    iVar4 = uVar1 - DAT_001036b4;
    if (iVar4 != 0 && DAT_001036b4 <= (int)uVar1) {
      piVar5 = &DAT_001036b0;
      iVar2 = DAT_001036ac;
      iVar3 = DAT_001036b4;
      goto LAB_00101648;
    }
  }
  else {
    if ((uVar1 < Tpcb_step_one || uVar1 - Tpcb_step_one == 0) || (Tpcb_step_two < uVar1)) {
      if (uVar1 < Tpcb_step_two || uVar1 - Tpcb_step_two == 0) goto LAB_00101664;
      iVar4 = Tpcb_deal_curr_one * (Tpcb_step_two - Tpcb_step_one) +
              Tpcb_deal_curr_two * (uVar1 - Tpcb_step_two);
    }
    else {
      iVar4 = Tpcb_deal_curr_one * (uVar1 - Tpcb_step_one);
    }
LAB_0010165c:
    if (0 < iVar4) goto LAB_00101668;
  }
LAB_00101664:
  iVar4 = 0;
LAB_00101668:
  if (iVar4 <= g_max_temp_delta) {
    iVar4 = g_max_temp_delta;
  }
  g_max_temp_delta = iVar4;
  if (0 < TRAN_THERMAL_LOG) {
    printk(&DAT_00104077);
  }
  return;
}

