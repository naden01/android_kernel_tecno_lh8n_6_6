// set_charger_current  entry=00101320

void set_charger_current(long param_1,int param_2)

{
  uint uVar1;
  int iVar2;
  undefined8 *in_x18;
  long lVar3;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  lVar3 = *(long *)(param_1 + 0xb88);
  if ((((((lVar3 == 0) || (iVar2 = chg_alg_is_algo_ready(lVar3), 1 < iVar2 - 5U)) &&
        ((lVar3 = *(long *)(param_1 + 0xb90), lVar3 == 0 ||
         (iVar2 = chg_alg_is_algo_ready(lVar3), 1 < iVar2 - 5U)))) &&
       ((lVar3 = *(long *)(param_1 + 0xb98), lVar3 == 0 ||
        (iVar2 = chg_alg_is_algo_ready(lVar3), 1 < iVar2 - 5U)))) &&
      ((lVar3 = *(long *)(param_1 + 0xba0), lVar3 == 0 ||
       (iVar2 = chg_alg_is_algo_ready(lVar3), 1 < iVar2 - 5U)))) &&
     (((((lVar3 = *(long *)(param_1 + 0xba8), lVar3 == 0 ||
         (iVar2 = chg_alg_is_algo_ready(lVar3), 1 < iVar2 - 5U)) &&
        ((lVar3 = *(long *)(param_1 + 0xbb0), lVar3 == 0 ||
         (iVar2 = chg_alg_is_algo_ready(lVar3), 1 < iVar2 - 5U)))) &&
       ((lVar3 = *(long *)(param_1 + 3000), lVar3 == 0 ||
        (iVar2 = chg_alg_is_algo_ready(lVar3), 1 < iVar2 - 5U)))) &&
      (((lVar3 = *(long *)(param_1 + 0xbc0), lVar3 == 0 ||
        (iVar2 = chg_alg_is_algo_ready(lVar3), 1 < iVar2 - 5U)) &&
       ((lVar3 = *(long *)(param_1 + 0xbc8), lVar3 == 0 ||
        (iVar2 = chg_alg_is_algo_ready(lVar3), 1 < iVar2 - 5U)))))))) {
    lVar3 = *(long *)(param_1 + 0xbd0);
    if (lVar3 == 0) {
      return;
    }
    iVar2 = chg_alg_is_algo_ready(lVar3);
    if (1 < iVar2 - 5U) {
      return;
    }
  }
  if (0 < TRAN_THERMAL_LOG) {
    printk(&DAT_001051c4);
  }
  if (*(int *)(param_1 + 0x15c) == 1) {
    uVar1 = *(int *)(param_1 + 0x160) * param_2;
    chg_alg_set_dcs_pcb_current(lVar3,(ulong)uVar1 / 100,param_2 - uVar1 / 100);
  }
  else {
    chg_alg_set_sc_pcb_current(lVar3,param_2);
  }
  return;
}

