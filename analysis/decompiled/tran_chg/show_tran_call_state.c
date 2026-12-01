// show_tran_call_state  entry=00102bbc

long show_tran_call_state(undefined8 param_1,undefined8 param_2,char *param_3)

{
  int iVar1;
  ulong uVar2;
  long lVar3;
  undefined8 *in_x18;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  uVar2 = power_supply_get_by_name("mtk-master-charger");
  lVar3 = 0;
  if ((uVar2 != 0) && (uVar2 < 0xfffffffffffff001)) {
    uVar2 = power_supply_get_drvdata(uVar2);
    lVar3 = 0;
    if ((uVar2 != 0) && (uVar2 < 0xfffffffffffff001)) {
      iVar1 = sprintf(param_3,"%d\n",(ulong)*(uint *)(uVar2 + 8));
      lVar3 = (long)iVar1;
    }
  }
  return lVar3;
}

