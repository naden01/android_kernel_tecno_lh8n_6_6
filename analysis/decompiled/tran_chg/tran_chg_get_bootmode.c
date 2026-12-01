// tran_chg_get_bootmode  entry=001008f0

int tran_chg_get_bootmode(long param_1)

{
  long lVar1;
  undefined4 *puVar2;
  undefined *puVar3;
  int iVar4;
  undefined8 *in_x18;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  iVar4 = boot_mode;
  if (boot_mode == 0xb) {
    lVar1 = of_parse_phandle(*(undefined8 *)(param_1 + 0x2e0),"bootmode",0);
    if (lVar1 == 0) {
      puVar3 = &DAT_001043a5;
    }
    else {
      puVar2 = (undefined4 *)of_get_property(lVar1,"atag,boot",0);
      if (puVar2 != (undefined4 *)0x0) {
        if (0 < TRAN_THERMAL_LOG) {
          printk(&DAT_001046f1,"tran_chg_get_bootmode",*puVar2,puVar2[1],puVar2[2],puVar2[3]);
        }
        return puVar2[2];
      }
      puVar3 = &DAT_00104833;
    }
    printk(puVar3,"tran_chg_get_bootmode");
    iVar4 = 0xb;
  }
  return iVar4;
}

