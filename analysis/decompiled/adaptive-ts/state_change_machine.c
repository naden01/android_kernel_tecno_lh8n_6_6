// state_change_machine  entry=001005e8

undefined8 state_change_machine(int param_1,uint param_2)

{
  int iVar1;
  int iVar2;
  char *pcVar3;
  undefined8 uVar4;
  char *pcVar5;
  char *pcVar6;
  uint uVar7;
  long lVar8;
  undefined8 *in_x18;
  code *pcVar9;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  if ((param_1 == 0) && (param_2 == 10)) {
    pcVar3 = "[tran_touch]%s %d:%s can\'t change state, current %s\n";
    pcVar5 = "RESUME_TRIGER";
    pcVar6 = "TRAN_ACTIVE_MODE";
    uVar4 = 0x49;
    goto LAB_001008a4;
  }
  if ((param_1 == 1) && (10 < param_2)) {
    if (param_2 - 0xb < 3) {
      pcVar6 = (&PTR_s_TRAN_SUSPEND_MODE_00109c68)[(int)(param_2 - 0xb)];
    }
    else {
      pcVar6 = "unknow";
    }
    pcVar3 = "[tran_touch]%s %d:%s can\'t change state, current %s\n";
    pcVar5 = "SUSPEND_TRIGER";
    uVar4 = 0x4d;
    goto LAB_001008a4;
  }
  pcVar9 = *(code **)(PTR_g_tpd_ops_001069b0 + 0x18);
  if (pcVar9 != __typeid__ZTSFiPjE_global_addr) {
    __cfi_slowpath(0xacf1de79d22706ab,pcVar9);
  }
  iVar1 = (*pcVar9)(0);
  pcVar9 = *(code **)PTR_g_tpd_ops_001069b0;
  if (2 < ((ulong)(pcVar9 + -0x106110) >> 3 | (long)pcVar9 << 0x3d)) {
    __cfi_slowpath(0x2b3a43e29242445,pcVar9);
  }
  iVar2 = (*pcVar9)();
  iVar2 = (uint)(iVar2 != 0) << 1;
  if (iVar1 == 0x7d1) {
    iVar2 = 1;
  }
  printk("[tran_touch]%s %d:func mode: %d, current state: %d \n","state_change_machine",0x5d,iVar2,
         param_2);
  if (iVar2 == 0) {
    if (param_2 == 0xb) {
      lVar8 = 0;
      pcVar5 = "TRAN_SUSPEND_MODE";
    }
    else {
      if (param_2 != 0xd) {
        lVar8 = 1;
        if (param_2 == 0xc) goto LAB_0010083c;
joined_r0x0010075c:
        uVar7 = (uint)lVar8;
        goto joined_r0x0010076c;
      }
      lVar8 = 2;
LAB_00100850:
      pcVar5 = "TRAN_GESTURE_SUSPEND_MODE";
    }
  }
  else if (iVar2 == 2) {
    if (param_2 == 0xb) {
      pcVar5 = "TRAN_SUSPEND_MODE";
      lVar8 = 5;
    }
    else {
      if (param_2 != 0xc) {
        if (param_2 != 0xd) {
          lVar8 = 0;
          goto joined_r0x0010075c;
        }
        lVar8 = 3;
        goto LAB_00100850;
      }
      lVar8 = 4;
LAB_0010083c:
      pcVar5 = "TRAN_PS_SUSPEND_MODE";
    }
  }
  else {
    uVar7 = 1;
joined_r0x0010076c:
    if (iVar1 == 0x7d1) {
      if (param_2 == 0xb) {
        pcVar5 = "TRAN_SUSPEND_MODE";
        lVar8 = 8;
        goto LAB_00100854;
      }
      if (param_2 == 0xc) {
        lVar8 = 6;
        goto LAB_0010083c;
      }
      if (param_2 == 0xd) {
        lVar8 = 7;
        goto LAB_00100850;
      }
    }
    if (iVar2 == 0) {
      if (param_2 != 10) {
        return 0;
      }
      pcVar5 = "TRAN_ACTIVE_MODE";
      lVar8 = 9;
    }
    else if ((uVar7 | param_2 != 10) == 1) {
      if (iVar1 != 0x7d1) {
        return 0;
      }
      if (param_2 != 10) {
        return 0;
      }
      pcVar5 = "TRAN_ACTIVE_MODE";
      lVar8 = 0xb;
    }
    else {
      pcVar5 = "TRAN_ACTIVE_MODE";
      lVar8 = 10;
    }
  }
LAB_00100854:
  DAT_00106748 = (&DAT_00109450)[lVar8 * 4];
  if (DAT_00106748 - 10U < 4) {
    pcVar6 = (&PTR_s_TRAN_ACTIVE_MODE_00109c80)[(int)(DAT_00106748 - 10U)];
  }
  else {
    pcVar6 = "unknow";
  }
  pcVar3 = "[tran_touch-INFO]%s %d:core mode change %s --> %s\n";
  uVar4 = 100;
LAB_001008a4:
  printk(pcVar3,"state_change_machine",uVar4,pcVar5,pcVar6);
  return 0;
}

