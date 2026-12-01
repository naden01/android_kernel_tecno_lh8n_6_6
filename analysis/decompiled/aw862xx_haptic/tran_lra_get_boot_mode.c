// tran_lra_get_boot_mode  entry=0010b1a8

undefined4 tran_lra_get_boot_mode(void)

{
  long lVar1;
  undefined *puVar2;
  undefined8 uVar3;
  undefined8 *in_x18;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  lVar1 = of_find_node_opts_by_path("/chosen",0);
  if (lVar1 == 0) {
    puVar2 = &DAT_0011a645;
    uVar3 = 0xf6d;
  }
  else {
    lVar1 = of_get_property(lVar1,"atag,boot",0);
    if (lVar1 != 0) {
      printk(&DAT_0011951b,"haptic_nv",0xf72,"tran_lra_get_boot_mode",*(undefined4 *)(lVar1 + 8));
      return *(undefined4 *)(lVar1 + 8);
    }
    puVar2 = &DAT_0011aa25;
    uVar3 = 0xf75;
  }
  printk(puVar2,"haptic_nv",uVar3,"tran_lra_get_boot_mode");
  return 0xffffffff;
}

