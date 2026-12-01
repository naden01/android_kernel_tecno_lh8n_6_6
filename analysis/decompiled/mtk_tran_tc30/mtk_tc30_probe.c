// mtk_tc30_probe  entry=00100a5c

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void mtk_tc30_probe(long param_1)

{
  int iVar1;
  long *plVar2;
  long lVar3;
  ulong uVar4;
  long lVar5;
  undefined8 *in_x18;
  undefined8 uVar6;
  undefined4 uVar7;
  undefined8 unaff_x30;
  undefined4 local_3c;
  long local_38;
  
  *in_x18 = unaff_x30;
  local_38 = ___stack_chk_guard;
  printk(&DAT_0010515f,"mtk_tc30_probe");
  lVar5 = param_1 + 0x10;
  plVar2 = (long *)devm_kmalloc(lVar5,0x148,0xdc0);
  if (plVar2 == (long *)0x0) {
    uVar6 = 0xfffffff4;
  }
  else {
    *(long **)(param_1 + 0xa8) = plVar2;
    *plVar2 = param_1;
    lVar3 = wakeup_source_register(0,"tc30 suspend wakelock");
    plVar2[8] = lVar3;
    __mutex_init(plVar2 + 2,"&tc30->access_lock",&mtk_tc30_probe___key);
    uVar6 = *(undefined8 *)(param_1 + 0x2f0);
    local_3c = 0;
    iVar1 = of_property_read_variable_u32_array(uVar6,"ta_start_battery_soc",&local_3c,1,0);
    if (iVar1 < 0) {
      printk(&DAT_00105805,"mtk_tc30_parse_dt",0);
      uVar7 = 0;
    }
    else {
      uVar7 = local_3c;
    }
    *(undefined4 *)((long)plVar2 + 0xdc) = uVar7;
    iVar1 = of_property_read_variable_u32_array(uVar6,"ta_stop_battery_soc",&local_3c,1,0);
    if (iVar1 < 0) {
      uVar7 = 0x5a;
      printk(&DAT_00105e80,"mtk_tc30_parse_dt",0x5a);
    }
    else {
      uVar7 = local_3c;
    }
    *(undefined4 *)(plVar2 + 0x1c) = uVar7;
    iVar1 = of_property_read_variable_u32_array(uVar6,"min_charger_voltage",&local_3c,1,0);
    if (iVar1 < 0) {
      uVar7 = 4600000;
      printk(&DAT_0010589e,"mtk_tc30_parse_dt",4600000);
    }
    else {
      uVar7 = local_3c;
    }
    *(undefined4 *)((long)plVar2 + 0xe4) = uVar7;
    iVar1 = of_property_read_variable_u32_array(uVar6,"cable_imp_threshold",&local_3c,1,0);
    if (iVar1 < 0) {
      uVar7 = 699;
      printk(&DAT_001058c1,"mtk_tc30_parse_dt",699);
    }
    else {
      uVar7 = local_3c;
    }
    *(undefined4 *)(plVar2 + 0x21) = uVar7;
    iVar1 = of_property_read_variable_u32_array(uVar6,"vbat_cable_imp_threshold",&local_3c,1,0);
    if (iVar1 < 0) {
      uVar7 = 3900000;
      printk(&DAT_00105cfb,"mtk_tc30_parse_dt",3900000);
    }
    else {
      uVar7 = local_3c;
    }
    *(undefined4 *)((long)plVar2 + 0x10c) = uVar7;
    iVar1 = of_property_read_variable_u32_array(uVar6,"sc_input_current",&local_3c,1,0);
    if (iVar1 < 0) {
      uVar7 = 3200000;
      printk(&DAT_0010590f,"mtk_tc30_parse_dt",3200000);
    }
    else {
      uVar7 = local_3c;
    }
    *(undefined4 *)((long)plVar2 + 0xec) = uVar7;
    iVar1 = of_property_read_variable_u32_array(uVar6,"sc_charger_current",&local_3c,1,0);
    if (iVar1 < 0) {
      uVar7 = 3000000;
      printk(&DAT_001054a0,"mtk_tc30_parse_dt",3000000);
    }
    else {
      uVar7 = local_3c;
    }
    *(undefined4 *)(plVar2 + 0x1e) = uVar7;
    iVar1 = of_property_read_variable_u32_array(uVar6,"dcs_input_current",&local_3c,1,0);
    if (iVar1 < 0) {
      uVar7 = 3200000;
      printk(&DAT_00105a44,3200000);
    }
    else {
      uVar7 = local_3c;
    }
    *(undefined4 *)((long)plVar2 + 0xf4) = uVar7;
    iVar1 = of_property_read_variable_u32_array(uVar6,"dcs_chg1_charger_current",&local_3c,1,0);
    if (iVar1 < 0) {
      uVar7 = 1500000;
      printk(&DAT_001050b3,1500000);
    }
    else {
      uVar7 = local_3c;
    }
    *(undefined4 *)(plVar2 + 0x1f) = uVar7;
    iVar1 = of_property_read_variable_u32_array(uVar6,"dcs_chg2_charger_current",&local_3c,1,0);
    if (iVar1 < 0) {
      uVar7 = 1500000;
      printk(&DAT_00105b1f,3000000);
    }
    else {
      uVar7 = local_3c;
    }
    *(undefined4 *)((long)plVar2 + 0xfc) = uVar7;
    iVar1 = of_property_read_variable_u32_array(uVar6,"dual_polling_ieoc",&local_3c,1,0);
    if (iVar1 < 0) {
      uVar7 = 1200000;
      printk(&DAT_00105328,1200000);
    }
    else {
      uVar7 = local_3c;
    }
    *(undefined4 *)(plVar2 + 0x20) = uVar7;
    iVar1 = of_property_read_variable_u32_array(uVar6,"vbat_threshold",&local_3c,1,0);
    if (iVar1 < 0) {
      uVar7 = 0xffffffff;
      printk(&DAT_00106005,0xffffffff);
    }
    else {
      uVar7 = local_3c;
    }
    *(undefined4 *)(plVar2 + 0x19) = uVar7;
    iVar1 = of_property_read_variable_u32_array(uVar6,"tc30_ichg_level_threshold",&local_3c,1,0);
    if (iVar1 < 0) {
      printk(&DAT_0010568c,"mtk_tc30_parse_dt");
      uVar7 = 1000000;
    }
    else {
      uVar7 = local_3c;
    }
    *(undefined4 *)(plVar2 + 0x1b) = uVar7;
    iVar1 = of_property_read_variable_u32_array(uVar6,"tc30_switch_5v_current",&local_3c,1,0);
    if (iVar1 < 0) {
      uVar7 = 1500000;
      printk(&DAT_001050de,"mtk_tc30_parse_dt",1500000);
    }
    else {
      uVar7 = local_3c;
    }
    *(undefined4 *)(plVar2 + 0x1d) = uVar7;
    plVar2[0x17] = 0x7270e0004c4b40;
    plVar2[0x18] = 0x4c4b40ffffffff;
    uVar4 = devm_power_supply_get_by_phandle(lVar5,"gauge");
    plVar2[0x16] = uVar4;
    if ((uVar4 == 0 || 0xfffffffffffff000 < uVar4) && (0 < tc30_dbg_level)) {
      printk(&DAT_0010538f,"mtk_tc30_probe");
    }
    lVar5 = chg_alg_device_register(&DAT_001059b3,lVar5,plVar2,&tc30_alg_ops,0);
    uVar6 = 0;
    plVar2[1] = lVar5;
  }
  if (___stack_chk_guard != local_38) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail(uVar6);
  }
  return;
}

