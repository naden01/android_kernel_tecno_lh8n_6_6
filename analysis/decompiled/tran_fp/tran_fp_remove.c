// tran_fp_remove  entry=00100fbc

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined8 tran_fp_remove(long param_1)

{
  ulong *puVar1;
  long *plVar2;
  uint uVar3;
  char cVar4;
  bool bVar5;
  int iVar6;
  long lVar7;
  ulong uVar8;
  code *pcVar9;
  undefined8 *in_x18;
  uint *puVar10;
  undefined8 unaff_x30;
  undefined8 local_40;
  long local_38;
  
  *in_x18 = unaff_x30;
  local_38 = ___stack_chk_guard;
  puVar10 = *(uint **)(param_1 + 0x98);
  local_40 = 0;
  printk(&DAT_00111a82,"tran_fp_remove",0x8bd);
  pcVar9 = *(code **)(puVar10 + 0xd2);
  if (0xd < ((ulong)(pcVar9 + -0x10ff00) >> 3 | (long)pcVar9 << 0x3d)) {
    __cfi_slowpath(0xcfccacfa0d26f3e4,pcVar9);
  }
  (*pcVar9)(puVar10);
  if (*(long *)(puVar10 + 0x6c) == 0) {
    printk(&DAT_00114d01,"tran_netlink_destroy",0x4d3);
    uVar3 = puVar10[0x7c];
  }
  else {
    netlink_kernel_release();
    puVar10[0x6c] = 0;
    puVar10[0x6d] = 0;
    uVar3 = puVar10[0x7c];
  }
  if ((uVar3 != 0) && (g_tran_fp_req_irq_times == 1)) {
    free_irq(uVar3,puVar10);
    *(undefined1 *)((long)puVar10 + 0x1d9) = 0;
    g_tran_fp_req_irq_times = 0;
  }
  input_unregister_device(*(undefined8 *)(puVar10 + 0x4e));
  pcVar9 = *(code **)(puVar10 + 0xdc);
  puVar10[0x4e] = 0;
  puVar10[0x4f] = 0;
  if (0xd < ((ulong)(pcVar9 + -0x10ff00) >> 3 | (long)pcVar9 << 0x3d)) {
    __cfi_slowpath(0xcfccacfa0d26f3e4,pcVar9);
  }
  (*pcVar9)(puVar10);
  sysfs_remove_group(*(undefined8 *)(puVar10 + 0xa8),&tran_fp_attribute_group);
  misc_deregister(puVar10 + 0x9c);
  sysfs_remove_group(fp_sys_kobj,&vendor_attr_group);
  kobject_del(fp_sys_kobj);
  devm_pinctrl_put(*(undefined8 *)(puVar10 + 0x80));
  puVar10[0x80] = 0;
  puVar10[0x81] = 0;
  _raw_spin_lock_irq(puVar10 + 0x38);
  puVar10[2] = 0;
  puVar10[3] = 0;
  *(undefined8 *)(param_1 + 0x98) = 0;
  _raw_spin_unlock_irq(puVar10 + 0x38);
  pcVar9 = *(code **)(puVar10 + 0xc6);
  if (1 < ((ulong)(pcVar9 + -0x10fe28) >> 3 | (long)pcVar9 << 0x3d)) {
    __cfi_slowpath(0x1b8c2353e0d59f4a,pcVar9);
  }
  iVar6 = (*pcVar9)(puVar10,0);
  if (iVar6 < 0) {
    printk(&DAT_001124a2,"tran_fp_remove",0x8d8,iVar6);
  }
  tran_fp_get_power_val(puVar10,&local_40);
  pcVar9 = *(code **)(puVar10 + 0xc4);
  if (1 < ((ulong)(pcVar9 + -0x10fe28) >> 3 | (long)pcVar9 << 0x3d)) {
    __cfi_slowpath(0x1b8c2353e0d59f4a,pcVar9);
  }
  iVar6 = (*pcVar9)(puVar10,0);
  if (iVar6 < 0) {
    printk(&DAT_00111f6d,"tran_fp_remove",0x8dc,iVar6);
    lVar7 = *(long *)(puVar10 + 0xbe);
  }
  else {
    lVar7 = *(long *)(puVar10 + 0xbe);
  }
  if (lVar7 != 0) {
    destroy_workqueue();
    puVar10[0xbe] = 0;
    puVar10[0xbf] = 0;
  }
  wakeup_source_unregister(*(undefined8 *)(puVar10 + 0x90));
  wakeup_source_unregister(*(undefined8 *)(puVar10 + 0xf2));
  mutex_lock(&device_list_lock);
  uVar8 = __list_del_entry_valid(puVar10 + 0x3a);
  if ((uVar8 & 1) != 0) {
    lVar7 = *(long *)(puVar10 + 0x3a);
    plVar2 = *(long **)(puVar10 + 0x3c);
    *(long **)(lVar7 + 8) = plVar2;
    *plVar2 = lVar7;
  }
  uVar3 = *puVar10;
  puVar10[0x3a] = 0x100;
  puVar10[0x3b] = 0xdead0000;
  puVar10[0x3c] = 0x122;
  puVar10[0x3d] = 0xdead0000;
  puVar1 = (ulong *)(&minors + ((ulong)(uVar3 >> 6) & 0x3fff) * 8);
  Hint_Prefetch(puVar1,2,0,1);
  do {
    cVar4 = '\x01';
    bVar5 = (bool)ExclusiveMonitorPass(puVar1,0x10);
    if (bVar5) {
      *puVar1 = *puVar1 & (1L << ((ulong)uVar3 & 0x3f) ^ 0xffffffffffffffffU);
      cVar4 = ExclusiveMonitorsStatus();
    }
  } while (cVar4 != '\0');
  mutex_unlock(&device_list_lock);
  if (g_fp_name_flg == 9) {
    del_timer_sync(puVar10 + 0x126);
  }
  kfree(*(undefined8 *)(puVar10 + 0x50));
  puVar10[0x50] = 0;
  puVar10[0x51] = 0;
  kfree(puVar10);
  if (___stack_chk_guard != local_38) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return 0;
}

