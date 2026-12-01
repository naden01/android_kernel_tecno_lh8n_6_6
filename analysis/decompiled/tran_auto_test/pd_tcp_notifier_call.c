// pd_tcp_notifier_call  entry=001007fc

undefined8 pd_tcp_notifier_call(long param_1,long param_2,long param_3)

{
  byte bVar1;
  char cVar2;
  undefined *puVar3;
  uint uVar4;
  undefined8 *in_x18;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  if (param_2 != 0xe) {
    return 1;
  }
  bVar1 = *(byte *)(param_3 + 3);
  if (7 < bVar1) {
    return 1;
  }
  uVar4 = (uint)bVar1;
  if ((1 << (ulong)(uVar4 & 0x1f) & 0xcaU) == 0) {
    if (uVar4 == 0) {
      if (7 < *(byte *)(param_3 + 4)) {
        return 1;
      }
      if ((1 << (ulong)(*(byte *)(param_3 + 4) & 0x1f) & 0xc2U) == 0) {
        return 1;
      }
      printk(&DAT_001036f1,"pd_tcp_notifier_call");
      tcpm_tran_inquire_remote_cc(*(undefined8 *)(param_1 + -8),param_1 + 0x18,param_1 + 0x1c);
      return 1;
    }
    if (bVar1 != 2) {
      return 1;
    }
    cVar2 = *(char *)(param_3 + 4);
  }
  else {
    cVar2 = *(char *)(param_3 + 4);
    if (cVar2 == '\0') {
      printk(&DAT_00103409,"pd_tcp_notifier_call");
      *(undefined8 *)(param_1 + 0x18) = 0;
      return 1;
    }
    if (bVar1 == 1) {
      if (cVar2 != '\x02') {
        return 1;
      }
      puVar3 = &DAT_001033dd;
      goto LAB_00100894;
    }
    if (uVar4 != 2) {
      return 1;
    }
  }
  if (cVar2 != '\x01') {
    return 1;
  }
  puVar3 = &DAT_00103770;
LAB_00100894:
  printk(puVar3,"pd_tcp_notifier_call");
  return 1;
}

