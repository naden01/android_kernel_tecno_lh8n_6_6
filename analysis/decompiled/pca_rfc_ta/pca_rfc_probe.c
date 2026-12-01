// pca_rfc_probe  entry=0010030c

int pca_rfc_probe(long param_1)

{
  long lVar1;
  undefined8 uVar2;
  undefined8 uVar3;
  undefined8 uVar4;
  undefined4 uVar5;
  int iVar6;
  long *plVar7;
  long lVar8;
  undefined8 *puVar9;
  ulong uVar10;
  char *pcVar11;
  long lVar12;
  undefined8 *in_x18;
  undefined8 uVar13;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  lVar1 = param_1 + 0x10;
  _dev_info(lVar1,"%s(%s)\n","pca_rfc_probe","1.0.0_G");
  plVar7 = (long *)devm_kmalloc(lVar1,0x50,0xdc0);
  if (plVar7 == (long *)0x0) {
LAB_00100364:
    iVar6 = -0xc;
  }
  else {
    *plVar7 = lVar1;
    *(long **)(param_1 + 0xa8) = plVar7;
    lVar8 = prop_ta_device_get_by_name("rfc_ta");
    lVar12 = *plVar7;
    plVar7[3] = lVar8;
    if (lVar8 == 0) {
      pcVar11 = "%s get rfc dev fail\n";
    }
    else {
      uVar13 = *(undefined8 *)(lVar12 + 0x2e0);
      puVar9 = (undefined8 *)devm_kmalloc(lVar12,0x1c,0xdc0);
      uVar5 = DAT_00101a18;
      uVar4 = DAT_00101a10;
      uVar3 = DAT_00101a08;
      uVar2 = pca_rfc_desc_defval;
      if (puVar9 == (undefined8 *)0x0) {
        _dev_notice(*plVar7,"%s parse dt fail\n","pca_rfc_probe");
        goto LAB_00100364;
      }
      plVar7[1] = (long)puVar9;
      *(undefined4 *)(puVar9 + 3) = uVar5;
      puVar9[1] = uVar3;
      puVar9[2] = uVar4;
      *puVar9 = uVar2;
      iVar6 = of_property_read_string(uVar13,"adapter_name",plVar7 + 8);
      if (iVar6 < 0) {
        printk(&DAT_00101298,"pca_rfc_parse_dt");
      }
      lVar8 = of_find_property(uVar13,"support_cc",0);
      lVar12 = *plVar7;
      *(bool *)puVar9 = lVar8 != 0;
      _dev_info(lVar12,"support_cc = %d\n");
      lVar8 = of_find_property(uVar13,"support_s65w",0);
      *(bool *)((long)puVar9 + 1) = lVar8 != 0;
      lVar8 = of_find_property(uVar13,"pwr_lmt",0);
      *(bool *)(puVar9 + 2) = lVar8 != 0;
      lVar8 = of_find_property(uVar13,"support_meas_cap",0);
      *(bool *)((long)puVar9 + 0x11) = lVar8 != 0;
      lVar8 = of_find_property(uVar13,"support_status",0);
      *(bool *)((long)puVar9 + 0x12) = lVar8 != 0;
      lVar8 = of_find_property(uVar13,"i2c_no_support_dma",0);
      *(bool *)(puVar9 + 3) = lVar8 != 0;
      iVar6 = of_property_read_variable_u32_array
                        (uVar13,"vta_step",(undefined1 *)((long)puVar9 + 4),1,0);
      if (iVar6 < 0) {
        _dev_err(*plVar7,"Get vta_step failed\n");
      }
      iVar6 = of_property_read_variable_u32_array(uVar13,"ita_step",puVar9 + 1,1,0);
      if (iVar6 < 0) {
        _dev_err(*plVar7,"Get ita_step failed\n");
      }
      iVar6 = of_property_read_variable_u32_array
                        (uVar13,"ita_gap_per_vstep",(undefined1 *)((long)puVar9 + 0xc),1,0);
      if (iVar6 < 0) {
        _dev_err(*plVar7,"Get ita_gap_per_vstep failed\n");
      }
      iVar6 = of_property_read_variable_u32_array
                        (uVar13,"ita_gap_cv_mode",(undefined1 *)((long)puVar9 + 0x14),1,0);
      if (iVar6 < 0) {
        _dev_err(*plVar7,"Get ita_gap_cv_mode failed\n");
      }
      _dev_err(*plVar7,"%s:%d %d %d %d %d %d %d %d %d\n","pca_rfc_parse_dt",*(undefined1 *)puVar9,
               *(undefined1 *)((long)puVar9 + 1),*(undefined4 *)((long)puVar9 + 4),
               *(undefined4 *)(puVar9 + 1),*(undefined4 *)((long)puVar9 + 0xc),
               *(undefined1 *)(puVar9 + 2),*(undefined1 *)((long)puVar9 + 0x11),
               *(undefined1 *)((long)puVar9 + 0x12),*(undefined1 *)(puVar9 + 3));
      lVar8 = tcpc_dev_get_by_name("type_c_port0");
      plVar7[4] = lVar8;
      if (lVar8 != 0) {
        plVar7[5] = (long)pca_rfc_tcp_notifier_call_cfi_jt;
        iVar6 = register_tcp_dev_notifier(lVar8,plVar7 + 5,4);
        if (iVar6 < 0) {
          _dev_err(*plVar7,"register tcpc notifier fail\n");
          return iVar6;
        }
        uVar10 = adapter_device_register(plVar7[8],lVar1,plVar7,&rfc_adapter_ops,0);
        plVar7[2] = uVar10;
        if ((uVar10 == 0) || (0xfffffffffffff000 < uVar10)) {
          _dev_err(lVar1,"register pca_rfc_ta fail\n");
          return -0x16;
        }
        *(long **)(uVar10 + 0x6b0) = plVar7;
        _dev_info(*plVar7,"%s successfully\n","pca_rfc_probe");
        return 0;
      }
      lVar12 = *plVar7;
      pcVar11 = "%s get tcpc dev fail\n";
    }
    _dev_err(lVar12,pcVar11,"pca_rfc_probe");
    iVar6 = -0x13;
  }
  return iVar6;
}

