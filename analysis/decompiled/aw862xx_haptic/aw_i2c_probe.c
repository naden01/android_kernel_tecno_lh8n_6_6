// aw_i2c_probe  entry=0010b26c

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int aw_i2c_probe(long param_1)

{
  long *plVar1;
  bool bVar2;
  int iVar3;
  uint uVar4;
  undefined4 uVar5;
  ulong uVar6;
  long lVar7;
  undefined8 *puVar8;
  undefined *puVar9;
  undefined2 *puVar10;
  long *plVar11;
  char *pcVar12;
  undefined8 uVar13;
  undefined **ppuVar14;
  char cVar15;
  undefined8 *in_x18;
  long lVar16;
  code *pcVar17;
  uint *puVar18;
  long lVar19;
  long lVar20;
  long lVar21;
  byte bVar22;
  undefined1 *puVar23;
  undefined8 unaff_x30;
  uint *local_a0;
  undefined2 local_98;
  undefined1 local_94 [4];
  undefined2 local_90;
  undefined6 uStack_8e;
  undefined1 *local_88;
  undefined2 local_80;
  undefined6 uStack_7e;
  ulong local_78;
  long local_70;
  
  *in_x18 = unaff_x30;
  local_70 = ___stack_chk_guard;
  lVar19 = *(long *)(param_1 + 0x300);
  printk(&DAT_00117f6f,"haptic_nv",0xe8b,"aw_i2c_probe");
  lVar16 = *(long *)(param_1 + 0x18);
  pcVar17 = *(code **)(*(long *)(lVar16 + 0x10) + 0x20);
  __cfi_slowpath(0x6871e466cec98751,pcVar17);
  uVar6 = (*pcVar17)(lVar16);
  if ((uVar6 & 1) == 0) {
    printk(&DAT_001174c9,"haptic_nv",0xe8d,"aw_i2c_probe");
    iVar3 = -5;
    goto LAB_0010b324;
  }
  lVar16 = param_1 + 0x20;
  lVar7 = devm_kmalloc(lVar16,0x8d8,0xdc0);
  if ((lVar7 == 0) ||
     (puVar8 = (undefined8 *)devm_input_allocate_device(lVar16), puVar8 == (undefined8 *)0x0)) {
    iVar3 = -0xc;
    goto LAB_0010b324;
  }
  *(long *)(lVar7 + 0x2f0) = lVar16;
  *(long *)(lVar7 + 0x370) = param_1;
  *(long *)(param_1 + 0xb8) = lVar7;
  if (lVar19 == 0) {
    *(undefined4 *)(lVar7 + 0x48) = 0xffffffff;
    *(undefined4 *)(lVar7 + 0x38) = 0xffffffff;
LAB_0010b3b8:
    local_a0 = (uint *)(lVar7 + 0x48);
    puVar18 = (uint *)(lVar7 + 0x38);
    iVar3 = of_property_read_variable_u32_array(lVar19,"aw862xx_i2c_addr",lVar7 + 0x9c,1,0);
    if (iVar3 < 0) {
      puVar9 = &DAT_00118e11;
      uVar13 = 0x124;
    }
    else {
      puVar9 = &DAT_0011762f;
      uVar13 = 0x126;
    }
    printk(puVar9,"haptic_nv",uVar13,"parse_dts_i2c_addr");
    local_98 = 0;
    bVar22 = 0;
    do {
      printk(&DAT_00117f6f,"haptic_nv",299,"hw_reset");
      if (*local_a0 < 0x200) {
        uVar13 = gpio_to_desc();
        gpiod_set_raw_value_cansleep(uVar13,0);
        usleep_range(1000,2000);
        uVar13 = gpio_to_desc(*local_a0);
        gpiod_set_raw_value_cansleep(uVar13,1);
        usleep_range(8000,0x2134);
      }
      else {
        printk(&DAT_00119909,"haptic_nv",0x132,"hw_reset");
      }
      iVar3 = read_chipid(lVar7,&local_98,0);
      if (iVar3 < 0) {
        *(short *)(*(long *)(lVar7 + 0x370) + 2) = (short)*(undefined4 *)(lVar7 + 0x9c);
        printk(&DAT_00118b6a,"haptic_nv",0x167,"parse_chipid",
               *(undefined2 *)(*(long *)(lVar7 + 0x370) + 2));
        iVar3 = read_chipid(lVar7,&local_98,1);
        if (iVar3 < 0) break;
      }
      if ((char)local_98 == '\0') {
        local_94[0] = 100;
        lVar20 = *(long *)(lVar7 + 0x370);
        local_88 = local_94;
        _local_90 = CONCAT62(0x10000,*(undefined2 *)(lVar20 + 2));
        _local_80 = CONCAT62(0x10001,*(undefined2 *)(lVar20 + 2));
        local_78 = (ulong)&local_98 | 1;
        iVar3 = i2c_transfer(*(undefined8 *)(lVar20 + 0x18),&local_90,2);
        if (iVar3 < 0) {
          uVar13 = 0x6b;
          puVar9 = &DAT_0011a4f1;
LAB_0010b700:
          printk(puVar9,"haptic_nv",uVar13,"haptic_nv_i2c_reads",local_94[0]);
        }
        else if (iVar3 != 2) {
          uVar13 = 0x6f;
          puVar9 = &DAT_0011a298;
          goto LAB_0010b700;
        }
        if ((local_98 & 0x4100) == 0) {
          puVar9 = &DAT_001172c0;
          uVar13 = 0x180;
          *(undefined4 *)(lVar7 + 0x28) = 2;
        }
        else {
          if ((local_98._1_1_ & 0x41) != 1) {
            uVar13 = 0x183;
            goto LAB_0010b4f4;
          }
          *(undefined4 *)(lVar7 + 0x28) = 1;
          puVar9 = &DAT_0011a151;
          uVar13 = 0x17b;
        }
LAB_0010b90c:
        printk(puVar9,"haptic_nv",uVar13,"parse_chipid");
        printk(&DAT_00117f6f,"haptic_nv",0x13a,"sw_reset");
        puVar10 = (undefined2 *)kmem_cache_alloc_trace(_memstart_addr,0xcc0,2);
        uVar13 = *(undefined8 *)(lVar7 + 0x370);
        *puVar10 = 0xaa00;
        iVar3 = i2c_transfer_buffer_flags(uVar13,puVar10,2,0);
        if (iVar3 < 0) {
          printk(&DAT_00118375,"haptic_nv",0x81,"haptic_nv_i2c_writes",0);
        }
        kfree(puVar10);
        usleep_range(2000,0x9c4);
        iVar3 = *(int *)(lVar7 + 0x28);
        if (iVar3 - 1U < 3) {
          *(undefined2 *)(lVar7 + 4) = 0x101;
          *(undefined1 *)(lVar7 + 9) = 0x13;
          *(undefined ***)(lVar7 + 0x8a0) = &aw8622x_dts_name;
          *(undefined4 *)(lVar7 + 0x8c) = 1;
          *(char **)(lVar7 + 0x20) = aw862xx_rtp_name;
          *(undefined4 *)(lVar7 + 0x7c) = 4;
          *(undefined8 *)(lVar7 + 0xa8) = 11000000;
          *(undefined4 *)(lVar7 + 0x98) = 0x32;
          if (2 < iVar3 - 1U) {
            printk(&DAT_0011aca3,"haptic_nv",0x1ea,"func_ptr_init");
            puVar9 = &UNK_0011aa54;
            uVar13 = 0xecf;
LAB_0010bdc0:
            iVar3 = -0x16;
            goto LAB_0010bdf4;
          }
          ppuVar14 = &aw862xx_func_list;
        }
        else if (iVar3 == 4) {
          ppuVar14 = &aw862xx_func_list;
          *(undefined2 *)(lVar7 + 4) = 0;
          *(undefined8 *)(lVar7 + 0x20) = 0;
          *(undefined4 *)(lVar7 + 0x7c) = 0;
          *(undefined8 *)(lVar7 + 0xa8) = 0;
          *(undefined4 *)(lVar7 + 0x98) = 0;
          *(undefined ***)(lVar7 + 0x8a0) = &aw86214_dts_name;
          *(undefined1 *)(lVar7 + 9) = 0x10;
          *(undefined4 *)(lVar7 + 0x8c) = 2;
        }
        else {
          if (iVar3 != 5) {
            printk(&DAT_0011aca3,"haptic_nv",0x1cd,"chip_private_init");
            puVar9 = &DAT_00119149;
            uVar13 = 0xec9;
            goto LAB_0010bdc0;
          }
          *(undefined2 *)(lVar7 + 4) = 0x101;
          *(undefined ***)(lVar7 + 0x8a0) = &aw8624_dts_name;
          *(undefined1 *)(lVar7 + 9) = 0x11;
          *(char **)(lVar7 + 0x20) = aw8624_rtp_name;
          *(undefined4 *)(lVar7 + 0x7c) = 4;
          *(undefined4 *)(lVar7 + 0x98) = 0x19;
          *(undefined4 *)(lVar7 + 0x8c) = 0;
          *(undefined8 *)(lVar7 + 0xa8) = 5100000;
          ppuVar14 = &aw8624_func_list;
        }
        pcVar17 = (code *)*ppuVar14;
        plVar1 = (long *)(lVar7 + 0x388);
        *plVar1 = (long)ppuVar14;
        if (5 < ((ulong)(pcVar17 + -0x1148c0) >> 3 | (long)pcVar17 << 0x3d)) {
          __cfi_slowpath(0x2afca5cad8734755,pcVar17);
        }
        iVar3 = (*pcVar17)(lVar7);
        if (iVar3 < 0) {
          puVar9 = &DAT_0011917a;
          uVar13 = 0xed5;
          goto LAB_0010bdf4;
        }
        lVar20 = *(long *)(lVar7 + 0x8a0);
        plVar11 = (long *)devm_kmalloc(*(undefined8 *)(lVar7 + 0x2f0),0x10,0xdc0);
        if (plVar11 == (long *)0x0) goto LAB_0010bbac;
        if (*(char *)(lVar7 + 9) == '\0') goto LAB_0010bb98;
        uVar6 = 0;
        puVar23 = (undefined1 *)(lVar20 + 8);
        goto LAB_0010bf34;
      }
      if ((char)local_98 == '\x01') {
        local_94[0] = 100;
        lVar20 = *(long *)(lVar7 + 0x370);
        local_88 = local_94;
        _local_90 = CONCAT62(0x10000,*(undefined2 *)(lVar20 + 2));
        _local_80 = CONCAT62(0x10001,*(undefined2 *)(lVar20 + 2));
        local_78 = (ulong)&local_98 | 1;
        iVar3 = i2c_transfer(*(undefined8 *)(lVar20 + 0x18),&local_90,2);
        if (iVar3 < 0) {
          uVar13 = 0x6b;
          puVar9 = &DAT_0011a4f1;
LAB_0010b4cc:
          printk(puVar9,"haptic_nv",uVar13,"haptic_nv_i2c_reads",local_94[0]);
        }
        else if (iVar3 != 2) {
          uVar13 = 0x6f;
          puVar9 = &DAT_0011a298;
          goto LAB_0010b4cc;
        }
        if (((local_98._1_1_ ^ 0xff) & 0x41) == 0) {
          *(undefined4 *)(lVar7 + 0x28) = 4;
          puVar9 = &DAT_00117cdd;
          uVar13 = 0x18d;
          goto LAB_0010b90c;
        }
        uVar13 = 400;
LAB_0010b4f4:
        puVar9 = &DAT_0011aed0;
      }
      else {
        if ((char)local_98 == '$') {
          *(undefined4 *)(lVar7 + 0x28) = 5;
          puVar9 = &DAT_00118734;
          uVar13 = 0x171;
          goto LAB_0010b90c;
        }
        uVar13 = 0x195;
        puVar9 = &DAT_0011a67a;
      }
      printk(puVar9,"haptic_nv",uVar13,"parse_chipid");
      usleep_range(2000,0x9c4);
      bVar2 = bVar22 < 4;
      bVar22 = bVar22 + 1;
    } while (bVar2);
    iVar3 = -0x16;
    printk(&DAT_0011aefe,"haptic_nv",0xec1,"aw_i2c_probe",0xffffffea);
    goto LAB_0010bdf8;
  }
  iVar3 = of_get_named_gpio_flags(lVar19,"reset-gpio",0,0);
  *(int *)(lVar7 + 0x48) = iVar3;
  if (-1 < iVar3) {
    printk(&DAT_0011a2d6,"haptic_nv",0x10e,"parse_dt_gpio",iVar3);
    uVar4 = of_get_named_gpio_flags(lVar19,"irq-gpio",0,0);
    *(uint *)(lVar7 + 0x38) = uVar4;
    if (-1 < (int)uVar4) {
      printk(&DAT_00119d1d,"haptic_nv",0x115,"parse_dt_gpio",uVar4);
    }
    else {
      printk(&DAT_00119122,"haptic_nv",0x112,"parse_dt_gpio");
    }
    *(bool *)(lVar7 + 3) = -1 < (int)uVar4;
    if ((*(uint *)(lVar7 + 0x48) < 0x200) &&
       (iVar3 = devm_gpio_request_one(lVar16,*(uint *)(lVar7 + 0x48),0,"awinic_rst"), iVar3 != 0)) {
      printk(&DAT_00118ded,"haptic_nv",0xeaf,"aw_i2c_probe");
      goto LAB_0010be24;
    }
    uVar4 = *(uint *)(lVar7 + 0x38);
    if ((0x1ff < uVar4) || (iVar3 = devm_gpio_request_one(lVar16,uVar4,1,"awinic_int"), iVar3 == 0))
    goto LAB_0010b3b8;
    printk(&DAT_001174f5,"haptic_nv",0xeb8,"aw_i2c_probe");
    goto LAB_0010be0c;
  }
  printk(&DAT_001192e9,"haptic_nv",0x10b,"parse_dt_gpio");
  printk(&DAT_00119a8d,"haptic_nv",0xea3,"aw_i2c_probe");
  iVar3 = -1;
  goto LAB_0010be24;
LAB_0010bf34:
  do {
    switch(*puVar23) {
    case 0:
      lVar20 = lVar7 + 0x550;
      break;
    case 1:
      lVar20 = lVar7 + 0x558;
      break;
    case 2:
      lVar20 = lVar7 + 0x5d0;
      break;
    case 3:
      lVar20 = lVar7 + 0x5dc;
      break;
    case 4:
      lVar20 = lVar7 + 0x6f8;
      break;
    case 5:
      lVar20 = lVar7 + 0x564;
      break;
    case 6:
      lVar20 = lVar7 + 0x560;
      break;
    case 7:
      lVar20 = lVar7 + 0x5d4;
      break;
    case 8:
      lVar20 = lVar7 + 0x5d8;
      break;
    case 9:
      lVar20 = lVar7 + 0x568;
      break;
    case 10:
      lVar20 = lVar7 + 0x56c;
      break;
    case 0xb:
      lVar20 = lVar7 + 0x6e4;
      break;
    case 0xc:
      cVar15 = (char)plVar11[1];
      *plVar11 = lVar7 + 0x6f4;
      iVar3 = 1;
      *(undefined4 *)((long)plVar11 + 0xc) = 1;
      if (cVar15 == '\0') goto LAB_0010bf20;
      lVar20 = lVar7 + 0x6f4;
      goto LAB_0010c0d0;
    case 0xd:
      lVar20 = lVar7 + 0x6f0;
      break;
    case 0xe:
      lVar20 = lVar7 + 0x6e8;
      break;
    case 0xf:
      lVar20 = lVar7 + 0x6dc;
      break;
    case 0x10:
      lVar20 = lVar7 + 0x6e0;
      break;
    case 0x11:
      lVar20 = lVar7 + 0x554;
      break;
    case 0x12:
      lVar20 = lVar7 + 0x6ec;
      break;
    case 0x13:
      lVar20 = lVar7 + 0x55c;
      break;
    default:
      *(undefined1 *)(plVar11 + 1) = 0;
      goto LAB_0010bf20;
    case 0x19:
      cVar15 = '\x03';
      iVar3 = 1;
      *plVar11 = lVar7 + 0x54c;
      lVar20 = lVar7 + 0x54c;
      goto LAB_0010c0c8;
    case 0x1f:
      iVar3 = 2;
      *plVar11 = lVar7 + 0x650;
      lVar20 = lVar7 + 0x650;
      goto LAB_0010c028;
    case 0x20:
      lVar20 = lVar7 + 0x708;
      goto LAB_0010c1a8;
    case 0x21:
      iVar3 = *(int *)(lVar7 + 0x28);
      *plVar11 = lVar7 + 0x57c;
      if (iVar3 != 5) {
        iVar3 = 0x15;
      }
      lVar20 = lVar7 + 0x57c;
LAB_0010c028:
      cVar15 = '\x02';
      goto LAB_0010c0c8;
    case 0x22:
      lVar20 = lVar7 + 0x640;
      goto LAB_0010c1a8;
    case 0x23:
      cVar15 = '\x02';
      iVar3 = 3;
      *plVar11 = lVar7 + 0x570;
      lVar20 = lVar7 + 0x570;
      goto LAB_0010c0c8;
    case 0x24:
      lVar20 = lVar7 + 0x6cc;
LAB_0010c1a8:
      *plVar11 = lVar20;
      cVar15 = '\x02';
      iVar3 = 4;
      goto LAB_0010c0c8;
    case 0x25:
      cVar15 = '\x02';
      iVar3 = 0x18;
      *plVar11 = lVar7 + 0x5e0;
      lVar20 = lVar7 + 0x5e0;
      goto LAB_0010c0c8;
    }
    *plVar11 = lVar20;
    iVar3 = 1;
    cVar15 = '\x01';
LAB_0010c0c8:
    *(int *)((long)plVar11 + 0xc) = iVar3;
    *(char *)(plVar11 + 1) = cVar15;
LAB_0010c0d0:
    lVar21 = *(long *)(puVar23 + -8);
    if (lVar21 != 0) {
      if (cVar15 == '\x03') {
        lVar21 = of_find_property(lVar19,lVar21,0);
        *(bool *)lVar20 = lVar21 != 0;
      }
      else if (cVar15 == '\x02') {
        iVar3 = of_property_read_variable_u32_array(lVar19,lVar21,lVar20,iVar3,0);
        if (iVar3 < 0) {
          uVar13 = 0xce9;
          goto LAB_0010c16c;
        }
      }
      else if ((cVar15 == '\x01') &&
              (iVar3 = of_property_read_variable_u32_array(lVar19,lVar21,lVar20,1,0), iVar3 < 0)) {
        uVar13 = 0xce2;
LAB_0010c16c:
        printk(&DAT_0011a181,"haptic_nv",uVar13,"get_dts_data",lVar21);
      }
    }
LAB_0010bf20:
    uVar6 = uVar6 + 1;
    puVar23 = puVar23 + 0x10;
  } while (uVar6 < *(byte *)(lVar7 + 9));
LAB_0010bb98:
  devm_kfree(*(undefined8 *)(lVar7 + 0x2f0),plVar11);
LAB_0010bbac:
  printk(&DAT_00117f6f,"haptic_nv",0x264,"irq_config");
  if ((*puVar18 < 0x200) && ((*(byte *)(lVar7 + 6) & 1) == 0)) {
    pcVar17 = *(code **)(*plVar1 + 0x78);
    if (0x21 < ((ulong)(pcVar17 + -0x1149f0) >> 3 | (long)pcVar17 << 0x3d)) {
      __cfi_slowpath(0x1eb60b6cdedc3d1a,pcVar17);
    }
    (*pcVar17)(lVar7);
    gpio_to_desc(*(undefined4 *)(lVar7 + 0x38));
    uVar5 = gpiod_to_irq();
    iVar3 = devm_request_threaded_irq(lVar16,uVar5,0,irq_handle_cfi_jt,0x2002,"aw_haptic",lVar7);
    if (iVar3 == 0) goto LAB_0010bcc4;
    gpio_to_desc(*puVar18);
    uVar5 = gpiod_to_irq();
    printk(&DAT_0011af29,"haptic_nv",0x270,"irq_config",uVar5,iVar3);
    puVar9 = &DAT_0011acc5;
    uVar13 = 0xedc;
LAB_0010bdf4:
    printk(puVar9,"haptic_nv",uVar13,"aw_i2c_probe",iVar3);
  }
  else {
    printk(&DAT_00117d08,"haptic_nv",0x274,"irq_config");
    *(byte *)(lVar7 + 6) = *(byte *)(lVar7 + 6) | 1;
LAB_0010bcc4:
    g_aw_haptic = lVar7;
    iVar3 = tiktap_init(lVar7);
    if (iVar3 != 0) {
      puVar9 = &DAT_0011aa7d;
      uVar13 = 0xee4;
      goto LAB_0010bdf4;
    }
    printk(&DAT_00117f6f,"haptic_nv",0xc44,"vibrator_init");
    printk(&DAT_00118926,"haptic_nv",0xc52,"vibrator_init");
    *(undefined8 *)(lVar7 + 0xb0) = "vibrator_single";
    *(code **)(lVar7 + 0xe0) = brightness_get_cfi_jt;
    *(code **)(lVar7 + 0xd0) = brightness_set_cfi_jt;
    iVar3 = devm_led_classdev_register_ext
                      (*(long *)(lVar7 + 0x370) + 0x20,(undefined8 *)(lVar7 + 0xb0),0);
    if (iVar3 < 0) {
      printk(&DAT_001180fd,"haptic_nv",0xc5b,"vibrator_init");
    }
    else {
      iVar3 = sysfs_create_group(*(undefined8 *)(lVar7 + 0x100),&vibrator_attribute_group);
      if (iVar3 < 0) {
        printk(&DAT_00119d4c,"haptic_nv",0xc63,"vibrator_init");
      }
      else if (((*(char *)(lVar7 + 4) == '\0') || (*(char *)(lVar7 + 3) == '\0')) ||
              (iVar3 = sysfs_create_group(*(undefined8 *)(lVar7 + 0x100),&rtp_attribute_group),
              -1 < iVar3)) {
        hrtimer_init(lVar7 + 0x2f8,1,1);
        *(code **)(lVar7 + 800) = vibrator_timer_func_cfi_jt;
        *(undefined8 *)(lVar7 + 0x718) = 0xfffffffe0;
        *(long *)(lVar7 + 0x720) = lVar7 + 0x720;
        *(long *)(lVar7 + 0x728) = lVar7 + 0x720;
        *(code **)(lVar7 + 0x730) = vibrator_work_routine_cfi_jt;
        *(undefined8 *)(lVar7 + 0x778) = 0xfffffffe0;
        *(long *)(lVar7 + 0x780) = lVar7 + 0x780;
        *(long *)(lVar7 + 0x788) = lVar7 + 0x780;
        *(code **)(lVar7 + 0x790) = input_vib_work_routine_cfi_jt;
        *(undefined8 *)(lVar7 + 0x478) = 0xfffffffe0;
        *(long *)(lVar7 + 0x480) = lVar7 + 0x480;
        *(long *)(lVar7 + 0x488) = lVar7 + 0x480;
        *(code **)(lVar7 + 0x490) = rtp_work_routine_cfi_jt;
        __mutex_init(lVar7 + 0x2c0,"&aw_haptic->lock",&vibrator_init___key_144);
        __mutex_init(lVar7 + 0x340,"&aw_haptic->rtp_lock",&vibrator_init___key_144);
      }
      else {
        printk(&DAT_0011798d,"haptic_nv",0xc6a,"vibrator_init");
      }
    }
    printk(&DAT_00117f6f,"haptic_nv",0xc98,"haptic_init");
    *(undefined8 *)(lVar7 + 0x7b0) = 0x534600000001;
    *(long *)(lVar7 + 0x888) = lVar7 + 0x888;
    *(long *)(lVar7 + 0x890) = lVar7 + 0x888;
    hrtimer_init(lVar7 + 0x7e8,1,1);
    *(code **)(lVar7 + 0x810) = haptic_audio_timer_func_cfi_jt;
    *(undefined8 *)(lVar7 + 0x840) = 0xfffffffe0;
    *(long *)(lVar7 + 0x848) = lVar7 + 0x848;
    *(long *)(lVar7 + 0x850) = lVar7 + 0x848;
    *(code **)(lVar7 + 0x858) = haptic_audio_work_routine_cfi_jt;
    __mutex_init(lVar7 + 0x7b8,"&aw_haptic->haptic_audio.lock",&vibrator_init___key_144);
    chg_get_cmd();
    pcVar12 = strstr(&__chg_cmdline,"aw8622x_lk_f0_cali=");
    if (pcVar12 != (char *)0x0) {
      uVar5 = simple_strtol(pcVar12 + 0x13,0,0);
      *(undefined4 *)(lVar7 + 0x560) = uVar5;
      printk(&DAT_0011b12f,"haptic_nv",0xca6,"haptic_init","haptic_init");
    }
    mutex_lock(lVar7 + 0x2c0);
    *(char *)(lVar7 + 0xc) = (char)*(undefined4 *)(lVar7 + 0x550);
    *(undefined4 *)(lVar7 + 0x60) = *(undefined4 *)(lVar7 + 0x558);
    *(undefined8 *)(lVar7 + 0x70) = 0xff;
    pcVar17 = *(code **)(*(long *)(lVar7 + 0x388) + 0x50);
    if (9 < ((ulong)(pcVar17 + -0x114980) >> 3 | (long)pcVar17 << 0x3d)) {
      __cfi_slowpath(0x288d426c28175a36,pcVar17);
    }
    (*pcVar17)(lVar7,0);
    pcVar17 = *(code **)(*(long *)(lVar7 + 0x388) + 0x70);
    if (0x21 < ((ulong)(pcVar17 + -0x1149f0) >> 3 | (long)pcVar17 << 0x3d)) {
      __cfi_slowpath(0x1eb60b6cdedc3d1a,pcVar17);
    }
    (*pcVar17)(lVar7);
    pcVar17 = *(code **)(*(long *)(lVar7 + 0x388) + 0x88);
    if (5 < ((ulong)(pcVar17 + -0x114900) >> 3 | (long)pcVar17 << 0x3d)) {
      __cfi_slowpath(0x280e06efeabacbd6,pcVar17);
    }
    (*pcVar17)(lVar7,1,0);
    pcVar17 = *(code **)(*(long *)(lVar7 + 0x388) + 0x60);
    if (0x21 < ((ulong)(pcVar17 + -0x1149f0) >> 3 | (long)pcVar17 << 0x3d)) {
      __cfi_slowpath(0x1eb60b6cdedc3d1a,pcVar17);
    }
    (*pcVar17)(lVar7);
    pcVar17 = *(code **)(*(long *)(lVar7 + 0x388) + 0x80);
    if (9 < ((ulong)(pcVar17 + -0x114980) >> 3 | (long)pcVar17 << 0x3d)) {
      __cfi_slowpath(0x288d426c28175a36,pcVar17);
    }
    (*pcVar17)(lVar7,1);
    *(undefined1 *)(lVar7 + 0xd) = 1;
    if (*(int *)(lVar7 + 0x560) == 0) {
      f0_cali(lVar7);
    }
    else {
      *(int *)(lVar7 + 0x84) = *(int *)(lVar7 + 0x560);
      printk(&DAT_00117672,"haptic_nv",0x395,"upload_lra");
      uVar5 = *(undefined4 *)(lVar7 + 0x84);
      pcVar17 = *(code **)(*(long *)(lVar7 + 0x388) + 0x108);
      if (9 < ((ulong)(pcVar17 + -0x114980) >> 3 | (long)pcVar17 << 0x3d)) {
        __cfi_slowpath(0x288d426c28175a36,pcVar17);
      }
      (*pcVar17)(lVar7,uVar5);
    }
    mutex_unlock(lVar7 + 0x2c0);
    printk(&DAT_0011931e,"haptic_nv",0xcbe,"haptic_init");
    pcVar17 = *(code **)(*plVar1 + 0x20);
    if (0x21 < ((ulong)(pcVar17 + -0x1149f0) >> 3 | (long)pcVar17 << 0x3d)) {
      __cfi_slowpath(0x1eb60b6cdedc3d1a,pcVar17);
    }
    (*pcVar17)(lVar7);
    *(undefined8 *)(lVar7 + 0x4a8) = 0xfffffffe0;
    *(long *)(lVar7 + 0x4b0) = lVar7 + 0x4b0;
    *(long *)(lVar7 + 0x4b8) = lVar7 + 0x4b0;
    *(code **)(lVar7 + 0x4c0) = ram_work_routine_cfi_jt;
    init_timer_key(lVar7 + 0x4d8,delayed_work_timer_fn_cfi_jt,0x200000,0,0);
    queue_delayed_work_on(0x20,_system_wq,lVar7 + 0x4a8,2000);
    printk(&DAT_00117f6f,"haptic_nv",0xe63,"input_config");
    *puVar8 = "haptic_nv";
    puVar8[0x5b] = lVar7;
    *(undefined8 **)(lVar7 + 0x470) = puVar8;
    input_set_capability(puVar8,0x15,0x52);
    input_set_capability(puVar8,0x15,0x60);
    input_set_capability(puVar8,0x15,0x51);
    iVar3 = input_ff_create(puVar8,3);
    if (iVar3 < 0) {
      printk(&DAT_00119004,"haptic_nv",0xe6c,"input_config",iVar3);
    }
    else {
      lVar19 = alloc_workqueue(&DAT_00117d4f,0xe000a,1,"haptic_nv_work");
      *(long *)(lVar7 + 0x898) = lVar19;
      if (lVar19 == 0) {
        printk(&DAT_001191c4,"haptic_nv",0xe71,"input_config");
      }
      else {
        *(undefined8 *)(lVar7 + 0x748) = 0xfffffffe0;
        *(long *)(lVar7 + 0x750) = lVar7 + 0x750;
        *(long *)(lVar7 + 0x758) = lVar7 + 0x750;
        *(code **)(lVar7 + 0x760) = haptic_set_gain_work_routine_cfi_jt;
        *(code **)puVar8[0x1f] = haptic_upload_effect_cfi_jt;
        *(code **)(puVar8[0x1f] + 0x10) = haptic_playback_cfi_jt;
        *(code **)(puVar8[0x1f] + 8) = haptic_erase_cfi_jt;
        *(code **)(puVar8[0x1f] + 0x18) = haptic_set_gain_cfi_jt;
        iVar3 = input_register_device(puVar8);
        if (-1 < iVar3) {
          *(long *)(param_1 + 0xb8) = lVar7;
          printk(&DAT_001191f3,"haptic_nv",0xef3,"aw_i2c_probe");
          iVar3 = 0;
          goto LAB_0010b324;
        }
        printk(&DAT_0011a30f,"haptic_nv",0xe7c,"input_config",iVar3);
        input_ff_destroy(*(undefined8 *)(lVar7 + 0x470));
      }
    }
    printk(&DAT_001172f9,"haptic_nv",0xeef,"aw_i2c_probe");
    iVar3 = -0x22;
  }
LAB_0010bdf8:
  if (*puVar18 < 0x200) {
    devm_gpio_free(lVar16);
  }
LAB_0010be0c:
  local_a0 = (uint *)(lVar7 + 0x48);
  if (*local_a0 < 0x200) {
    devm_gpio_free(lVar16);
  }
LAB_0010be24:
  devm_kfree(lVar16,lVar7);
LAB_0010b324:
  if (___stack_chk_guard != local_70) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return iVar3;
}

