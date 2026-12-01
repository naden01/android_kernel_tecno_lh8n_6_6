// info_set  entry=00100cd4

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined8 info_set(long param_1,long param_2,uint param_3)

{
  code *pcVar1;
  int iVar2;
  undefined8 uVar3;
  long lVar4;
  undefined8 *in_x18;
  ulong uVar5;
  undefined8 unaff_x30;
  ulong local_60;
  long local_58;
  
  *in_x18 = unaff_x30;
  uVar5 = (ulong)param_3;
  local_58 = ___stack_chk_guard;
  uVar3 = ktime_get_real_seconds();
  local_60 = 0;
  tran_test_check_psy(param_1);
  printk(&DAT_00102f97,"info_set",*(undefined4 *)(param_2 + 0x20),uVar5);
  switch(*(undefined4 *)(param_2 + 0x20)) {
  case 0x2e:
    uVar3 = tran_get_by_name("tran_batt");
    tran_dev_get_prop(uVar3,0x25,&local_60);
    if (param_3 == 0xffffffff) {
      iVar2 = *(int *)(param_1 + 0x100) + (int)local_60;
      *(int *)(param_1 + 0x100) = iVar2;
    }
    else if (param_3 == 0) {
      iVar2 = 0;
      *(undefined4 *)(param_1 + 0x100) = 0;
    }
    else {
      iVar2 = *(int *)(param_1 + 0x100);
    }
    printk(&DAT_0010390e,"info_set",iVar2,local_60 & 0xffffffff);
    break;
  case 0x2f:
    tran_fix_chg_type = param_3;
    break;
  case 0x30:
    tran_stop_charging = param_3;
    break;
  case 0x31:
    tran_quick_chg_back = param_3;
    break;
  case 0x32:
    if (0x5a < param_3) {
      printk(&DAT_0010362b,"info_set",uVar5);
      break;
    }
    lVar4 = get_chg_alg_by_name(&DAT_00102ff2);
    uVar3 = 0;
    switch(param_3) {
    case 1:
      break;
    case 2:
      uVar3 = 8;
      break;
    case 3:
      uVar3 = 9;
      break;
    case 4:
      uVar3 = 1;
      break;
    case 5:
      uVar3 = 7;
      break;
    case 6:
      uVar3 = 5;
      break;
    case 7:
      uVar3 = 6;
      break;
    case 8:
      uVar3 = 10;
      break;
    case 9:
      uVar3 = 0xb;
      break;
    default:
      goto switchD_00100d70_default;
    case 0x58:
      if (lVar4 != 0) {
        chg_alg_set_prop(lVar4,0xc,1);
      }
      goto switchD_00100d70_default;
    case 0x59:
      if (lVar4 != 0) {
        chg_alg_set_prop(lVar4,0xc,0);
      }
      goto switchD_00100d70_default;
    }
    if (*(long *)(param_1 + 0x90) != 0) {
      printk(&DAT_0010372c,"tran_irq_test",uVar3);
      charger_dev_notify(*(undefined8 *)(param_1 + 0x90),uVar3);
    }
    break;
  case 0x33:
    if (2 < param_3) {
                    /* WARNING: Does not return */
      pcVar1 = (code *)SoftwareBreakpoint(0x5512,0x101008);
      (*pcVar1)();
    }
    iVar2 = scnprintf((long)run_path + (long)(int)offset,0x1000,"%ld, %s\n",uVar3,
                      (&TRAN_RFC_RUN_PATH)[uVar5]);
    offset = offset + iVar2;
    if (0x9aa < offset >> 2) {
      printk(&DAT_001036d2,"info_set");
      offset = 0;
      memset(run_path,0,10000);
    }
  }
switchD_00100d70_default:
  printk(&DAT_001037ff,"info_set",*(undefined4 *)(param_2 + 0x20),uVar5,tran_stop_charging,
         tran_fix_chg_type,tran_quick_chg_back);
  if (___stack_chk_guard != local_58) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return 0;
}

