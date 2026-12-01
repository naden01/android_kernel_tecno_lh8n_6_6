// charger_current  entry=00100e68

int charger_current(long param_1)

{
  code *pcVar1;
  int iVar2;
  undefined *puVar3;
  ulong uVar4;
  long lVar5;
  uint uVar6;
  undefined8 *in_x18;
  int iVar7;
  long lVar8;
  long lVar9;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  lVar9 = 0;
  iVar7 = 0;
  g_18w_conn = 0;
  do {
    lVar8 = *(long *)(param_1 + 0xb88 + lVar9);
    if ((lVar8 != 0) && (iVar2 = chg_alg_is_algo_running(lVar8), iVar2 != 0)) {
      g_18w_conn = 1;
      if (*(int *)(lVar8 + 0x6cc) == 4) {
        lVar5 = *(long *)(lVar8 + 0xe0);
        uVar6 = 0;
        if (*(byte *)(lVar5 + 0xf4) < 10) {
          uVar6 = (uint)*(byte *)(lVar5 + 0xf4);
        }
        uVar4 = (ulong)uVar6;
        if (9 < uVar6) {
                    /* WARNING: Does not return */
          pcVar1 = (code *)SoftwareBreakpoint(0x5512,0x1010c0);
          (*pcVar1)();
        }
        if (*(int *)(lVar5 + 0x104 + uVar4 * 4) < 9000) {
          iVar7 = *(int *)(lVar5 + uVar4 * 4 + 0x154) * 1000;
        }
        else if (*(int *)(lVar8 + 0x10) == 1) {
          if ((*(int *)(lVar5 + 0x20c) - *(int *)(lVar5 + 200) < 0x112a881) ||
             (*(char *)(param_1 + 0xb20) == '\0')) {
            iVar7 = *(int *)(param_1 + 0xb18);
            iVar2 = *(int *)(lVar5 + uVar4 * 4 + 0x154);
          }
          else {
            iVar2 = *(int *)(lVar5 + uVar4 * 4 + 0x154);
            iVar7 = ((iVar2 * 100) / 0x3c) * 1000;
          }
          uVar6 = (((uint)(iVar2 * 1000 * *(int *)(param_1 + 0x160)) / 100) * 0x78) / 100;
          *(uint *)(lVar5 + 0xb0) = uVar6;
          *(int *)(lVar5 + 0xb4) = (int)((iVar2 * 1000 - uVar6) * 0x78) / 100;
          *(undefined1 *)(lVar5 + 0x224) = 1;
        }
        else {
          iVar7 = (*(int *)(lVar5 + 0x20c) * 0x12) / 100;
        }
        if (*(int *)(param_1 + 0xb18) <= iVar7) {
          iVar7 = *(int *)(param_1 + 0xb18);
        }
        if (0 < TRAN_THERMAL_LOG) {
          printk(&DAT_001051d6,uVar4,*(undefined4 *)(lVar5 + 0x104 + uVar4 * 4),
                 *(undefined4 *)(lVar5 + uVar4 * 4 + 0x154));
          if (0 < TRAN_THERMAL_LOG) {
            puVar3 = &DAT_00104415;
            goto LAB_00101064;
          }
        }
      }
      else {
        iVar7 = *(int *)(param_1 + 0xb18);
        if (0 < TRAN_THERMAL_LOG) {
          puVar3 = &DAT_00104d2a;
LAB_00101064:
          printk(puVar3,iVar7);
        }
      }
    }
    lVar9 = lVar9 + 8;
    if (lVar9 == 0x50) {
      if ((g_18w_conn == 0) && (0 < TRAN_THERMAL_LOG)) {
        printk(&DAT_00104fc8);
      }
      return iVar7;
    }
  } while( true );
}

