// mtk_get_boot_mode  entry=00105cac

undefined8 mtk_get_boot_mode(void)

{
  uint uVar1;
  long lVar2;
  undefined *puVar3;
  undefined8 uVar4;
  undefined8 *in_x18;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  lVar2 = of_find_node_opts_by_path("/chosen",0);
  if (lVar2 == 0) {
    puVar3 = &DAT_001079be;
    uVar4 = 0xa2;
  }
  else {
    lVar2 = of_get_property(lVar2,"atag,boot",0);
    if (lVar2 != 0) {
      printk("[tran_touch-INFO]%s %d:bootmode is %x\n","tran_tp_get_boot_mode",0xa7,
             *(undefined4 *)(lVar2 + 8));
      if (9 < *(uint *)(lVar2 + 8)) {
        return 0;
      }
      uVar1 = 1 << (ulong)(*(uint *)(lVar2 + 8) & 0x1f);
      if ((uVar1 & 0x52) != 0) {
        return 0;
      }
      if ((uVar1 & 0x304) == 0) {
        return 0;
      }
      printk(&DAT_00107ecd,"mtk_get_boot_mode",0x10e);
      return 0;
    }
    puVar3 = &DAT_0010705a;
    uVar4 = 0xaa;
  }
  printk(puVar3,"tran_tp_get_boot_mode",uVar4);
  return 0;
}

