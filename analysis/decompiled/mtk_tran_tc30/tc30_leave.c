// tc30_leave  entry=00103008

ulong tc30_leave(long param_1)

{
  undefined8 uVar1;
  undefined8 extraout_x1;
  undefined8 *in_x18;
  ulong uVar2;
  long lVar3;
  undefined8 unaff_x30;
  undefined1 auVar4 [16];
  
  *in_x18 = unaff_x30;
  if (-1 < tc30_dbg_level) {
    printk(&DAT_0010515f,"tc30_leave");
  }
  lVar3 = *(long *)(param_1 + 0xe0);
  auVar4 = tc30_reset_ta_vchr(param_1);
  uVar1 = auVar4._8_8_;
  uVar2 = auVar4._0_8_ & 0xffffffff;
  if (auVar4._0_4_ == 0) {
    tc30_hal_set_mivr(param_1,uVar1,*(undefined4 *)(lVar3 + 0xe4));
  }
  else {
    if (0 < tc30_dbg_level) {
      printk(&DAT_00105935,"tc30_leave",*(undefined4 *)(lVar3 + 0x144),uVar2);
      uVar1 = extraout_x1;
    }
    tc30_hal_set_mivr(param_1,uVar1,*(undefined4 *)(lVar3 + 0xe4));
    if (0 < tc30_dbg_level) {
      printk(&DAT_00105e2b,"tc30_leave",uVar2);
    }
  }
  if (-1 < tc30_dbg_level) {
    printk(&DAT_00104f77,"tc30_leave");
  }
  return uVar2;
}

