// _tc30_is_algo_ready  entry=00101224

undefined8 _tc30_is_algo_ready(long param_1)

{
  int iVar1;
  int iVar2;
  char *pcVar3;
  undefined8 *in_x18;
  undefined8 uVar4;
  long lVar5;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  lVar5 = *(long *)(param_1 + 0xe0);
  mutex_lock(lVar5 + 0x10);
  __pm_stay_awake(*(undefined8 *)(lVar5 + 0x40));
  if (0 < tc30_dbg_level) {
    if (*(uint *)(lVar5 + 0x144) < 7) {
      pcVar3 = (&PTR_s_tc30_HW_UNINIT_001062f0)[(int)*(uint *)(lVar5 + 0x144)];
    }
    else {
      printk(&DAT_00105568,"tc30_state_to_str");
      pcVar3 = "tc30_UNKNOWN";
    }
    printk(&DAT_00105c62,"_tc30_is_algo_ready",pcVar3);
    if (0 < tc30_dbg_level) {
      printk(&DAT_001056f0,*(undefined4 *)(lVar5 + 0xcc),*(undefined4 *)(lVar5 + 200),
             *(undefined4 *)(lVar5 + 0xe0),*(undefined4 *)(lVar5 + 0xdc),
             *(undefined4 *)(lVar5 + 300));
    }
  }
  iVar1 = *(int *)(lVar5 + 0x144);
  if (iVar1 - 4U < 3) {
    uVar4 = 6;
    goto LAB_001012fc;
  }
  if (iVar1 != 3) {
    if (iVar1 != 2) {
      uVar4 = 0;
      goto LAB_001012fc;
    }
    iVar1 = tc30_hal_get_uisoc(param_1);
    iVar2 = tc30_hal_get_charger_type(param_1);
    if (iVar2 == 5) {
      if ((((iVar1 < *(int *)(lVar5 + 0xdc)) && (*(int *)(lVar5 + 200) < *(int *)(lVar5 + 0xcc))) ||
          (*(int *)(lVar5 + 0xe0) <= iVar1)) ||
         ((*(int *)(param_1 + 0x10) == 1 && (*(int *)(lVar5 + 300) != -1)))) {
        uVar4 = 3;
      }
      else {
        uVar4 = 5;
      }
      goto LAB_001012fc;
    }
  }
  uVar4 = 2;
LAB_001012fc:
  __pm_relax(*(undefined8 *)(lVar5 + 0x40));
  mutex_unlock(lVar5 + 0x10);
  return uVar4;
}

