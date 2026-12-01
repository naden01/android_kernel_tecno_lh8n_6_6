// rtp_work_routine  entry=0010db18

void rtp_work_routine(long param_1)

{
  long lVar1;
  undefined4 uVar2;
  bool bVar3;
  char cVar4;
  int iVar5;
  ulong uVar6;
  long lVar7;
  undefined8 *in_x18;
  undefined1 *puVar8;
  code *pcVar9;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  printk(&DAT_00117f6f,"haptic_nv",0xaaa,"rtp_work_routine");
  if (*(char *)(param_1 + -0x474) != '\0') {
    puVar8 = (undefined1 *)(param_1 + -0x478);
    lVar1 = param_1 + -0x1b8;
    mutex_lock(lVar1);
    uVar6 = hrtimer_active(param_1 + -0x180);
    if ((uVar6 & 1) != 0) {
      hrtimer_cancel(param_1 + -0x180);
    }
    pcVar9 = *(code **)(*(long *)(param_1 + -0xf0) + 0x48);
    if (0x21 < ((ulong)(pcVar9 + -0x1149f0) >> 3 | (long)pcVar9 << 0x3d)) {
      __cfi_slowpath(0x1eb60b6cdedc3d1a,pcVar9);
    }
    (*pcVar9)(puVar8);
    pcVar9 = *(code **)(*(long *)(param_1 + -0xf0) + 0x110);
    if (3 < ((ulong)(pcVar9 + -0x1149d0) >> 3 | (long)pcVar9 << 0x3d)) {
      __cfi_slowpath(0x79d8ee8be3446dc5,pcVar9);
    }
    (*pcVar9)(puVar8,0);
    pcVar9 = *(code **)(*(long *)(param_1 + -0xf0) + 0x38);
    if (0x21 < ((ulong)(pcVar9 + -0x1149f0) >> 3 | (long)pcVar9 << 0x3d)) {
      __cfi_slowpath(0x1eb60b6cdedc3d1a,pcVar9);
    }
    (*pcVar9)(puVar8);
    iVar5 = *(int *)(param_1 + -0x448);
    mutex_unlock(lVar1);
    if (iVar5 != 0) {
      lVar7 = param_1 + -0x138;
      mutex_lock(lVar7);
      iVar5 = rtp_fw_load(puVar8,*(undefined4 *)(param_1 + -0x3f0));
      mutex_unlock(lVar7);
      if (-1 < iVar5) {
        mutex_lock(lVar1);
        *puVar8 = 1;
        printk(&DAT_001193a1,"haptic_nv",0x39a,"upload_lra",*(undefined4 *)(param_1 + -0x3e4));
        uVar2 = *(undefined4 *)(param_1 + -0x3e4);
        pcVar9 = *(code **)(*(long *)(param_1 + -0xf0) + 0x108);
        if (9 < ((ulong)(pcVar9 + -0x114980) >> 3 | (long)pcVar9 << 0x3d)) {
          __cfi_slowpath(0x288d426c28175a36,pcVar9);
        }
        (*pcVar9)(puVar8,uVar2);
        pcVar9 = *(code **)(*(long *)(param_1 + -0xf0) + 0x50);
        if (9 < ((ulong)(pcVar9 + -0x114980) >> 3 | (long)pcVar9 << 0x3d)) {
          __cfi_slowpath(0x288d426c28175a36,pcVar9);
        }
        (*pcVar9)(puVar8,4);
        pcVar9 = *(code **)(*(long *)(param_1 + -0xf0) + 0x40);
        if (0x21 < ((ulong)(pcVar9 + -0x1149f0) >> 3 | (long)pcVar9 << 0x3d)) {
          __cfi_slowpath(0x1eb60b6cdedc3d1a,pcVar9);
        }
        (*pcVar9)(puVar8);
        usleep_range(2000,0x9c4);
        iVar5 = -200;
        do {
          pcVar9 = *(code **)(*(long *)(param_1 + -0xf0) + 0x150);
          if (10 < ((ulong)(pcVar9 + -0x114b20) >> 3 | (long)pcVar9 << 0x3d)) {
            __cfi_slowpath(0xba4a49a8aa2ccb60,pcVar9);
          }
          cVar4 = (*pcVar9)(puVar8);
          if (cVar4 == '\0') {
            printk(&DAT_00118c1c,"haptic_nv",0xa95,"wait_enter_rtp_mode");
            mutex_unlock(lVar1);
            mutex_lock(lVar7);
            lVar1 = param_1 + 0x430;
            uVar6 = cpu_latency_qos_request_active(lVar1);
            if ((uVar6 & 1) == 0) {
              cpu_latency_qos_add_request(lVar1,0);
            }
            *(undefined4 *)(param_1 + -0x410) = 0;
            rtp_play(puVar8);
            if (*(char *)(param_1 + -0x471) == '\x04') {
              pcVar9 = *(code **)(*(long *)(param_1 + -0xf0) + 0x110);
              if (3 < ((ulong)(pcVar9 + -0x1149d0) >> 3 | (long)pcVar9 << 0x3d)) {
                __cfi_slowpath(0x79d8ee8be3446dc5,pcVar9);
              }
              (*pcVar9)(puVar8,1);
            }
            uVar6 = cpu_latency_qos_request_active(lVar1);
            if ((uVar6 & 1) != 0) {
              cpu_latency_qos_remove_request(lVar1);
            }
            goto LAB_0010dea8;
          }
          printk(&DAT_00119b06,"haptic_nv",0xa99,"wait_enter_rtp_mode",cVar4);
          usleep_range(2000,0x9c4);
          bVar3 = iVar5 != -1;
          iVar5 = iVar5 + 1;
        } while (bVar3);
        pcVar9 = *(code **)(*(long *)(param_1 + -0xf0) + 0x48);
        if (0x21 < ((ulong)(pcVar9 + -0x1149f0) >> 3 | (long)pcVar9 << 0x3d)) {
          __cfi_slowpath(0x1eb60b6cdedc3d1a,pcVar9);
        }
        (*pcVar9)(puVar8);
        printk(&DAT_001189e2,"haptic_nv",0xa9e,"wait_enter_rtp_mode");
        lVar7 = lVar1;
LAB_0010dea8:
        mutex_unlock(lVar7);
      }
    }
  }
  return;
}

