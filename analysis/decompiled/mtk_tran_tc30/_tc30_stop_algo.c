// _tc30_stop_algo  entry=0010281c

undefined8 _tc30_stop_algo(long param_1)

{
  bool bVar1;
  undefined8 *in_x18;
  long lVar2;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  lVar2 = *(long *)(param_1 + 0xe0);
  if (-1 < tc30_dbg_level) {
    printk(&DAT_00105a77,"_tc30_stop_algo",*(undefined4 *)(lVar2 + 0x144));
  }
  if (*(int *)(lVar2 + 0x144) - 4U < 3) {
    tc30_reset_ta_vchr(param_1);
    *(undefined4 *)(lVar2 + 0x144) = 2;
    if ((*(int *)(param_1 + 0x10) == 1) && (param_1 != 0)) {
      lVar2 = *(long *)(*(long *)(param_1 + 0x6c0) + 8);
      if (lVar2 != 0) {
        charger_dev_enable(lVar2,0);
      }
      printk(&DAT_00104faf,"tc30_hal_enable_charger",1,0);
      lVar2 = *(long *)(param_1 + 0x6c0);
      bVar1 = false;
      if (*(long *)(lVar2 + 8) != 0) {
        printk(&DAT_00104fd0,"tc30_hal_charger_enable_chip",1,0,0);
        charger_dev_enable_chip(*(undefined8 *)(lVar2 + 8),0);
        bVar1 = *(long *)(lVar2 + 8) != 0;
      }
      printk(&DAT_0010537c,"tc30_hal_charger_enable_chip",1,0,bVar1);
    }
  }
  return 0;
}

