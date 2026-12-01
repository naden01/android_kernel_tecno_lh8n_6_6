// tran_fp_power_init  entry=00109494

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

ulong tran_fp_power_init(long param_1,ulong param_2)

{
  undefined4 uVar1;
  uint uVar2;
  int iVar3;
  ulong uVar4;
  undefined *puVar5;
  undefined8 uVar6;
  undefined8 *in_x18;
  long *plVar7;
  undefined8 unaff_x30;
  undefined8 local_58;
  undefined8 uStack_50;
  undefined8 local_48;
  undefined8 uStack_40;
  long local_38;
  
  *in_x18 = unaff_x30;
  local_38 = ___stack_chk_guard;
  if (*(int *)(param_1 + 0xd4) == 1) {
    local_48 = 0;
    uStack_40 = 0;
    local_58 = 0;
    uStack_50 = 0;
    plVar7 = (long *)(param_1 + 200);
    *plVar7 = (long)&local_58;
    if ((param_2 & 1) == 0) {
      if (*(int *)(param_1 + 0xd8) == 1) {
        iVar3 = regulator_count_voltages(*(undefined8 *)(param_1 + 0xb8));
        if (0 < iVar3) {
          regulator_set_voltage
                    (*(undefined8 *)(param_1 + 0xb8),*(undefined4 *)(param_1 + 0xc0),
                     *(undefined4 *)(param_1 + 0xc4));
        }
        regulator_put(*(undefined8 *)(param_1 + 0xb8));
        uVar4 = 0;
        *(undefined4 *)(param_1 + 0xd8) = 0;
        goto LAB_00109600;
      }
    }
    else if (*(int *)(param_1 + 0xd8) == 0) {
      uVar4 = regulator_get(*(undefined8 *)(param_1 + 8),&DAT_00116015);
      *(ulong *)(param_1 + 0xb8) = uVar4;
      if (uVar4 < 0xfffffffffffff001) {
        uVar2 = of_property_read_variable_u32_array
                          (*(undefined8 *)(*(long *)(uVar4 + 0x78) + 0x3c8),
                           "regulator-min-microvolt",param_1 + 0xc0,1,0);
        if ((int)uVar2 < 0) {
          uVar4 = (ulong)uVar2;
          puVar5 = &DAT_00113c11;
          uVar6 = 0xc3;
        }
        else {
          uVar2 = of_property_read_variable_u32_array
                            (*(undefined8 *)(*(long *)(*(long *)(param_1 + 0xb8) + 0x78) + 0x3c8),
                             "regulator-max-microvolt",param_1 + 0xc4,1,0);
          if (-1 < (int)uVar2) {
            printk(&DAT_00111e12,"tran_fp_power_init",0xca,*(undefined4 *)(param_1 + 0xc0),
                   *(undefined4 *)(param_1 + 0xc4));
            iVar3 = of_property_read_string
                              (*(undefined8 *)(*(long *)(*(long *)(param_1 + 0xb8) + 0x78) + 0x3c8),
                               "regulator-always-on",plVar7);
            if (iVar3 == 0) {
              printk(&DAT_00113c57,"tran_fp_power_init",0xcc,*plVar7);
            }
            else {
              printk(&DAT_001162ba,"tran_fp_power_init",0xce);
            }
            *(undefined8 *)(param_1 + 200) = 0;
            iVar3 = regulator_count_voltages(*(undefined8 *)(param_1 + 0xb8));
            if ((iVar3 < 1) ||
               (uVar4 = regulator_set_voltage
                                  (*(undefined8 *)(param_1 + 0xb8),*(undefined4 *)(param_1 + 0xc4),
                                   *(undefined4 *)(param_1 + 0xc4)), (int)uVar4 == 0)) {
              uVar4 = 0;
              *(undefined4 *)(param_1 + 0xd8) = 1;
              goto LAB_00109600;
            }
            uVar4 = uVar4 & 0xffffffff;
            uVar6 = 0xd3;
LAB_0010994c:
            printk(&DAT_0011856b,"tran_fp_power_init",uVar6,uVar4);
            regulator_put(*(undefined8 *)(param_1 + 0xb8));
            goto LAB_00109600;
          }
          uVar4 = (ulong)uVar2;
          puVar5 = &DAT_00116ab0;
          uVar6 = 199;
        }
      }
      else {
        puVar5 = &DAT_0011601a;
        uVar6 = 0xbf;
      }
      goto LAB_0010990c;
    }
  }
  else if ((param_2 & 1) == 0) {
    if (*(int *)(param_1 + 0xd8) == 1) {
      if (0x1ff < *(uint *)(param_1 + 0xd0)) {
        puVar5 = &DAT_0011692b;
        uVar6 = 0x11f;
LAB_0010983c:
        printk(puVar5,"tran_fp_power_init",uVar6);
        uVar4 = 0xffffffea;
        goto LAB_00109600;
      }
      devm_gpio_free(*(undefined8 *)(param_1 + 8));
      *(undefined4 *)(param_1 + 0xd8) = 0;
      puVar5 = &DAT_001178da;
      uVar6 = 0x11d;
      goto LAB_00109820;
    }
  }
  else if (*(int *)(param_1 + 0xd8) == 0) {
    printk(&DAT_00117c6e,"tran_fp_power_init",0xe4);
    uVar1 = of_get_named_gpio_flags
                      (*(undefined8 *)(*(long *)(param_1 + 8) + 0x2e0),"tran,gpio_pwr-std",0,0);
    *(undefined4 *)(param_1 + 0xd0) = uVar1;
    if ((*(int *)(param_1 + 0xd4) == 3) && (*(int *)(param_1 + 0xd8) == 0)) {
      uVar4 = regulator_get(*(undefined8 *)(param_1 + 8),"vqmmc");
      *(ulong *)(param_1 + 0xb8) = uVar4;
      if (0xfffffffffffff000 < uVar4) {
        printk(&DAT_001180a9,"tran_fp_power_init",0xf4,uVar4 & 0xffffffff);
        goto LAB_00109600;
      }
      uVar2 = of_property_read_variable_u32_array
                        (*(undefined8 *)(*(long *)(uVar4 + 0x78) + 0x3c8),"regulator-min-microvolt",
                         param_1 + 0xc0,1,0);
      if ((int)uVar2 < 0) {
        uVar4 = (ulong)uVar2;
        puVar5 = &DAT_00113c11;
        uVar6 = 0xf8;
      }
      else {
        uVar2 = of_property_read_variable_u32_array
                          (*(undefined8 *)(*(long *)(*(long *)(param_1 + 0xb8) + 0x78) + 0x3c8),
                           "regulator-max-microvolt",param_1 + 0xc4,1,0);
        if (-1 < (int)uVar2) {
          printk(&DAT_001135b5,"tran_fp_power_init",0xff,*(undefined4 *)(param_1 + 0xc0),
                 *(undefined4 *)(param_1 + 0xc4));
          iVar3 = regulator_count_voltages(*(undefined8 *)(param_1 + 0xb8));
          if ((0 < iVar3) &&
             (uVar2 = regulator_set_voltage
                                (*(undefined8 *)(param_1 + 0xb8),*(undefined4 *)(param_1 + 0xc0),
                                 *(undefined4 *)(param_1 + 0xc4)), uVar2 != 0)) {
            uVar4 = (ulong)uVar2;
            uVar6 = 0x103;
            goto LAB_0010994c;
          }
          goto LAB_001097c8;
        }
        uVar4 = (ulong)uVar2;
        puVar5 = &DAT_00116ab0;
        uVar6 = 0xfc;
      }
LAB_0010990c:
      printk(puVar5,"tran_fp_power_init",uVar6,uVar4 & 0xffffffff);
      goto LAB_00109600;
    }
LAB_001097c8:
    printk(&DAT_00116ebe,"tran_fp_power_init",0x109,*(undefined4 *)(param_1 + 0xd0));
    if (0x1ff < *(uint *)(param_1 + 0xd0)) {
      puVar5 = &DAT_00117211;
      uVar6 = 0x114;
      goto LAB_0010983c;
    }
    iVar3 = devm_gpio_request(*(undefined8 *)(param_1 + 8),*(uint *)(param_1 + 0xd0),"tran_pwr_gpio"
                             );
    if (iVar3 != 0) {
      printk(&DAT_001144e2,"tran_fp_power_init",0x10d,iVar3);
      uVar4 = 0xfffffff2;
      goto LAB_00109600;
    }
    puVar5 = &DAT_00116ef5;
    uVar6 = 0x111;
    *(undefined4 *)(param_1 + 0xd8) = 1;
LAB_00109820:
    printk(puVar5,"tran_fp_power_init",uVar6);
  }
  uVar4 = 0;
LAB_00109600:
  if (___stack_chk_guard != local_38) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return uVar4 & 0xffffffff;
}

