// ff_log_printf  entry=0010e5ec

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void ff_log_printf(int param_1,undefined8 param_2,char *param_3)

{
  long lVar1;
  int iVar2;
  size_t sVar3;
  undefined *puVar4;
  undefined8 *in_x18;
  undefined8 unaff_x30;
  undefined1 auStack_70 [24];
  
  *in_x18 = unaff_x30;
  lVar1 = ___stack_chk_guard;
  iVar2 = sprintf(&ff_log_printf_uevent_env_buf,"FF_LOG=%1d",param_1);
  sVar3 = strlen(&ff_log_printf_uevent_env_buf);
  vsnprintf(&ff_log_printf_uevent_env_buf + sVar3,(long)(0x80 - iVar2),param_3,auStack_70 + 0x18);
  if (((g_tran_fp_datap != 0) && (ff_g_config != 0)) && (*(char *)(ff_g_config + 0x54) != '\0')) {
    kobject_uevent_env(*(undefined8 *)(g_tran_fp_datap + 0x2a0),2,auStack_70 + 0x18);
  }
  if (param_1 - 3U < 3) {
    puVar4 = (&PTR_DAT_00119a08)[(int)(param_1 - 3U)];
  }
  else {
    puVar4 = &DAT_001160bd;
  }
  printk(puVar4,&ff_log_printf_uevent_env_buf + sVar3);
  if (___stack_chk_guard != lVar1) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}

