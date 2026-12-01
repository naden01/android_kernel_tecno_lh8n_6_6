// hvdcp20_leave  entry=00103080

int hvdcp20_leave(long param_1)

{
  int iVar1;
  undefined8 *in_x18;
  long lVar2;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  if (-1 < hvdcp20_dbg_level) {
    printk(&DAT_00105407,"hvdcp20_leave");
  }
  lVar2 = *(long *)(param_1 + 0xe0);
  iVar1 = hvdcp20_reset_ta_vchr(param_1);
  if (iVar1 == 0) {
    hvdcp20_hal_set_mivr(param_1,0,*(undefined4 *)(lVar2 + 0xe4));
  }
  else {
    if (0 < hvdcp20_dbg_level) {
      printk(&DAT_00105bc2,"hvdcp20_leave",*(undefined4 *)(lVar2 + 0x144),iVar1);
    }
    hvdcp20_hal_set_mivr(param_1,0,*(undefined4 *)(lVar2 + 0xe4));
    if (0 < hvdcp20_dbg_level) {
      printk(&DAT_00106203,"hvdcp20_leave",iVar1);
    }
  }
  if (-1 < hvdcp20_dbg_level) {
    printk(&DAT_0010520f,"hvdcp20_leave");
  }
  return iVar1;
}

