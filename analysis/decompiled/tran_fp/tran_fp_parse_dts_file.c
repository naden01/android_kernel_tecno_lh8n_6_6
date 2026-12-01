// tran_fp_parse_dts_file  entry=00106798

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void tran_fp_parse_dts_file(long param_1)

{
  int *piVar1;
  byte bVar2;
  int iVar3;
  long lVar4;
  undefined8 uVar5;
  ulong uVar6;
  long lVar7;
  undefined *puVar8;
  long lVar9;
  undefined4 uVar10;
  undefined8 *in_x18;
  int *piVar11;
  uint uVar12;
  undefined8 unaff_x30;
  undefined4 local_5c;
  long local_58;
  
  *in_x18 = unaff_x30;
  local_58 = ___stack_chk_guard;
  local_5c = 0;
  printk(&DAT_00116d87,"tran_fp_parse_dts_file",0x18b);
  lVar4 = of_find_compatible_node(0,0,"tran_fp");
  if (lVar4 == 0) {
    printk(&DAT_001140e2,"tran_fp_parse_dts_file",0x199);
    uVar5 = 0xffffffea;
    goto LAB_00106b60;
  }
  of_property_read_variable_u32_array(lVar4,"netlink-event",&local_5c,1,0);
  printk(&DAT_001187dc,"tran_fp_parse_dts_file",0x191,local_5c);
  uVar6 = devm_pinctrl_get(*(undefined8 *)(param_1 + 8));
  piVar1 = (int *)(param_1 + 0x200);
  *(ulong *)(param_1 + 0x200) = uVar6;
  if (uVar6 < 0xfffffffffffff001) {
    uVar6 = pinctrl_lookup_state(uVar6,"tran_fp_reset_high");
    *(ulong *)(param_1 + 0x210) = uVar6;
    if (0xfffffffffffff000 < uVar6) {
      piVar11 = (int *)(param_1 + 0x210);
      puVar8 = &DAT_0011909e;
      uVar5 = 0x265;
LAB_00106930:
      printk(puVar8,"tran_fp_pinctrl_init",uVar5);
      goto LAB_00106934;
    }
    uVar6 = pinctrl_lookup_state(*(undefined8 *)(param_1 + 0x200),"tran_fp_reset_low");
    *(ulong *)(param_1 + 0x218) = uVar6;
    if (0xfffffffffffff000 < uVar6) {
      piVar11 = (int *)(param_1 + 0x218);
      puVar8 = &DAT_001156d9;
      uVar5 = 0x26b;
      goto LAB_00106930;
    }
    uVar6 = pinctrl_lookup_state(*(undefined8 *)(param_1 + 0x200),"tran_fp_pin_irq");
    *(ulong *)(param_1 + 0x208) = uVar6;
    if (0xfffffffffffff000 < uVar6) {
      piVar11 = (int *)(param_1 + 0x208);
      puVar8 = &DAT_00112ca5;
      uVar5 = 0x271;
      goto LAB_00106930;
    }
    uVar6 = pinctrl_lookup_state(*(undefined8 *)(param_1 + 0x200),"tran_fp_spi_default");
    *(ulong *)(param_1 + 0x220) = uVar6;
    if (0xfffffffffffff000 < uVar6) {
      printk(&DAT_001122a9,"tran_fp_pinctrl_init",0x277);
    }
    uVar6 = pinctrl_lookup_state(*(undefined8 *)(param_1 + 0x200),"tran_fp_spi_gpio");
    *(ulong *)(param_1 + 0x228) = uVar6;
    if (0xfffffffffffff000 < uVar6) {
      printk(&DAT_00116968,"tran_fp_pinctrl_init",0x27f,uVar6);
    }
  }
  else {
    printk(&DAT_001146d6,"tran_fp_pinctrl_init",0x25f);
    piVar11 = piVar1;
LAB_00106934:
    iVar3 = *piVar11;
    piVar1[0] = 0;
    piVar1[1] = 0;
    if (iVar3 != 0) {
      printk(&DAT_00112ce8,"tran_fp_parse_dts_file",0x194);
      uVar5 = 0xfffffff2;
      goto LAB_00106b60;
    }
  }
  printk(&DAT_00113866,"tran_fp_parse_dts_file",0x197);
  lVar7 = of_find_property(lVar4,"vmch-supply",0);
  if (lVar7 == 0) {
    lVar7 = of_find_property(lVar4,"tran,gpio_pwr",0);
    if ((lVar7 != 0) || (lVar7 = of_find_property(lVar4,"tran,gpio_pwr-std",0), lVar7 != 0)) {
      lVar4 = of_find_property(lVar4,"vqmmc-supply",0);
      if (lVar4 == 0) {
        uVar10 = 2;
      }
      else {
        uVar10 = 3;
      }
      goto LAB_001069f4;
    }
    *(undefined4 *)(param_1 + 0xd4) = 0;
  }
  else {
    uVar10 = 1;
LAB_001069f4:
    *(undefined4 *)(param_1 + 0xd4) = uVar10;
  }
  iVar3 = of_get_named_gpio_flags
                    (*(undefined8 *)(*(long *)(param_1 + 8) + 0x2e0),"reset-gpio-std",0,0);
  *(int *)(param_1 + 0x1e8) = iVar3;
  if (iVar3 < 0) {
    puVar8 = &DAT_00115f30;
    uVar5 = 0x1aa;
  }
  else {
    iVar3 = of_get_named_gpio_flags
                      (*(undefined8 *)(*(long *)(param_1 + 8) + 0x2e0),"irq-gpio-std",0,0);
    *(int *)(param_1 + 0x1ec) = iVar3;
    if (-1 < iVar3) {
      lVar4 = of_find_node_opts_by_path("/cpus/cpu-map/cluster0",0);
      if (lVar4 == 0) {
        printk(&DAT_0011204a,"tran_fp_parse_dts_file",0x1c7);
      }
      else {
        lVar7 = of_get_next_child(lVar4,0);
        if (lVar7 != 0) {
          uVar12 = 0;
          iVar3 = 0;
          do {
            lVar9 = of_find_property(lVar7,&DAT_00116db4,0);
            if (lVar9 != 0) {
              iVar3 = 1 << (ulong)(uVar12 & 0x1f);
            }
            if (lVar9 != 0) {
              uVar12 = uVar12 + 1;
            }
            *(byte *)(param_1 + 0x1a9) = (byte)iVar3 | *(byte *)(param_1 + 0x1a9);
            lVar7 = of_get_next_child(lVar4,lVar7);
          } while (lVar7 != 0);
        }
        bVar2 = *(byte *)(param_1 + 0x1a9);
        *(byte *)(param_1 + 0x1a9) = ~bVar2;
        printk(&DAT_00114412,"tran_fp_parse_dts_file",0x1c6,~bVar2);
      }
      printk(&DAT_0011470a,"tran_fp_parse_dts_file",0x1cb);
      uVar5 = 0;
      goto LAB_00106b60;
    }
    puVar8 = &DAT_001175b0;
    uVar5 = 0x1b0;
  }
  printk(puVar8,"tran_fp_parse_dts_file",uVar5,"tran_fp_parse_dts_file",iVar3);
  uVar5 = 0xffffffea;
LAB_00106b60:
  if (___stack_chk_guard != local_58) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail(uVar5);
  }
  return;
}

