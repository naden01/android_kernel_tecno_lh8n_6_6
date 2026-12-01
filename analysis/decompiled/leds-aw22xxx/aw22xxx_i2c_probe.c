// aw22xxx_i2c_probe  entry=0010024c

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int aw22xxx_i2c_probe(long param_1)

{
  long lVar1;
  int iVar2;
  undefined4 uVar3;
  ulong uVar4;
  long *plVar5;
  undefined *puVar6;
  char *pcVar7;
  undefined8 *in_x18;
  long lVar8;
  long lVar9;
  code *pcVar10;
  uint *puVar11;
  undefined8 unaff_x30;
  char local_74 [4];
  undefined1 local_70 [4];
  byte local_6c [4];
  long local_68;
  
  *in_x18 = unaff_x30;
  lVar1 = param_1 + 0x20;
  local_68 = ___stack_chk_guard;
  lVar9 = *(long *)(param_1 + 0x300);
  printk(&DAT_00105385,"aw22xxx_i2c_probe");
  lVar8 = *(long *)(param_1 + 0x18);
  pcVar10 = *(code **)(*(long *)(lVar8 + 0x10) + 0x20);
  __cfi_slowpath(0x6871e466cec98751,pcVar10);
  uVar4 = (*pcVar10)(lVar8);
  if ((uVar4 & 1) == 0) {
    _dev_err(lVar1,"check_functionality failed\n");
    iVar2 = -5;
    goto LAB_001002e8;
  }
  plVar5 = (long *)devm_kmalloc(lVar1,0x338,0xdc0);
  if (plVar5 == (long *)0x0) {
    iVar2 = -0xc;
    goto LAB_001002e8;
  }
  *plVar5 = param_1;
  plVar5[1] = lVar1;
  *(long **)(param_1 + 0xb8) = plVar5;
  __mutex_init(plVar5 + 0x58,"&aw22xxx->cfg_lock",0x100000);
  if (lVar9 == 0) {
    plVar5[0x5e] = -1;
LAB_00100378:
    puVar11 = (uint *)((long)plVar5 + 0x2f4);
    aw22xxx_hw_reset(plVar5);
    local_74[0] = '\0';
    aw22xxx_i2c_write(plVar5,0xff,0);
    aw22xxx_i2c_write(plVar5,1,0x55);
    msleep(2);
    iVar2 = aw22xxx_i2c_read(plVar5,1,local_74);
    if (iVar2 < 0) {
LAB_001003c4:
      _dev_err(plVar5[1],"%s: failed to read register AW22XXX_REG_ID: %d\n","aw22xxx_read_chipid");
      iVar2 = -5;
LAB_001003e0:
      _dev_err(lVar1,"%s: aw22xxx_read_chipid failed ret=%d\n","aw22xxx_i2c_probe",iVar2);
    }
    else {
      if (local_74[0] != 'v') {
        printk(&DAT_00105ea6,"aw22xxx_read_chipid",local_74[0],iVar2);
        msleep(1);
        iVar2 = aw22xxx_i2c_read(plVar5,1,local_74);
        if (iVar2 < 0) goto LAB_001003c4;
        if (local_74[0] == 'v') goto LAB_00100438;
        printk(&DAT_00105ea6,"aw22xxx_read_chipid",local_74[0],iVar2);
        msleep(1);
        iVar2 = -0x16;
        goto LAB_001003e0;
      }
LAB_00100438:
      printk(&DAT_00105b72,"aw22xxx_read_chipid",local_74[0],iVar2);
      aw22xxx_i2c_read(plVar5,0,local_74);
      if (local_74[0] == '\'') {
        *(undefined1 *)((long)plVar5 + 0x2f9) = 2;
        puVar6 = &DAT_00105392;
LAB_001005e0:
        printk(puVar6,"aw22xxx_read_chipid");
      }
      else {
        if (local_74[0] == '\x18') {
          puVar6 = &DAT_00105ff2;
          *(undefined1 *)((long)plVar5 + 0x2f9) = 1;
          goto LAB_001005e0;
        }
        printk(&DAT_00105c91,"aw22xxx_read_chipid");
      }
      if ((*puVar11 < 0x200) && ((*(byte *)(plVar5 + 0x5f) & 1) == 0)) {
        printk(&DAT_00105385,"aw22xxx_interrupt_setup");
        local_70[0] = 0;
        printk(&DAT_00105385,"aw22xxx_interrupt_clear");
        aw22xxx_i2c_read(plVar5,10,local_70);
        printk(&DAT_00105a28,"aw22xxx_interrupt_clear",local_70[0]);
        local_6c[0] = 0;
        aw22xxx_i2c_read(plVar5,9,local_6c);
        aw22xxx_i2c_write(plVar5,9,local_6c[0] | 1);
        gpio_to_desc(*(undefined4 *)((long)plVar5 + 0x2f4));
        uVar3 = gpiod_to_irq();
        iVar2 = devm_request_threaded_irq(lVar1,uVar3,0,aw22xxx_irq_cfi_jt,0x2002,"aw22xxx",plVar5);
        if (iVar2 == 0) goto LAB_00100724;
        gpio_to_desc(*puVar11);
        uVar3 = gpiod_to_irq();
        _dev_err(lVar1,"%s: failed to request IRQ %d: %d\n","aw22xxx_i2c_probe",uVar3,iVar2);
      }
      else {
        _dev_info(lVar1,"%s skipping IRQ registration\n","aw22xxx_i2c_probe");
        *(byte *)(plVar5 + 0x5f) = *(byte *)(plVar5 + 0x5f) | 1;
LAB_00100724:
        *(long **)(param_1 + 0xb8) = plVar5;
        printk(&DAT_00105385,"aw22xxx_parse_led_cdev");
        lVar8 = of_get_next_child(lVar9,0);
        if (lVar8 != 0) {
          do {
            iVar2 = of_property_read_string(lVar8,"aw22xxx,name",plVar5 + 2);
            if (iVar2 < 0) {
              lVar8 = plVar5[1];
              pcVar7 = "Failure reading led name, ret = %d\n";
              goto LAB_00100908;
            }
            iVar2 = of_property_read_variable_u32_array
                              (lVar8,"aw22xxx,imax",(long)plVar5 + 0x2fc,1,0);
            if (iVar2 < 0) {
              lVar8 = plVar5[1];
              pcVar7 = "Failure reading imax, ret = %d\n";
              goto LAB_00100908;
            }
            iVar2 = of_property_read_variable_u32_array(lVar8,"aw22xxx,brightness",plVar5 + 3,1,0);
            if (iVar2 < 0) {
              lVar8 = plVar5[1];
              pcVar7 = "Failure reading brightness, ret = %d\n";
              goto LAB_00100908;
            }
            iVar2 = of_property_read_variable_u32_array
                              (lVar8,"aw22xxx,max_brightness",(long)plVar5 + 0x1c,1,0);
            if (iVar2 < 0) {
              lVar8 = plVar5[1];
              pcVar7 = "Failure reading max brightness, ret = %d\n";
              goto LAB_00100908;
            }
            lVar8 = of_get_next_child(lVar9,lVar8);
          } while (lVar8 != 0);
        }
        plVar5[0x37] = 0xfffffffe0;
        plVar5[0x38] = (long)(plVar5 + 0x38);
        plVar5[0x3d] = 0xfffffffe0;
        plVar5[0x39] = (long)(plVar5 + 0x38);
        plVar5[0x3a] = (long)aw22xxx_brightness_work_cfi_jt;
        plVar5[0x3e] = (long)(plVar5 + 0x3e);
        plVar5[0x3f] = (long)(plVar5 + 0x3e);
        plVar5[0x40] = (long)aw22xxx_task_work_cfi_jt;
        plVar5[6] = (long)aw22xxx_set_brightness_cfi_jt;
        iVar2 = led_classdev_register_ext(plVar5[1],plVar5 + 2,0);
        if (iVar2 == 0) {
          iVar2 = sysfs_create_group(plVar5[0xc],&aw22xxx_attribute_group);
          if (iVar2 != 0) {
            _dev_err(plVar5[1],"led sysfs ret: %d\n",iVar2);
            led_classdev_unregister(plVar5 + 2);
          }
        }
        else {
          lVar8 = plVar5[1];
          pcVar7 = "unable to register led ret=%d\n";
LAB_00100908:
          _dev_err(lVar8,pcVar7,iVar2);
        }
        iVar2 = device_create_file(lVar1,&dev_attr_tran_led_cmd);
        lVar8 = kobject_create_and_add(&DAT_001057a5,0);
        if (lVar8 == 0) {
          pcVar7 = "%s:sysfs_create_group fail";
        }
        else {
          iVar2 = sysfs_create_link(lVar8,lVar1,&DAT_001057a5);
          if (-1 < iVar2) {
            *(undefined4 *)((long)plVar5 + 0x32c) = 0;
            *(undefined4 *)(plVar5 + 0x66) = 0;
            hrtimer_init(plVar5 + 0x4f,1,1);
            plVar5[0x54] = (long)aw22xxx_fw_timer_func_cfi_jt;
            plVar5[0x43] = 0xfffffffe0;
            plVar5[0x44] = (long)(plVar5 + 0x44);
            plVar5[0x45] = (long)(plVar5 + 0x44);
            plVar5[0x49] = 0xfffffffe0;
            plVar5[0x46] = (long)aw22xxx_fw_work_routine_cfi_jt;
            plVar5[0x4a] = (long)(plVar5 + 0x4a);
            plVar5[0x4b] = (long)(plVar5 + 0x4a);
            plVar5[0x4c] = (long)aw22xxx_cfg_work_routine_cfi_jt;
            hrtimer_start_range_ns(plVar5 + 0x4f,2000000000,0,1);
            printk(&DAT_00105945,"aw22xxx_i2c_probe");
            iVar2 = 0;
            goto LAB_001002e8;
          }
          pcVar7 = "%s : sysfs_create_link failed\n";
        }
        _dev_err(lVar1,pcVar7,"aw22xxx_i2c_probe");
        gpio_to_desc(*(undefined4 *)((long)plVar5 + 0x2f4));
        uVar3 = gpiod_to_irq();
        devm_free_irq(lVar1,uVar3,plVar5);
      }
    }
    devm_gpio_free(lVar1,(int)plVar5[0x5e]);
    devm_gpio_free(lVar1,*puVar11);
  }
  else {
    iVar2 = of_get_named_gpio_flags(lVar9,"reset-gpio",0,0);
    *(int *)(plVar5 + 0x5e) = iVar2;
    if (iVar2 < 0) {
      pcVar7 = "%s: no reset gpio provided, will not HW reset device\n";
LAB_001004c4:
      _dev_err(lVar1,pcVar7,"aw22xxx_parse_dt");
      _dev_err(lVar1,"%s: failed to parse device tree node\n","aw22xxx_i2c_probe");
      iVar2 = -1;
    }
    else {
      _dev_info(lVar1,"%s: reset gpio provided ok\n","aw22xxx_parse_dt");
      iVar2 = of_get_named_gpio_flags(lVar9,"irq-gpio",0,0);
      *(int *)((long)plVar5 + 0x2f4) = iVar2;
      if (iVar2 < 0) {
        pcVar7 = "%s: no irq gpio provided, will not suppport intterupt\n";
        goto LAB_001004c4;
      }
      _dev_info(lVar1,"%s: irq gpio provided ok\n","aw22xxx_parse_dt");
      if ((*(uint *)(plVar5 + 0x5e) < 0x200) &&
         (iVar2 = devm_gpio_request_one(lVar1,*(uint *)(plVar5 + 0x5e),0,"aw22xxx_rst"), iVar2 != 0)
         ) {
        pcVar7 = "%s: rst request failed\n";
      }
      else {
        if ((0x1ff < *(uint *)((long)plVar5 + 0x2f4)) ||
           (iVar2 = devm_gpio_request_one(lVar1,*(uint *)((long)plVar5 + 0x2f4),1,"aw22xxx_int"),
           iVar2 == 0)) goto LAB_00100378;
        pcVar7 = "%s: int request failed\n";
      }
      _dev_err(lVar1,pcVar7,"aw22xxx_i2c_probe");
    }
  }
  devm_kfree(lVar1,plVar5);
LAB_001002e8:
  if (___stack_chk_guard != local_68) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return iVar2;
}

