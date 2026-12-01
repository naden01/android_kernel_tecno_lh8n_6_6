// show_tran_set_current  entry=00102d60

long show_tran_set_current(undefined8 param_1,undefined8 param_2,char *param_3)

{
  int iVar1;
  ulong uVar2;
  ulong uVar3;
  int param2;
  undefined8 *in_x18;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  uVar2 = power_supply_get_by_name("mtk-master-charger");
  uVar3 = 0;
  if ((uVar2 != 0) && (uVar2 < 0xfffffffffffff001)) {
    uVar3 = power_supply_get_drvdata(uVar2);
  }
  if (uVar3 < 0xfffffffffffff001) {
    iVar1 = *(int *)(uVar3 + 0x90);
    param2 = *(int *)(uVar3 + 0x94);
  }
  else {
    if (0 < TRAN_THERMAL_LOG) {
      printk(&DAT_00105331,"show_tran_set_current");
    }
    param2 = -1;
    iVar1 = -1;
  }
  iVar1 = sprintf(param_3,"%d,%d \n",param2,iVar1);
  return (long)iVar1;
}

