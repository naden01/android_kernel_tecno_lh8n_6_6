// tran_fp_probe  entry=001005f0

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int tran_fp_probe(long param_1)

{
  uint *puVar1;
  long *plVar2;
  uint uVar3;
  int iVar4;
  uint *puVar5;
  long lVar6;
  undefined *puVar7;
  ulong uVar8;
  undefined8 uVar9;
  undefined8 *in_x18;
  code *pcVar10;
  undefined8 unaff_x30;
  undefined8 local_70;
  long local_68;
  
  *in_x18 = unaff_x30;
  local_68 = ___stack_chk_guard;
  local_70 = 0;
  printk(&DAT_001128c7,"tran_fp_probe",0x7c2);
  puVar5 = (uint *)kmem_cache_alloc_trace(_wakeup_source_register,0xdc0,0x4f0);
  if (puVar5 == (uint *)0x0) {
    printk(&DAT_00118ec8,"tran_fp_probe",0x7c5);
    iVar4 = -0xc;
    goto LAB_001006c4;
  }
  *(long *)(puVar5 + 2) = param_1;
  g_tran_fp_datap = puVar5;
  *(undefined4 *)(param_1 + 0x398) = 0;
  *(undefined1 *)(param_1 + 0x395) = 8;
  *(undefined4 *)(param_1 + 0x390) = 4000000;
  puVar5[0x9c] = 0xe4;
  *(undefined ***)(puVar5 + 0xa0) = &tran_fp_fops;
  if (*(long *)(puVar5 + 0x50) == 0) {
    lVar6 = __kmalloc(bufsiz,0xdc0);
    *(long *)(puVar5 + 0x50) = lVar6;
    if (lVar6 != 0) goto LAB_00100704;
    iVar4 = -0xc;
  }
  else {
LAB_00100704:
    iVar4 = tran_fp_parse_dts_file(puVar5);
    if (iVar4 < 0) {
      printk(&DAT_0011820a,"tran_fp_probe",0x7e6);
      lVar6 = *(long *)(puVar5 + 0x80);
joined_r0x00100cf4:
      if (lVar6 != 0) {
        devm_pinctrl_put();
        puVar5[0x80] = 0;
        puVar5[0x81] = 0;
      }
      pcVar10 = *(code **)(puVar5 + 0xc6);
      if (1 < ((ulong)(pcVar10 + -0x10fe28) >> 3 | (long)pcVar10 << 0x3d)) {
        __cfi_slowpath(0x1b8c2353e0d59f4a,pcVar10);
      }
      (*pcVar10)(puVar5,0);
LAB_00100764:
      pcVar10 = *(code **)(puVar5 + 0xc4);
      if (1 < ((ulong)(pcVar10 + -0x10fe28) >> 3 | (long)pcVar10 << 0x3d)) {
        __cfi_slowpath(0x1b8c2353e0d59f4a,pcVar10);
      }
      (*pcVar10)(puVar5,0);
      destroy_workqueue(*(undefined8 *)(puVar5 + 0xbe));
      wakeup_source_unregister(*(undefined8 *)(puVar5 + 0x90));
    }
    else {
      *(code **)(puVar5 + 0xc6) = tran_fp_power_onoff_cfi_jt;
      *(code **)(puVar5 + 0xd0) = __typeid__ZTSFiP12tran_fp_datajjE_global_addr;
      *(code **)(puVar5 + 0xcc) = tran_fp_open_clock_cfi_jt;
      *(code **)(puVar5 + 0xce) = tran_fp_close_clock_cfi_jt;
      *(code **)(puVar5 + 0xd2) = tran_fp_shutdown_sensor_cfi_jt;
      *(code **)(puVar5 + 0xd4) = __typeid__ZTSFvP12tran_fp_dataE_global_addr;
      *(code **)(puVar5 + 0xc4) = __typeid__ZTSFiP12tran_fp_databE_global_addr;
      *(code **)(puVar5 + 0xc2) = __typeid__ZTSFiP12tran_fp_dataE_global_addr;
      *(code **)(puVar5 + 0xd6) = tran_fp_disable_irq_cfi_jt;
      iVar4 = tran_fp_resource_init(puVar5);
      if (-1 < iVar4) {
        if (puVar5[0x35] == 0) {
LAB_00100958:
          if (*(ulong *)(puVar5 + 0x88) < 0xfffffffffffff001) {
            iVar4 = pinctrl_select_state(*(undefined8 *)(puVar5 + 0x80));
            if (iVar4 == 0) {
              puVar7 = &DAT_001179b7;
              uVar9 = 0x807;
              goto LAB_0010099c;
            }
            printk(&DAT_001124e9,"tran_fp_probe",0x805,iVar4);
          }
          else {
            puVar7 = &DAT_001122a9;
            uVar9 = 0x800;
LAB_0010099c:
            printk(puVar7,"tran_fp_probe",uVar9);
          }
          pcVar10 = *(code **)(puVar5 + 0xcc);
          if (0xd < ((ulong)(pcVar10 + -0x10ff00) >> 3 | (long)pcVar10 << 0x3d)) {
            __cfi_slowpath(0xcfccacfa0d26f3e4,pcVar10);
          }
          (*pcVar10)(puVar5);
          iVar4 = tran_get_fp_sensor_chip_id(puVar5,0);
          if (iVar4 < 0) {
            printk(&DAT_00113a47,"tran_fp_probe",0x810);
          }
          else {
            fp_sys_kobj = kobject_create_and_add("tran_fp",_kernel_kobj);
            if (fp_sys_kobj == 0) {
              printk(&DAT_00118244,"tran_fp_probe",0x817,"tran_fp_probe");
            }
            else {
              iVar4 = sysfs_create_group(fp_sys_kobj,&vendor_attr_group);
              if (iVar4 == 0) {
                iVar4 = misc_register(puVar5 + 0x9c);
                if (iVar4 < 0) {
                  printk(&DAT_00114586,"tran_fp_probe",0x822);
                }
                else {
                  if (iVar4 == 0) {
                    mutex_lock(&device_list_lock);
                    puVar7 = device_list;
                    puVar1 = puVar5 + 0x3a;
                    *puVar5 = puVar5[0x9c] | 0xa00000;
                    uVar8 = __list_add_valid(puVar1,&device_list,puVar7);
                    if ((uVar8 & 1) != 0) {
                      *(uint **)(puVar7 + 8) = puVar1;
                      *(undefined **)(puVar5 + 0x3a) = puVar7;
                      *(undefined ***)(puVar5 + 0x3c) = &device_list;
                      device_list = (undefined *)puVar1;
                    }
                    mutex_unlock(&device_list_lock);
                  }
                  if (DAT_00110940 == 0) {
LAB_00100ae8:
                    pcVar10 = *(code **)(puVar5 + 0xda);
                    if (0xd < ((ulong)(pcVar10 + -0x10ff00) >> 3 | (long)pcVar10 << 0x3d)) {
                      __cfi_slowpath(0xcfccacfa0d26f3e4,pcVar10);
                    }
                    iVar4 = (*pcVar10)(puVar5);
                    if (iVar4 < 0) {
                      printk(&DAT_0011828d,"tran_fp_probe",0x83c);
                    }
                    else {
                      iVar4 = tran_fp_input_init();
                      if (iVar4 < 0) {
                        printk(&DAT_00111ae4,"tran_fp_probe",0x842);
                      }
                      else {
                        if ((*(long *)(g_tran_fp_datap + 0x80) != 0) &&
                           (iVar4 = pinctrl_select_state
                                              (*(long *)(g_tran_fp_datap + 0x80),
                                               *(undefined8 *)(g_tran_fp_datap + 0x82)), iVar4 != 0)
                           ) {
                          printk(&DAT_00114208,"tran_fp_irq_init",0x4ae,iVar4);
                        }
                        pcVar10 = *(code **)(g_tran_fp_datap + 0xd8);
                        if (((ulong)(pcVar10 + -0x10ffd0) >> 3 | (long)pcVar10 << 0x3d) < 7) {
                          iVar4 = (*pcVar10)();
                          if (-1 < iVar4) goto LAB_00100b50;
LAB_00100f48:
                          printk(&DAT_00114d8f,"tran_fp_probe",0x848);
                        }
                        else {
                          __cfi_slowpath(0x2b3a43e29242445,pcVar10);
                          iVar4 = (*pcVar10)();
                          if (iVar4 < 0) goto LAB_00100f48;
LAB_00100b50:
                          iVar4 = tran_netlink_init(puVar5);
                          if (iVar4 < 0) {
                            printk(&DAT_00118aac,"tran_fp_probe",0x84e);
                            uVar3 = puVar5[0x7c];
                          }
                          else {
                            mtk_disp_notifier_register("FINGERPRINT",puVar5 + 0x70);
                            *(undefined1 *)(puVar5 + 0x77) = 0;
                            *(undefined1 *)((long)puVar5 + 0x236) = 1;
                            *(undefined1 *)(puVar5 + 0x76) = 1;
                            *(undefined1 *)(puVar5 + 0x8d) = 1;
                            *(undefined2 *)(puVar5 + 0x11e) = 0x100;
                            puVar5[0x103] = 0;
                            if (iVar4 == 0) {
                              printk(&DAT_0011371f,"tran_fp_probe",0x862,"tran_fp_probe");
                              *(uint **)(param_1 + 0x98) = puVar5;
                              pcVar10 = *(code **)(puVar5 + 0xce);
                              if (0xd < ((ulong)(pcVar10 + -0x10ff00) >> 3 | (long)pcVar10 << 0x3d))
                              {
                                __cfi_slowpath(0xcfccacfa0d26f3e4,pcVar10);
                              }
                              (*pcVar10)(puVar5);
                              iVar4 = 0;
                              goto LAB_001006c4;
                            }
                            pcVar10 = *(code **)(puVar5 + 0xd2);
                            if (0xd < ((ulong)(pcVar10 + -0x10ff00) >> 3 | (long)pcVar10 << 0x3d)) {
                              __cfi_slowpath(0xcfccacfa0d26f3e4,pcVar10);
                            }
                            (*pcVar10)(puVar5);
                            uVar3 = puVar5[0x7c];
                          }
                          if ((uVar3 != 0) && (g_tran_fp_req_irq_times == 1)) {
                            free_irq(uVar3,puVar5);
                            *(undefined1 *)((long)puVar5 + 0x1d9) = 0;
                            g_tran_fp_req_irq_times = 0;
                          }
                        }
                        input_unregister_device(*(undefined8 *)(puVar5 + 0x4e));
                        puVar5[0x4e] = 0;
                        puVar5[0x4f] = 0;
                      }
                      pcVar10 = *(code **)(puVar5 + 0xdc);
                      if (0xd < ((ulong)(pcVar10 + -0x10ff00) >> 3 | (long)pcVar10 << 0x3d)) {
                        __cfi_slowpath(0xcfccacfa0d26f3e4,pcVar10);
                      }
                      (*pcVar10)(puVar5);
                    }
                    if (g_fp_name_flg == 7) {
                      lVar6 = *(long *)(puVar5 + 4) + 0x10;
                    }
                    else if (g_fp_name_flg == 3) {
                      lVar6 = *(long *)(puVar5 + 2);
                    }
                    else {
                      if (g_fp_name_flg != 0) goto LAB_00100c3c;
                      lVar6 = *(long *)(puVar5 + 0xa8);
                    }
                    sysfs_remove_group(lVar6,&tran_fp_attribute_group);
                  }
                  else {
                    if (g_fp_name_flg == 7) {
                      lVar6 = *(long *)(puVar5 + 4) + 0x10;
                    }
                    else if (g_fp_name_flg == 3) {
                      lVar6 = *(long *)(puVar5 + 2);
                    }
                    else {
                      if (g_fp_name_flg != 0) goto LAB_00100ae8;
                      lVar6 = *(long *)(puVar5 + 0xa8);
                    }
                    iVar4 = sysfs_create_group(lVar6,&tran_fp_attribute_group);
                    if (-1 < iVar4) goto LAB_00100ae8;
                    printk(&DAT_00118f04,"tran_fp_probe",0x835);
                  }
LAB_00100c3c:
                  mutex_lock(&device_list_lock);
                  uVar8 = __list_del_entry_valid(puVar5 + 0x3a);
                  if ((uVar8 & 1) != 0) {
                    lVar6 = *(long *)(puVar5 + 0x3a);
                    plVar2 = *(long **)(puVar5 + 0x3c);
                    *(long **)(lVar6 + 8) = plVar2;
                    *plVar2 = lVar6;
                  }
                  puVar5[0x3a] = 0x100;
                  puVar5[0x3b] = 0xdead0000;
                  puVar5[0x3c] = 0x122;
                  puVar5[0x3d] = 0xdead0000;
                  mutex_unlock(&device_list_lock);
                  misc_deregister(puVar5 + 0x9c);
                }
                sysfs_remove_group(fp_sys_kobj,&vendor_attr_group);
              }
              else {
                printk(&DAT_00114302,"tran_fp_probe",0x81c,"tran_fp_probe");
              }
              kobject_del(fp_sys_kobj);
            }
            if (g_fp_name_flg == 7) {
              platform_driver_unregister(&tran_fp_platform_driver);
            }
            else if (g_fp_name_flg == 5) {
              kthread_stop(*(undefined8 *)(puVar5 + 0x114));
              del_timer(puVar5 + 0x106);
            }
          }
          pcVar10 = *(code **)(puVar5 + 0xce);
          if (0xd < ((ulong)(pcVar10 + -0x10ff00) >> 3 | (long)pcVar10 << 0x3d)) {
            __cfi_slowpath(0xcfccacfa0d26f3e4,pcVar10);
          }
          (*pcVar10)(puVar5);
          lVar6 = *(long *)(puVar5 + 0x80);
          goto joined_r0x00100cf4;
        }
        pcVar10 = *(code **)(puVar5 + 0xc4);
        if (1 < ((ulong)(pcVar10 + -0x10fe28) >> 3 | (long)pcVar10 << 0x3d)) {
          __cfi_slowpath(0x1b8c2353e0d59f4a,pcVar10);
        }
        iVar4 = (*pcVar10)(puVar5,1);
        if (iVar4 < 0) {
          puVar7 = &DAT_00118a77;
          uVar9 = 0x7f3;
          goto LAB_00100874;
        }
        pcVar10 = *(code **)(puVar5 + 0xc6);
        if (1 < ((ulong)(pcVar10 + -0x10fe28) >> 3 | (long)pcVar10 << 0x3d)) {
          __cfi_slowpath(0x1b8c2353e0d59f4a,pcVar10);
        }
        iVar4 = (*pcVar10)(puVar5,1);
        if (-1 < iVar4) {
          __const_udelay(0x418958);
          __const_udelay(0x418958);
          __const_udelay(0x418958);
          __const_udelay(0x418958);
          __const_udelay(0x418958);
          __const_udelay(0x418958);
          __const_udelay(0x418958);
          __const_udelay(0x418958);
          __const_udelay(0x418958);
          __const_udelay(0x418958);
          tran_fp_get_power_val(puVar5,&local_70);
          goto LAB_00100958;
        }
        printk(&DAT_001136eb,"tran_fp_probe",0x7f9,iVar4);
        goto LAB_00100764;
      }
      puVar7 = &DAT_00111aa7;
      uVar9 = 0x7ed;
LAB_00100874:
      printk(puVar7,"tran_fp_probe",uVar9,iVar4);
    }
    kfree(*(undefined8 *)(puVar5 + 0x50));
    puVar5[0x50] = 0;
    puVar5[0x51] = 0;
  }
  kfree(puVar5);
LAB_001006c4:
  if (___stack_chk_guard != local_68) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return iVar4;
}

