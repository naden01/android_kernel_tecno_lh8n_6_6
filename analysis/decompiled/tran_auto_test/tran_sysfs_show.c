// tran_sysfs_show  entry=0010091c

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

long tran_sysfs_show(long param_1,long param_2,undefined8 param_3)

{
  uint uVar1;
  uint uVar2;
  int iVar3;
  long lVar4;
  size_t sVar5;
  char *pcVar6;
  code *pcVar7;
  undefined **ppuVar8;
  undefined8 *in_x18;
  undefined8 unaff_x30;
  uint local_260;
  char acStack_25c [500];
  long local_68;
  
  *in_x18 = unaff_x30;
  local_68 = ___stack_chk_guard;
  local_260 = 0;
  memset(acStack_25c,0,500);
  lVar4 = power_supply_get_drvdata(*(undefined8 *)(param_1 + 0x98));
  if (*(long *)(param_2 + 0x30) != 0) {
    mutex_lock(lVar4 + 0xa8);
    pcVar7 = *(code **)(param_2 + 0x30);
    if (pcVar7 != __typeid__ZTSFiP14tran_auto_testP26tran_test_sysfs_field_infoPiE_global_addr) {
      __cfi_slowpath(0x9cd8c10ab9b86c67,pcVar7);
    }
    (*pcVar7)(lVar4,param_2,&local_260);
    mutex_unlock(lVar4 + 0xa8);
  }
  uVar2 = local_260;
  switch(*(undefined4 *)(param_2 + 0x20)) {
  case 0x12:
    if (0xe < local_260) {
LAB_00100ba8:
                    /* WARNING: Does not return */
      pcVar7 = (code *)SoftwareBreakpoint(0x5512,0x100bac);
      (*pcVar7)();
    }
    ppuVar8 = &TRAN_USB_TYPE_TEXT;
    break;
  case 0x13:
    if (4 < local_260) goto LAB_00100ba8;
    ppuVar8 = &TRAN_CHG_STATUS_TEXT;
    break;
  default:
    iVar3 = scnprintf(param_3,0x1000,&DAT_001034be,local_260);
    goto LAB_00100a50;
  case 0x1b:
  case 0x1c:
    if (0xf < local_260) goto LAB_00100ba8;
    ppuVar8 = &TRAN_CC_STATUS_TEXT;
    break;
  case 0x1d:
    lVar4 = 0;
    do {
      strcat(acStack_25c,s_pid_func___00102bdc + lVar4);
      uVar1 = *(uint *)((long)&tran_func_array + lVar4);
      sVar5 = strlen(acStack_25c);
      pcVar6 = acStack_25c + sVar5;
      if ((uVar1 & uVar2) == 0) {
        acStack_25c[sVar5 + 2] = '\0';
        pcVar6[0] = 'N';
        pcVar6[1] = '\n';
      }
      else {
        acStack_25c[sVar5 + 2] = '\0';
        pcVar6[0] = 'Y';
        pcVar6[1] = '\n';
      }
      lVar4 = lVar4 + 0x38;
    } while (lVar4 != 0x1f8);
    sVar5 = strlen(acStack_25c);
    if ((500 < sVar5) || (500 - sVar5 < 2)) {
                    /* WARNING: Does not return */
      pcVar7 = (code *)SoftwareBreakpoint(1,0x100bd4);
      (*pcVar7)();
    }
    (acStack_25c + sVar5)[0] = '\t';
    (acStack_25c + sVar5)[1] = '\0';
    pcVar6 = acStack_25c;
    goto LAB_00100a40;
  case 0x33:
    iVar3 = scnprintf(param_3,0x1000,&DAT_00103932,run_path);
    printk(&DAT_001039a7);
    memset(run_path,0,10000);
    offset = 0;
    goto LAB_00100a50;
  }
  pcVar6 = ppuVar8[local_260];
LAB_00100a40:
  iVar3 = scnprintf(param_3,0x1000,&DAT_00103932,pcVar6);
LAB_00100a50:
  if (___stack_chk_guard != local_68) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return (long)iVar3;
}

