// tran_battery_probe  entry=00101db8

undefined8 tran_battery_probe(long param_1)

{
  int iVar1;
  long lVar2;
  undefined8 *in_x18;
  undefined8 uVar3;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  if (0 < TRAN_THERMAL_LOG) {
    printk(&DAT_001051ff);
  }
  lVar2 = param_1 + 0x10;
  boot_mode = tran_chg_get_bootmode(lVar2);
  device_create_file(lVar2,&dev_attr_BATTERY_QMAX);
  device_create_file(lVar2,&dev_attr_CHG_CAPACITY_TEST);
  device_create_file(lVar2,&dev_attr_fg_coulomb);
  device_create_file(lVar2,&dev_attr_tran_bat_temp);
  device_create_file(lVar2,&dev_attr_tran_set_current);
  device_create_file(lVar2,&dev_attr_tran_call_state);
  device_create_file(lVar2,&dev_attr_pcb_thermal_debug);
  device_create_file(lVar2,&dev_attr_tran_cam);
  uVar3 = *(undefined8 *)(param_1 + 0x2f0);
  lVar2 = of_find_property(uVar3,"enable_pcb_tml",0);
  chg = lVar2 != 0;
  iVar1 = of_property_read_variable_u32_array(uVar3,"pcb_temp_step_one",&DAT_00103684,1,0);
  if ((iVar1 < 0) && (DAT_00103684 = 43000, 0 < TRAN_THERMAL_LOG)) {
    printk(&DAT_00104592);
  }
  iVar1 = of_property_read_variable_u32_array(uVar3,"pcb_cur_step_one",&DAT_00103688,1,0);
  if ((iVar1 < 0) && (DAT_00103688 = 200, 0 < TRAN_THERMAL_LOG)) {
    printk(&DAT_00104ef1);
  }
  iVar1 = of_property_read_variable_u32_array(uVar3,"pcb_temp_step_two",&DAT_0010368c,1,0);
  if ((iVar1 < 0) && (DAT_0010368c = 43000, 0 < TRAN_THERMAL_LOG)) {
    printk(&DAT_00104bd9);
  }
  iVar1 = of_property_read_variable_u32_array(uVar3,"pcb_cur_step_two",&DAT_00103690,1,0);
  if ((iVar1 < 0) && (DAT_00103690 = 200, 0 < TRAN_THERMAL_LOG)) {
    printk(&DAT_00104987);
  }
  iVar1 = of_property_read_variable_u32_array(uVar3,"pcb_min_chg_cur",&DAT_00103694,1,0);
  if ((iVar1 < 0) && (DAT_00103694 = 1000000, 0 < TRAN_THERMAL_LOG)) {
    printk(&DAT_00104f10);
  }
  iVar1 = of_property_read_variable_u32_array(uVar3,"kom_pcb_temp_step_one",&DAT_00103684,1,0);
  if ((iVar1 < 0) && (DAT_00103698 = 36000, 0 < TRAN_THERMAL_LOG)) {
    printk(&DAT_00104592);
  }
  iVar1 = of_property_read_variable_u32_array(uVar3,"kom_pcb_cur_step_one",&DAT_00103688,1,0);
  if ((iVar1 < 0) && (DAT_0010369c = 400, 0 < TRAN_THERMAL_LOG)) {
    printk(&DAT_00104ef1);
  }
  iVar1 = of_property_read_variable_u32_array(uVar3,"kom_pcb_temp_step_two",&DAT_0010368c,1,0);
  if ((iVar1 < 0) && (DAT_001036a0 = 40000, 0 < TRAN_THERMAL_LOG)) {
    printk(&DAT_00104bd9);
  }
  iVar1 = of_property_read_variable_u32_array(uVar3,"kom_pcb_cur_step_two",&DAT_00103690,1,0);
  if ((iVar1 < 0) && (DAT_001036a4 = 500, 0 < TRAN_THERMAL_LOG)) {
    printk(&DAT_00104987);
  }
  iVar1 = of_property_read_variable_u32_array(uVar3,"kom_pcb_min_chg_cur",&DAT_00103694,1,0);
  if ((iVar1 < 0) && (DAT_001036a8 = 1000000, 0 < TRAN_THERMAL_LOG)) {
    printk(&DAT_00104f10);
  }
  iVar1 = of_property_read_variable_u32_array(uVar3,"wireless_pcb_temp_step_one",&DAT_001036ac,1,0);
  if ((iVar1 < 0) && (DAT_001036ac = 43000, 0 < TRAN_THERMAL_LOG)) {
    printk(&DAT_0010433f);
  }
  iVar1 = of_property_read_variable_u32_array(uVar3,"wireless_pcb_cur_step_one",&DAT_001036b0,1,0);
  if ((iVar1 < 0) && (DAT_001036b0 = 200, 0 < TRAN_THERMAL_LOG)) {
    printk(&DAT_001045b2);
  }
  iVar1 = of_property_read_variable_u32_array(uVar3,"wireless_pcb_temp_step_two",&DAT_001036b4,1,0);
  if ((iVar1 < 0) && (DAT_001036b4 = 43000, 0 < TRAN_THERMAL_LOG)) {
    printk(&DAT_00103fed);
  }
  iVar1 = of_property_read_variable_u32_array(uVar3,"wireless_pcb_cur_step_two",&DAT_001036b8,1,0);
  if ((iVar1 < 0) && (DAT_001036b8 = 200, 0 < TRAN_THERMAL_LOG)) {
    printk(&DAT_00105125);
  }
  iVar1 = of_property_read_variable_u32_array(uVar3,"wireless_pcb_min_chg_cur",&DAT_001036bc,1,0);
  if ((iVar1 < 0) && (DAT_001036bc = 1000000, 0 < TRAN_THERMAL_LOG)) {
    printk(&DAT_00105245);
  }
  iVar1 = of_property_read_variable_u32_array(uVar3,"jeita_below_neg10_chg_cur",&DAT_001036c0,1,0);
  if ((iVar1 < 0) && (DAT_001036c0 = 0, 0 < TRAN_THERMAL_LOG)) {
    printk(&DAT_00105399);
  }
  iVar1 = of_property_read_variable_u32_array(uVar3,"jeita_below_t0_chg_cur",&DAT_001036c4,1,0);
  if ((iVar1 < 0) && (DAT_001036c4 = 0, 0 < TRAN_THERMAL_LOG)) {
    printk(&DAT_00105069);
  }
  iVar1 = of_property_read_variable_u32_array(uVar3,"jeita_t0_to_t1_chg_cur",&DAT_001036c8,1,0);
  if ((iVar1 < 0) && (DAT_001036c8 = 1000000, 0 < TRAN_THERMAL_LOG)) {
    printk(&DAT_00104686);
  }
  iVar1 = of_property_read_variable_u32_array(uVar3,"jeita_t2_to_t3_chg_cur",&DAT_001036cc,1,0);
  if ((iVar1 < 0) && (DAT_001036cc = 2000000, 0 < TRAN_THERMAL_LOG)) {
    printk(&DAT_00104250);
  }
  iVar1 = of_property_read_variable_u32_array(uVar3,"jeita_t3_to_t4_chg_cur",&DAT_001036d0,1,0);
  if ((iVar1 < 0) && (DAT_001036d0 = 2000000, 0 < TRAN_THERMAL_LOG)) {
    printk(&DAT_001049a6);
  }
  iVar1 = of_property_read_variable_u32_array(uVar3,"jeita_above_t4_chg_cur",&DAT_001036d4,1,0);
  if ((iVar1 < 0) && (DAT_001036d4 = 0, 0 < TRAN_THERMAL_LOG)) {
    printk(&DAT_00104e0b);
  }
  iVar1 = of_property_read_variable_u32_array
                    (uVar3,"jeita_below_neg10_input_chg_cur",&DAT_001036d8,1,0);
  if ((iVar1 < 0) && (DAT_001036d8 = 0, 0 < TRAN_THERMAL_LOG)) {
    printk(&DAT_001045da);
  }
  iVar1 = of_property_read_variable_u32_array(uVar3,"jeita_below_t0_input_cur",&DAT_001036dc,1,0);
  if ((iVar1 < 0) && (DAT_001036dc = 0, 0 < TRAN_THERMAL_LOG)) {
    printk(&DAT_00104e30);
  }
  iVar1 = of_property_read_variable_u32_array(uVar3,"jeita_t0_to_t1_input_cur",&DAT_001036e0,1,0);
  if ((iVar1 < 0) && (DAT_001036e0 = 1000000, 0 < TRAN_THERMAL_LOG)) {
    printk(&DAT_0010517d);
  }
  iVar1 = of_property_read_variable_u32_array(uVar3,"jeita_t2_to_t3_input_cur",&DAT_001036e4,1,0);
  if ((iVar1 < 0) && (DAT_001036e4 = 2000000, 0 < TRAN_THERMAL_LOG)) {
    printk(&DAT_00103f78);
  }
  iVar1 = of_property_read_variable_u32_array(uVar3,"jeita_t3_to_t4_input_cur",&DAT_001036e8,1,0);
  if ((iVar1 < 0) && (DAT_001036e8 = 2000000, 0 < TRAN_THERMAL_LOG)) {
    printk(&DAT_00104b63);
  }
  iVar1 = of_property_read_variable_u32_array(uVar3,"jeita_above_t4_input_cur",&DAT_001036ec,1,0);
  if ((iVar1 < 0) && (DAT_001036ec = 0, 0 < TRAN_THERMAL_LOG)) {
    printk(&DAT_0010526c);
  }
  iVar1 = of_property_read_variable_u32_array
                    (uVar3,"jeita_below_t0_topoff_voltage",&DAT_001036f0,1,0);
  if ((iVar1 < 0) && (DAT_001036f0 = 4200000, 0 < TRAN_THERMAL_LOG)) {
    printk(&DAT_0010402d);
  }
  iVar1 = of_property_read_variable_u32_array
                    (uVar3,"jeita_t0_to_t1_topoff_voltage",&DAT_001036f4,1,0);
  if ((iVar1 < 0) && (DAT_001036f4 = 4200000, 0 < TRAN_THERMAL_LOG)) {
    printk(&DAT_001052f3);
  }
  iVar1 = of_property_read_variable_u32_array
                    (uVar3,"jeita_t1_to_t2_topoff_voltage",&DAT_001036f8,1,0);
  if ((iVar1 < 0) && (DAT_001036f8 = 4200000, 0 < TRAN_THERMAL_LOG)) {
    printk(&DAT_00104783);
  }
  iVar1 = of_property_read_variable_u32_array
                    (uVar3,"jeita_t2_to_t3_topoff_voltage",&DAT_001036fc,1,0);
  if ((iVar1 < 0) && (DAT_001036fc = 4200000, 0 < TRAN_THERMAL_LOG)) {
    printk(&DAT_001040de);
  }
  iVar1 = of_property_read_variable_u32_array
                    (uVar3,"jeita_t3_to_t4_topoff_voltage",&DAT_00103700,1,0);
  if ((iVar1 < 0) && (DAT_00103700 = 4200000, 0 < TRAN_THERMAL_LOG)) {
    printk(&DAT_00104abf);
  }
  iVar1 = of_property_read_variable_u32_array
                    (uVar3,"jeita_above_t4_topoff_voltage",&DAT_00103704,1,0);
  if (iVar1 < 0) {
    DAT_00103704 = 4200000;
    if (TRAN_THERMAL_LOG < 1) {
      DAT_00103704 = 4200000;
      return 0;
    }
    printk(&DAT_001047af);
  }
  if (0 < TRAN_THERMAL_LOG) {
    printk(&DAT_00104d76,DAT_00103684,DAT_00103688,DAT_0010368c,DAT_00103690,chg,DAT_001036cc,
           DAT_001036e4,DAT_00103694);
  }
  return 0;
}

