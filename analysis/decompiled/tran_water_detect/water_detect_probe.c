// water_detect_probe  entry=001005c4

ulong water_detect_probe(long param_1)

{
  long *plVar1;
  int iVar2;
  long *plVar3;
  undefined *puVar4;
  long lVar5;
  char *pcVar6;
  undefined8 *in_x18;
  ulong uVar7;
  undefined8 uVar8;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  printk(&DAT_001020f3,"water_detect_probe");
  plVar3 = (long *)devm_kmalloc(param_1 + 0x10,0x110,0xdc0);
  if (plVar3 == (long *)0x0) {
    uVar7 = 0xfffffff4;
    goto LAB_00100610;
  }
  *plVar3 = param_1;
  plVar3[1] = param_1 + 0x10;
  *(long **)(param_1 + 0xa8) = plVar3;
  __mutex_init(plVar3 + 0x18,"&info->thread_lock",&water_detect_probe___key_26);
  *(undefined1 *)(plVar3 + 7) = 0;
  *(undefined4 *)(plVar3 + 0x20) = 0xffffffff;
  uVar8 = *(undefined8 *)(plVar3[1] + 0x2e0);
  plVar1 = plVar3 + 0x20;
  iVar2 = of_property_read_variable_u32_array
                    (uVar8,"polling_interval",(undefined4 *)((long)plVar3 + 100),1,0);
  if (iVar2 < 0) {
    printk(&DAT_00101fc4,"water_detect_parse_dt",iVar2);
    *(undefined4 *)((long)plVar3 + 100) = 5;
  }
  iVar2 = of_property_read_variable_u32_array(uVar8,"scheme",plVar1,1,0);
  if (iVar2 < 0) {
    printk(&DAT_00101acf,"water_detect_parse_dt",iVar2);
    *(int *)plVar1 = 0;
LAB_001006ec:
    puVar4 = &DAT_0010197d;
    pcVar6 = "water_detect_probe";
    goto LAB_00100700;
  }
  if ((int)*plVar1 != 0) {
    if ((int)*plVar1 == 3) {
      iVar2 = of_get_named_gpio_flags(uVar8,"gpio_z",0,0);
      *(int *)((long)plVar3 + 0x10c) = iVar2;
      if (iVar2 < 0) {
        puVar4 = &DAT_00101c7c;
        pcVar6 = "water_detect_parse_dt";
        goto LAB_00100700;
      }
      iVar2 = gpio_request(iVar2,"gpio_z");
      if (iVar2 < 0) {
        puVar4 = &DAT_00101e2b;
        goto LAB_00100a98;
      }
      uVar8 = gpio_to_desc(*(undefined4 *)((long)plVar3 + 0x10c));
      iVar2 = gpiod_direction_output_raw(uVar8,0);
      if (iVar2 < 0) {
        printk(&DAT_00101c3e,"water_detect_parse_dt");
        goto LAB_001006ec;
      }
    }
    else {
      iVar2 = of_get_named_gpio_flags(uVar8,"gpio_x",0,0);
      *(int *)((long)plVar3 + 0x104) = iVar2;
      if (-1 < iVar2) {
        iVar2 = gpio_request(iVar2,"gpio_x");
        if (iVar2 < 0) {
          puVar4 = &DAT_00101cd9;
        }
        else {
          iVar2 = of_get_named_gpio_flags(uVar8,"gpio_y",0,0);
          *(int *)(plVar3 + 0x21) = iVar2;
          if (iVar2 < 0) {
            puVar4 = &DAT_001018d5;
            pcVar6 = "water_detect_parse_dt";
            goto LAB_00100700;
          }
          iVar2 = gpio_request(iVar2,"gpio_y");
          if (-1 < iVar2) goto LAB_00100704;
          puVar4 = &DAT_00101b16;
        }
LAB_00100a98:
        printk(puVar4,"water_detect_parse_dt",iVar2);
        goto LAB_001006ec;
      }
      puVar4 = &DAT_001020a3;
      pcVar6 = "water_detect_parse_dt";
LAB_00100700:
      printk(puVar4,pcVar6,iVar2);
    }
LAB_00100704:
    if ((int)*plVar1 == 1) {
      uVar8 = gpio_to_desc(*(undefined4 *)((long)plVar3 + 0x104));
      iVar2 = gpiod_direction_output_raw(uVar8,0);
      if (iVar2 < 0) {
        puVar4 = &DAT_00101d0d;
      }
      else {
        uVar8 = gpio_to_desc((int)plVar3[0x21]);
        iVar2 = gpiod_direction_output_raw(uVar8,0);
        if (-1 < iVar2) goto LAB_001007a0;
        puVar4 = &DAT_0010210f;
      }
      printk(puVar4,"wd_gpio_init");
    }
  }
LAB_001007a0:
  lVar5 = get_charger_by_name("primary_chg");
  plVar3[6] = lVar5;
  if (lVar5 == 0) {
    printk(&DAT_00101d3a,"water_detect_probe");
    uVar7 = 0xffffffed;
    goto LAB_00100610;
  }
  plVar3[5] = (long)"water_detect";
  uVar7 = tran_device_register("water_detect",plVar3[1],plVar3,&water_detect_ops);
  plVar3[2] = uVar7;
  if ((uVar7 == 0) || (0xfffffffffffff000 < uVar7)) {
    printk(&DAT_00101938,"water_detect_probe");
    uVar7 = 0xffffffed;
  }
  else {
    lVar5 = of_parse_phandle(*(undefined8 *)(plVar3[1] + 0x2e0),"bootmode",0);
    if (lVar5 == 0) {
      puVar4 = &DAT_00101a3f;
LAB_0010089c:
      printk(puVar4,"water_detect_probe");
    }
    else {
      lVar5 = of_get_property(lVar5,"atag,boot",0);
      if (lVar5 == 0) {
        puVar4 = &DAT_0010187b;
        goto LAB_0010089c;
      }
      if ((*(uint *)(lVar5 + 8) & 0xfffffffe) == 8) {
        *(undefined1 *)((long)plVar3 + 0xf4) = 1;
      }
    }
    register_cloudengine_notifier("1003000005",&DAT_00101b53,&wd_notifier_block);
    register_athena_notifier(&wd_tid_notifier);
    lVar5 = wakeup_source_register(0,"water detect seriver");
    plVar3[0x17] = lVar5;
    __init_waitqueue_head(plVar3 + 9,"&info->wait_que",&water_detect_probe___key_26);
    uVar7 = kthread_create_on_node
                      (water_detect_monitor_cfi_jt,plVar3,0xffffffff,"water_detect_serivce");
    if (uVar7 < 0xfffffffffffff001) {
      wake_up_process(uVar7);
      plVar3[0x16] = uVar7;
      printk(&DAT_001017f8,"wd_thread_hrtimer_init","wd_thread_hrtimer_init");
      hrtimer_init(plVar3 + 0xd,1,1);
      plVar3[0x12] = (long)wd_hrtimer_func_cfi_jt;
      printk(&DAT_00101b58,"water_detect_probe");
      uVar7 = 0;
      goto LAB_00100610;
    }
    plVar3[0x16] = uVar7;
    printk(&DAT_0010174e,"water_detect_probe","water_detect_probe",uVar7 & 0xffffffff);
  }
  tran_device_unregister(plVar3[2]);
LAB_00100610:
  return uVar7 & 0xffffffff;
}

