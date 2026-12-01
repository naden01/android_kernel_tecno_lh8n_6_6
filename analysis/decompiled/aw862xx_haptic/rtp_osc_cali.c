// rtp_osc_cali  entry=001107dc

int rtp_osc_cali(undefined1 *param_1)

{
  undefined1 *puVar1;
  undefined1 *puVar2;
  uint uVar3;
  undefined4 uVar4;
  uint uVar5;
  char cVar6;
  int iVar7;
  ulong uVar8;
  undefined8 uVar9;
  long lVar10;
  undefined *puVar11;
  undefined8 *in_x18;
  code *pcVar12;
  int *piVar13;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  printk(&DAT_00117f6f,"haptic_nv",1099,"rtp_osc_cali");
  pcVar12 = *(code **)(*(long *)(param_1 + 0x388) + 0x48);
  if (0x21 < ((ulong)(pcVar12 + -0x1149f0) >> 3 | (long)pcVar12 << 0x3d)) {
    __cfi_slowpath(0x1eb60b6cdedc3d1a,pcVar12);
  }
  (*pcVar12)(param_1);
  puVar1 = param_1 + 0x340;
  mutex_lock(puVar1);
  iVar7 = rtp_fw_load(param_1,0);
  mutex_unlock(puVar1);
  if (-1 < iVar7) {
    *param_1 = 0;
    *(undefined4 *)(param_1 + 0x68) = 0;
    *(undefined4 *)(param_1 + 0x90) = 1;
    printk(&DAT_00117f6f,"haptic_nv",0x3dd,"ram_vbat_comp");
    pcVar12 = *(code **)(*(long *)(param_1 + 0x388) + 0x98);
    if (9 < ((ulong)(pcVar12 + -0x114980) >> 3 | (long)pcVar12 << 0x3d)) {
      __cfi_slowpath(0x288d426c28175a36,pcVar12);
    }
    (*pcVar12)(param_1,*(undefined4 *)(param_1 + 0x2c));
    printk(&DAT_00117373,"haptic_nv",0x3f4,"ram_vbat_comp",*(undefined4 *)(param_1 + 0x2c));
    pcVar12 = *(code **)(*(long *)(param_1 + 0x388) + 0x50);
    if (9 < ((ulong)(pcVar12 + -0x114980) >> 3 | (long)pcVar12 << 0x3d)) {
      __cfi_slowpath(0x288d426c28175a36,pcVar12);
    }
    (*pcVar12)(param_1,4);
    gpio_to_desc(*(undefined4 *)(param_1 + 0x38));
    gpiod_to_irq();
    disable_irq();
    pcVar12 = *(code **)(*(long *)(param_1 + 0x388) + 0x40);
    if (0x21 < ((ulong)(pcVar12 + -0x1149f0) >> 3 | (long)pcVar12 << 0x3d)) {
      __cfi_slowpath(0x1eb60b6cdedc3d1a,pcVar12);
    }
    (*pcVar12)(param_1);
    puVar2 = param_1 + 0x8a8;
    do {
      uVar3 = *(uint *)(param_1 + 900);
      piVar13 = *(int **)(param_1 + 0x7a8);
      pcVar12 = *(code **)(*(long *)(param_1 + 0x388) + 0x158);
      if (10 < ((ulong)(pcVar12 + -0x114b20) >> 3 | (long)pcVar12 << 0x3d)) {
        __cfi_slowpath(0xba4a49a8aa2ccb60,pcVar12);
      }
      cVar6 = (*pcVar12)(param_1);
      if (cVar6 == '\0') {
        mutex_lock(puVar1);
        uVar8 = cpu_latency_qos_request_active(puVar2);
        if ((uVar8 & 1) == 0) {
          cpu_latency_qos_add_request(puVar2,0);
        }
        iVar7 = *piVar13;
        uVar5 = iVar7 - *(int *)(param_1 + 0x68);
        if (uVar3 >> 2 <= uVar5) {
          uVar5 = uVar3 >> 2;
        }
        if (iVar7 != *(int *)(param_1 + 0x68)) {
          if (*(int *)(param_1 + 0x90) == 1) {
            uVar9 = ktime_get();
            *(undefined8 *)(param_1 + 0x260) = uVar9;
            *(undefined4 *)(param_1 + 0x90) = 0;
          }
          pcVar12 = *(code **)(*(long *)(param_1 + 0x388) + 200);
          if (1 < ((ulong)(pcVar12 + -0x114950) >> 3 | (long)pcVar12 << 0x3d)) {
            __cfi_slowpath(0x4247a681b54a0cf7,pcVar12);
          }
          (*pcVar12)(param_1,(long)piVar13 + (ulong)*(uint *)(param_1 + 0x68) + 4,uVar5);
          *(uint *)(param_1 + 0x68) = *(int *)(param_1 + 0x68) + uVar5;
        }
        uVar8 = cpu_latency_qos_request_active(puVar2);
        if ((uVar8 & 1) != 0) {
          cpu_latency_qos_remove_request(puVar2);
        }
        mutex_unlock(puVar1);
      }
      pcVar12 = *(code **)(*(long *)(param_1 + 0x388) + 0x148);
      if (10 < ((ulong)(pcVar12 + -0x114b20) >> 3 | (long)pcVar12 << 0x3d)) {
        __cfi_slowpath(0xba4a49a8aa2ccb60,pcVar12);
      }
      cVar6 = (*pcVar12)(param_1);
      lVar10 = ktime_get();
      *(long *)(param_1 + 600) = lVar10;
      if (cVar6 != '\0') {
        uVar4 = *(undefined4 *)(param_1 + 0x68);
        puVar11 = &DAT_0011973d;
        uVar9 = 0x41b;
        goto LAB_00110b6c;
      }
      uVar8 = (lVar10 - *(long *)(param_1 + 0x260)) / 1000;
      *(ulong *)(param_1 + 0xa0) = uVar8;
    } while (uVar8 <= *(ulong *)(param_1 + 0xa8));
    uVar4 = *(undefined4 *)(param_1 + 0x68);
    puVar11 = &DAT_0011877d;
    uVar9 = 0x423;
LAB_00110b6c:
    printk(puVar11,"haptic_nv",uVar9,"osc_calculation_time",uVar4);
    gpio_to_desc(*(undefined4 *)(param_1 + 0x38));
    gpiod_to_irq();
    enable_irq();
    *(long *)(param_1 + 0xa0) = (*(long *)(param_1 + 600) - *(long *)(param_1 + 0x260)) / 1000;
    printk(&DAT_00119b42,"haptic_nv",0x468,"rtp_osc_cali");
    iVar7 = 0;
  }
  return iVar7;
}

