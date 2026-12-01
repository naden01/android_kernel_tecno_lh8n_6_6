// mtk_plat_init  entry=00105934

undefined8 mtk_plat_init(long param_1)

{
  long lVar1;
  int iVar2;
  undefined8 *in_x18;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  printk("[tran_touch]++++++++++%s: In(%d)++++++++++\n","mtk_plat_init",0x11c);
  *(code **)(param_1 + 0x228) = nvt_disp_notifier_callback_cfi_jt;
  iVar2 = mtk_disp_notifier_register("Tran Touch",param_1 + 0x228);
  if (iVar2 != 0) {
    printk(&DAT_0010839d,"mtk_register_dsp_notify",0x79,iVar2);
  }
  DAT_00106978 = mtk_power_misc_psy_event_cfi_jt;
  power_supply_reg_notifier(param_1 + 0x240);
  printk("[tran_touch]++++++++++%s: In(%d)++++++++++\n","mtk_node_create",0x76);
  iVar2 = sysfs_create_group(*(long *)(param_1 + 0xd0) + 0x10,&g_mtk_paltform_group);
  lVar1 = *(long *)(param_1 + 0xd0) + 0x10;
  if (iVar2 == 0) {
    sysfs_create_link(&platform_bus,lVar1,"mtk-tpd");
    printk("[tran_touch]----------%s: Exit(%d)----------\n","mtk_node_create",0x80);
  }
  else {
    sysfs_remove_group(lVar1,&g_mtk_paltform_group);
  }
  *(code **)(*(long *)(param_1 + 0x278) + 0x20) = mtk_report_proximity_event_cfi_jt;
  g_ps_data = param_1 + 0x14;
  *(code **)(*(long *)(param_1 + 0x278) + 0x18) = __typeid__ZTSFiPjE_global_addr;
  *(undefined4 *)(param_1 + 0x14) = 2000;
  *(undefined4 *)(param_1 + 0x1c) = 0x7d4;
  printk("[tran_touch]----------%s: Exit(%d)----------\n","mtk_plat_init",299);
  return 0;
}

