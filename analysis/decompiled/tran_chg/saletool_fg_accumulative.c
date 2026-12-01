// saletool_fg_accumulative  entry=001032dc

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void saletool_fg_accumulative(int param_1)

{
  int iVar1;
  uint uVar2;
  ulong uVar3;
  undefined8 *in_x18;
  undefined8 unaff_x30;
  char local_50 [24];
  long local_38;
  
  *in_x18 = unaff_x30;
  local_38 = ___stack_chk_guard;
  local_50[0x10] = '\0';
  local_50[0x11] = '\0';
  local_50[0x12] = '\0';
  local_50[0x13] = '\0';
  local_50[0] = '\0';
  local_50[1] = '\0';
  local_50[2] = '\0';
  local_50[3] = '\0';
  local_50[4] = '\0';
  local_50[5] = '\0';
  local_50[6] = '\0';
  local_50[7] = '\0';
  local_50[8] = '\0';
  local_50[9] = '\0';
  local_50[10] = '\0';
  local_50[0xb] = '\0';
  local_50[0xc] = '\0';
  local_50[0xd] = '\0';
  local_50[0xe] = '\0';
  local_50[0xf] = '\0';
  if (1 < TRAN_SALE_LOG) {
    printk(&DAT_00104ea7,param_1);
  }
  if (g_tran_addtion_time == 0x7fffffff) {
    g_tran_addtion_time = 0x7ffffffe;
  }
  uVar2 = sprintf(local_50,"fg_addition%d",g_tran_addtion_time);
  uVar3 = (ulong)uVar2;
  iVar1 = g_tran_last_fg - param_1;
  if (0 < iVar1) {
    g_tran_test_total_fg = iVar1 + g_tran_test_total_fg;
    if (1 < TRAN_SALE_LOG) {
      uVar3 = printk(&DAT_001046ab,iVar1,local_50);
      if (1 < TRAN_SALE_LOG) {
        uVar3 = printk(&DAT_0010410a,g_tran_test_total_fg);
      }
    }
  }
  g_tran_last_fg = param_1;
  if (___stack_chk_guard != local_38) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail(uVar3);
  }
  return;
}

