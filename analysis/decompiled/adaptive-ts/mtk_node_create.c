// mtk_node_create  entry=0010530c

int mtk_node_create(long param_1)

{
  long lVar1;
  int iVar2;
  undefined8 *in_x18;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  printk("[tran_touch]++++++++++%s: In(%d)++++++++++\n","mtk_node_create",0x76);
  iVar2 = sysfs_create_group(*(long *)(param_1 + 0xd0) + 0x10,&g_mtk_paltform_group);
  lVar1 = *(long *)(param_1 + 0xd0) + 0x10;
  if (iVar2 == 0) {
    iVar2 = sysfs_create_link(&platform_bus,lVar1,"mtk-tpd");
    printk("[tran_touch]----------%s: Exit(%d)----------\n","mtk_node_create",0x80);
  }
  else {
    sysfs_remove_group(lVar1,&g_mtk_paltform_group);
  }
  return iVar2;
}

