// tp_transient_report_rate_write  entry=0010450c

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

long tp_transient_report_rate_write(undefined8 param_1,undefined8 param_2,long param_3)

{
  long lVar1;
  uint uVar2;
  int iVar3;
  undefined8 *in_x18;
  code *pcVar4;
  undefined8 unaff_x30;
  char local_40 [4];
  uint local_3c;
  long local_38;
  
  *in_x18 = unaff_x30;
  lVar1 = DAT_001069c0;
  local_38 = ___stack_chk_guard;
  local_3c = 0;
  local_40[0] = '0';
  local_40[1] = '\0';
  if (DAT_001069c0 == 0) {
    printk(&DAT_00108587,"tp_transient_report_rate_write",0x1b);
  }
  else if (param_3 - 1U < 2) {
    iVar3 = _copy_from_user_137(local_40,param_2,1);
    if (iVar3 != 0) {
      printk(&DAT_001084b1,"tp_transient_report_rate_write",0x25);
      param_3 = -1;
      goto LAB_00104698;
    }
    iVar3 = sscanf(local_40,"%d",&local_3c);
    uVar2 = local_3c;
    if (iVar3 == 1) {
      if (local_3c < 2) {
        printk("[tran_touch-INFO]%s %d:tran_transient_report_rate = %d\n",
               "tp_transient_report_rate_write",0x36,local_3c);
        DAT_001067fd = (undefined1)uVar2;
        if (DAT_00106748 == 0xb) {
          printk(&DAT_00107366,"tp_transient_report_rate_write",0x3a);
        }
        else {
          pcVar4 = *(code **)(*(long *)(lVar1 + 0x30) + 0x18);
          __cfi_slowpath(0x9c2ff6c65e783d8c,pcVar4);
          (*pcVar4)(0x6a,uVar2);
        }
        goto LAB_00104698;
      }
      printk(&DAT_00107753,"tp_transient_report_rate_write",0x30,1,local_3c);
    }
    else {
      printk(&DAT_001091d0,"tp_transient_report_rate_write",0x2b,iVar3);
    }
  }
  else {
    printk(&DAT_0010847b,"tp_transient_report_rate_write",0x1f,param_3);
  }
  param_3 = -0x16;
LAB_00104698:
  if (___stack_chk_guard != local_38) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return param_3;
}

