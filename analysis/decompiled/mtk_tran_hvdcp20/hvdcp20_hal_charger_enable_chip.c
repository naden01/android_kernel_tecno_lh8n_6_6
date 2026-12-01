// hvdcp20_hal_charger_enable_chip  entry=0010450c

undefined8 hvdcp20_hal_charger_enable_chip(long param_1,int param_2,uint param_3)

{
  long lVar1;
  undefined8 *in_x18;
  long *plVar2;
  undefined8 unaff_x30;
  
  if (param_1 == 0) {
    return 0xffffffea;
  }
  *in_x18 = unaff_x30;
  plVar2 = *(long **)(param_1 + 0x6c0);
  if (param_2 == 1) {
    if (plVar2[1] == 0) goto LAB_00104590;
    printk(&DAT_00105266,"hvdcp20_hal_charger_enable_chip",1,param_3 & 1);
    lVar1 = plVar2[1];
  }
  else if ((param_2 != 0) || (lVar1 = *plVar2, lVar1 == 0)) goto LAB_00104590;
  charger_dev_enable_chip(lVar1,param_3 & 1);
LAB_00104590:
  printk(&DAT_001055e2,"hvdcp20_hal_charger_enable_chip",param_2,param_3 & 1,plVar2[1] != 0);
  return 0;
}

