// init_module  entry=00109d04

undefined8 init_module(void)

{
  int iVar1;
  undefined *puVar2;
  undefined8 uVar3;
  undefined8 *in_x18;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  DAT_001069c8 = &mtk_plat;
  if (*(code **)(PTR_mtk_plat_ops_00106cc8 + 0x18) != (code *)0x0) {
    DAT_00106740 = (**(code **)(PTR_mtk_plat_ops_00106cc8 + 0x18))();
    if ((DAT_00106740 & 0xfffffffd) != 0) {
      puVar2 = &DAT_00106d51;
      uVar3 = 0x262;
      goto LAB_00109de4;
    }
    printk("[tran_touch-INFO]%s %d:bootmode %d load touch !\n","tpd_device_init",0x25e,DAT_00106740)
    ;
  }
  DAT_00106890 = alloc_workqueue(&DAT_00107483,0xe000a,1,"tpd_init_queue");
  iVar1 = __platform_driver_register(&tpd_driver,&__this_module);
  if (iVar1 == 0) {
    return 0;
  }
  puVar2 = &DAT_001081ab;
  uVar3 = 0x26a;
LAB_00109de4:
  printk(puVar2,"tpd_device_init",uVar3);
  return 0;
}

