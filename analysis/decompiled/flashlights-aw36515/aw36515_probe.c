// aw36515_probe  entry=0010058c

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined8 aw36515_probe(long param_1)

{
  long lVar1;
  undefined4 *puVar2;
  int iVar3;
  int iVar4;
  undefined *puVar5;
  long lVar6;
  undefined8 uVar7;
  undefined8 *in_x18;
  int *piVar8;
  undefined8 uVar9;
  long lVar10;
  long lVar11;
  undefined8 unaff_x30;
  undefined4 local_6c;
  long local_68;
  
  *in_x18 = unaff_x30;
  lVar11 = param_1 + 0x10;
  local_68 = ___stack_chk_guard;
  piVar8 = *(int **)(param_1 + 0xa0);
  aw36515_pinctrl = devm_pinctrl_get(lVar11);
  if (aw36515_pinctrl < 0xfffffffffffff001) {
    _aw36515_hwen_high = pinctrl_lookup_state(aw36515_pinctrl,"aw36515hwen_high");
    if (_aw36515_hwen_high < 0xfffffffffffff001) {
      iVar3 = 0;
    }
    else {
      printk(&DAT_001023b6,"aw36515_pinctrl_init","aw36515hwen_high");
      iVar3 = aw36515_hwen_high;
    }
    aw36515_hwen_low = pinctrl_lookup_state(aw36515_pinctrl,"aw36515hwen_low");
    if (0xfffffffffffff000 < aw36515_hwen_low) {
      printk(&DAT_001023b6,"aw36515_pinctrl_init","aw36515hwen_low");
      iVar3 = (int)aw36515_hwen_low;
    }
  }
  else {
    printk(&DAT_00102a3a,"aw36515_pinctrl_init");
    iVar3 = (int)aw36515_pinctrl;
  }
  if (iVar3 == 0) {
    iVar3 = i2c_register_driver(&__this_module,&aw36515_i2c_driver);
    if (iVar3 == 0) {
      if (piVar8 == (int *)0x0) {
        piVar8 = (int *)devm_kmalloc(lVar11,0x10,0xdc0);
        if (piVar8 == (int *)0x0) {
LAB_001009f4:
          uVar9 = 0xfffffff4;
        }
        else {
          *(int **)(param_1 + 0xa0) = piVar8;
          local_6c = 0;
          if ((lVar11 != 0) && (lVar10 = *(long *)(param_1 + 0x2f0), lVar10 != 0)) {
            lVar6 = of_get_next_child(lVar10,0);
            if (lVar6 == 0) {
              *piVar8 = 0;
            }
            else {
              iVar3 = 0;
              do {
                iVar3 = iVar3 + 1;
                lVar6 = of_get_next_child(lVar10,lVar6);
              } while (lVar6 != 0);
              *piVar8 = iVar3;
              if (iVar3 != 0) {
                printk(&DAT_00102c3a,"aw36515_parse_dt",iVar3);
                iVar3 = of_property_read_variable_u32_array(lVar10,"decouple",&local_6c,1,0);
                if (iVar3 < 0) {
                  printk(&DAT_0010258d,"aw36515_parse_dt");
                }
                lVar11 = devm_kmalloc(lVar11,(long)*piVar8 * 0x34,0xdc0);
                *(long *)(piVar8 + 2) = lVar11;
                if (lVar11 != 0) {
                  lVar11 = of_get_next_child(lVar10,0);
                  if (lVar11 != 0) {
                    iVar3 = 0;
                    do {
                      iVar4 = of_property_read_variable_u32_array
                                        (lVar11,&DAT_00102d13,
                                         *(long *)(piVar8 + 2) + (long)iVar3 * 0x34,1,0);
                      if (iVar4 < 0) {
LAB_00100a4c:
                        uVar9 = 0xffffffea;
                        goto LAB_001009f8;
                      }
                      lVar6 = (long)iVar3;
                      iVar4 = of_property_read_variable_u32_array
                                        (lVar11,&DAT_00102b52,
                                         *(long *)(piVar8 + 2) + lVar6 * 0x34 + 4,1,0);
                      if ((iVar4 < 0) ||
                         (iVar4 = of_property_read_variable_u32_array
                                            (lVar11,&DAT_00102cd2,
                                             *(long *)(piVar8 + 2) + lVar6 * 0x34 + 8,1,0),
                         uVar9 = s_flashlights_aw36515_0010285b._0_8_, iVar4 < 0))
                      goto LAB_00100a4c;
                      lVar6 = lVar6 * 0x34;
                      lVar1 = *(long *)(piVar8 + 2) + lVar6;
                      *(undefined8 *)(lVar1 + 0x14) = s_flashlights_aw36515_0010285b._8_8_;
                      *(undefined8 *)(lVar1 + 0xc) = uVar9;
                      *(undefined4 *)(lVar1 + 0x1c) = 0x353135;
                      *(int *)(*(long *)(piVar8 + 2) + lVar6 + 0x2c) = iVar3;
                      *(undefined4 *)(*(long *)(piVar8 + 2) + lVar6 + 0x30) = local_6c;
                      puVar2 = (undefined4 *)(*(long *)(piVar8 + 2) + lVar6);
                      printk(&DAT_00102d46,"aw36515_parse_dt",*puVar2,puVar2[1],puVar2[2],puVar2 + 3
                             ,puVar2[0xb],puVar2[0xc]);
                      iVar3 = iVar3 + 1;
                      lVar11 = of_get_next_child(lVar10,lVar11);
                    } while (lVar11 != 0);
                  }
                  goto LAB_00100644;
                }
                goto LAB_001009f4;
              }
            }
            printk(&DAT_00102919,"aw36515_parse_dt");
            goto LAB_00100644;
          }
          uVar9 = 0xffffffed;
        }
LAB_001009f8:
        uVar7 = *(undefined8 *)(aw36515_i2c_client + 0xb8);
        *(undefined8 *)(aw36515_i2c_client + 0xb8) = 0;
        kfree(uVar7);
      }
      else {
LAB_00100644:
        aw36515_work_ch1 = 0xfffffffe0;
        DAT_00101fd0 = &DAT_00101fd0;
        DAT_00101fd8 = &DAT_00101fd0;
        DAT_00101fe0 = aw36515_work_disable_ch1_cfi_jt;
        aw36515_work_ch2 = 0xfffffffe0;
        DAT_00102000 = &DAT_00102000;
        DAT_00102008 = &DAT_00102000;
        DAT_00102010 = aw36515_work_disable_ch2_cfi_jt;
        hrtimer_init(&aw36515_timer_ch1,1,1);
        DAT_00102050 = aw36515_timer_func_ch1_cfi_jt;
        hrtimer_init(&aw36515_timer_ch2,1,1);
        DAT_00102098 = aw36515_timer_func_ch2_cfi_jt;
        aw36515_timeout_ms = 0x6400000064;
        use_count = 0;
        if (*piVar8 == 0) {
          iVar3 = flashlight_dev_register("flashlights-aw36515",&aw36515_ops);
          if (iVar3 != 0) {
LAB_0010077c:
            uVar9 = 0xfffffff2;
            goto LAB_001009f8;
          }
        }
        else if (0 < *piVar8) {
          lVar10 = 0;
          lVar11 = 0;
          do {
            iVar3 = flashlight_dev_register_by_device_id
                              (*(long *)(piVar8 + 2) + lVar10,&aw36515_ops);
            if (iVar3 != 0) goto LAB_0010077c;
            lVar11 = lVar11 + 1;
            lVar10 = lVar10 + 0x34;
          } while (lVar11 < *piVar8);
        }
        uVar9 = 0;
      }
      goto LAB_00100a0c;
    }
    puVar5 = &DAT_001029b3;
  }
  else {
    puVar5 = &DAT_00102881;
  }
  printk(puVar5,"aw36515_probe");
  uVar9 = 0xffffffff;
LAB_00100a0c:
  if (___stack_chk_guard != local_68) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return uVar9;
}

