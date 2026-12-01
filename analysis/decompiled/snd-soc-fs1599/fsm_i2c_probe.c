// fsm_i2c_probe  entry=00107324

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int fsm_i2c_probe(long param_1)

{
  undefined4 *puVar1;
  char cVar2;
  uint uVar3;
  int iVar4;
  ulong uVar5;
  long *__s;
  undefined8 uVar6;
  undefined4 uVar7;
  undefined8 *in_x18;
  long lVar8;
  code *pcVar9;
  long lVar10;
  undefined8 unaff_x30;
  undefined2 local_50 [2];
  undefined2 local_4c [2];
  long local_48;
  
  *in_x18 = unaff_x30;
  local_48 = ___stack_chk_guard;
  lVar8 = *(long *)(param_1 + 0x18);
  pcVar9 = *(code **)(*(long *)(lVar8 + 0x10) + 0x20);
  __cfi_slowpath(0x6871e466cec98751,pcVar9);
  uVar5 = (*pcVar9)(lVar8);
  lVar8 = param_1 + 0x20;
  if ((uVar5 & 1) == 0) {
    _dev_err(lVar8,"check I2C_FUNC_I2C failed");
    iVar4 = -5;
    goto LAB_00107848;
  }
  __s = (long *)devm_kmalloc(lVar8,0x310,0xdc0);
  if (__s == (long *)0x0) {
    _dev_err(lVar8,"alloc memory fialed");
    iVar4 = -0xc;
    goto LAB_00107848;
  }
  memset(__s,0,0x310);
  __mutex_init(__s + 0x37,"&fsm_dev->i2c_lock",&g_fsm_fw_init);
  *__s = param_1;
  lVar10 = *(long *)(param_1 + 0x300);
  if (lVar10 == 0) {
LAB_001074ac:
    _dev_err(lVar8,"failed to parse DTS node");
  }
  else {
    uVar3 = of_get_named_gpio_flags(lVar10,"fsm,rst-gpio",0,0);
    *(uint *)(__s + 0x5d) = uVar3;
    if ((uVar3 < 0x200) && (iVar4 = devm_gpio_request_one(lVar8,uVar3,0,"FS16XX_RST"), iVar4 != 0))
    goto LAB_001074ac;
    uVar3 = of_get_named_gpio_flags(lVar10,"fsm,irq-gpio",0,0);
    *(uint *)((long)__s + 0x2ec) = uVar3;
    if ((uVar3 < 0x200) && (iVar4 = devm_gpio_request_one(lVar8,uVar3,0,"FS16XX_IRQ"), iVar4 != 0))
    goto LAB_001074ac;
    puVar1 = (undefined4 *)((long)__s + 0x2fc);
    iVar4 = of_property_read_variable_u32_array(lVar10,"fsm,re25-dft",puVar1,1,0);
    if (iVar4 < 0) {
      uVar7 = 0;
      *puVar1 = 0;
    }
    else {
      uVar7 = *puVar1;
    }
    printk(&DAT_00109da1,"fsm_parse_dts",uVar7);
  }
  if ((DAT_00108be0._1_1_ >> 2 & 1) == 0) {
    if (*(uint *)(__s + 0x5d) < 0x200) {
      uVar6 = gpio_to_desc();
      gpiod_set_raw_value(uVar6,0);
      usleep_range(10000,0x2711);
      uVar6 = gpio_to_desc((int)__s[0x5d]);
      gpiod_set_raw_value(uVar6,1);
      usleep_range(1000,0x3e9);
    }
    mutex_lock(&g_fsm_mutex);
    local_50[0] = 0;
    *(undefined1 *)((long)__s + 0x2c9) = *(undefined1 *)(*__s + 2);
    iVar4 = fsm_i2c_reg_read(__s,1,local_50);
    if (iVar4 == 0) {
      cVar2 = (char)local_50[0];
joined_r0x001075c8:
      if (cVar2 == '!') {
        iVar4 = fsm_i2c_reg_write(__s,0x10,2);
        if (iVar4 != 0) {
          printk(&DAT_00109133,"fsm_reg_write",*(undefined1 *)((long)__s + 0x2c9),0x10,2,iVar4);
        }
        usleep_range(15000,0x3a99);
      }
    }
    else {
      local_50[0] = 0;
      printk(&DAT_0010a0d9,"fsm_reg_read",*(undefined1 *)((long)__s + 0x2c9),1,0,iVar4);
      if (*(char *)((long)__s + 0x2c9) != '4') {
        *(undefined2 *)(*__s + 2) = 0x34;
        local_4c[0] = 0;
        iVar4 = fsm_i2c_reg_read(__s,1,local_4c);
        if (iVar4 == 0) {
          cVar2 = (char)local_4c[0];
          goto joined_r0x001075c8;
        }
        local_4c[0] = 0;
        printk(&DAT_0010a0d9,"fsm_reg_read",*(undefined1 *)((long)__s + 0x2c9),1,0,iVar4);
      }
    }
    *(ushort *)(*__s + 2) = (ushort)*(byte *)((long)__s + 0x2c9);
    *(ushort *)(__s + 0x59) = (ushort)*(byte *)(__s + 0x59);
    mutex_unlock(&g_fsm_mutex);
  }
  iVar4 = fsm_probe(__s,*(undefined2 *)(param_1 + 2));
  if (iVar4 == 0) {
    *(uint *)(__s + 0x5e) = g_fsm_config - 1;
    *(long **)(param_1 + 0xb8) = __s;
    printk(&DAT_00109c4c,"fsm_i2c_probe",*(undefined1 *)((long)__s + 0x2c9));
    lVar10 = alloc_workqueue(&DAT_001092b4,0xe000a,1,"fs16xx");
    __s[3] = lVar10;
    __s[0x15] = 0xfffffffe0;
    __s[0x16] = (long)(__s + 0x16);
    __s[0x17] = (long)(__s + 0x16);
    __s[0x18] = (long)fsm_work_monitor_cfi_jt;
    init_timer_key(__s + 0x1b,delayed_work_timer_fn_cfi_jt,0x200000,0,0);
    __s[0x26] = 0xfffffffe0;
    __s[0x27] = (long)(__s + 0x27);
    __s[0x28] = (long)(__s + 0x27);
    __s[0x29] = (long)fsm_work_interrupt_cfi_jt;
    init_timer_key(__s + 0x2c,delayed_work_timer_fn_cfi_jt,0x200000,0,0);
    lVar10 = *__s;
    if (lVar10 != 0) {
      *(undefined4 *)(__s + 0x3d) = 0xffffffff;
      if (((*(byte *)((long)__s + 0x2e6) >> 1 & 1) == 0) || (0x1ff < *(uint *)((long)__s + 0x2ec)))
      {
        printk(&DAT_00109659,"fsm_request_irq",*(undefined1 *)((long)__s + 0x2c9));
      }
      else {
        gpio_to_desc();
        iVar4 = gpiod_to_irq();
        lVar10 = lVar10 + 0x20;
        *(int *)(__s + 0x3d) = iVar4;
        if (iVar4 < 1) {
          _dev_err(lVar10,"invalid irq %d\n");
        }
        else {
          iVar4 = devm_request_threaded_irq
                            (lVar10,iVar4,0,fsm_irq_hander_cfi_jt,0x2002,"fs16xx",__s);
          if (iVar4 == 0) {
            disable_irq((int)__s[0x3d]);
          }
          else {
            _dev_err(lVar10,"failed to request IRQ %d: %d\n",(int)__s[0x3d],iVar4);
          }
        }
      }
    }
    if ((int)__s[0x5e] == 0) {
      if ((lVar8 == 0) || (g_fsm_pdev == 0)) {
        g_fsm_pdev = lVar8;
      }
      if ((DAT_00108c78 == 0) && (iVar4 = misc_register(&g_fsm_misc), iVar4 != 0)) {
        DAT_00108c78 = 0;
        printk(&DAT_00109b17,"fsm_misc_init",iVar4);
      }
    }
    _dev_info(lVar8,"i2c probe completed");
    iVar4 = 0;
  }
  else {
    _dev_err(lVar8,"detect device failed");
    if (*(uint *)(__s + 0x5d) < 0x200) {
      devm_gpio_free(lVar8);
    }
    if (*(uint *)((long)__s + 0x2ec) < 0x200) {
      devm_gpio_free(lVar8);
    }
    devm_kfree(lVar8,__s);
  }
LAB_00107848:
  if (___stack_chk_guard != local_48) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return iVar4;
}

