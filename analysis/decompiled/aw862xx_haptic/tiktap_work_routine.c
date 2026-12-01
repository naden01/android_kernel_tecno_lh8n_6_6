// tiktap_work_routine  entry=00113d84

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void tiktap_work_routine(long param_1)

{
  long lVar1;
  byte bVar2;
  int iVar3;
  uint uVar4;
  ulong uVar5;
  undefined *puVar6;
  undefined8 uVar7;
  undefined8 *in_x18;
  long lVar8;
  long lVar9;
  code *pcVar10;
  int iVar11;
  byte *pbVar12;
  undefined8 unaff_x30;
  undefined8 local_78;
  undefined8 uStack_70;
  long local_68;
  
  *in_x18 = unaff_x30;
  lVar8 = param_1 + 0x40;
  lVar9 = param_1 + -0x280;
  local_68 = ___stack_chk_guard;
  pbVar12 = *(byte **)(param_1 + 0x38);
  mutex_lock(lVar8);
  *(undefined1 *)(param_1 + -6) = 0;
  pcVar10 = *(code **)(*(long *)(param_1 + 0x108) + 0x50);
  if (9 < ((ulong)(pcVar10 + -0x114980) >> 3 | (long)pcVar10 << 0x3d)) {
    __cfi_slowpath(0x288d426c28175a36,pcVar10);
  }
  (*pcVar10)(lVar9,4);
  iVar3 = 99;
  do {
    if (*pbVar12 == 0x55) {
      pcVar10 = *(code **)(*(long *)(param_1 + 0x108) + 0x40);
      if (0x21 < ((ulong)(pcVar10 + -0x1149f0) >> 3 | (long)pcVar10 << 0x3d)) {
        __cfi_slowpath(0x1eb60b6cdedc3d1a,pcVar10);
      }
      (*pcVar10)(lVar9);
      if (0 < iVar3) {
        *(undefined1 *)(param_1 + -8) = 1;
        mutex_unlock(lVar8);
        lVar8 = param_1 + 0xc0;
        mutex_lock(lVar8);
        lVar1 = param_1 + 0x628;
        uVar5 = cpu_latency_qos_request_active(lVar1);
        if ((uVar5 & 1) == 0) {
          cpu_latency_qos_add_request(lVar1,0);
        }
        local_78 = 0;
        uStack_70 = 0;
        ktime_get_coarse_real_ts64(&local_78);
        timespec64_to_jiffies(&local_78);
        iVar3 = jiffies_to_msecs();
        local_78 = 0;
        uStack_70 = 0;
        ktime_get_coarse_real_ts64(&local_78);
        timespec64_to_jiffies(&local_78);
        uVar4 = jiffies_to_msecs();
        if (iVar3 + 800U < uVar4) goto LAB_00113f4c;
        iVar11 = 0;
        goto LAB_00113fc0;
      }
      break;
    }
    if (*(char *)(param_1 + -6) != '\0') goto LAB_00113e90;
    __const_udelay(0x418958);
    iVar3 = iVar3 + -1;
  } while (iVar3 != -1);
  printk(&DAT_0011861f,"haptic_nv",0xb47,"tiktap_work_routine",*pbVar12);
  goto LAB_00113e88;
LAB_00113fc0:
  do {
    pcVar10 = *(code **)(*(long *)(param_1 + 0x108) + 0x160);
    if (10 < ((ulong)(pcVar10 + -0x114b20) >> 3 | (long)pcVar10 << 0x3d)) {
      __cfi_slowpath(0xba4a49a8aa2ccb60,pcVar10);
    }
    uVar5 = (*pcVar10)(lVar9);
    pcVar10 = *(code **)(*(long *)(param_1 + 0x108) + 0x140);
    if (10 < ((ulong)(pcVar10 + -0x114b20) >> 3 | (long)pcVar10 << 0x3d)) {
      __cfi_slowpath(0xba4a49a8aa2ccb60,pcVar10);
    }
    bVar2 = (*pcVar10)(lVar9);
    if ((bVar2 & 0xf) != 8) {
      puVar6 = &DAT_0011afdb;
      uVar7 = 0xb5b;
LAB_00114158:
      printk(puVar6,"haptic_nv",uVar7,"tiktap_work_routine",bVar2);
      goto LAB_0011415c;
    }
    bVar2 = *pbVar12;
    if (*(char *)(param_1 + -6) != '\0') {
LAB_00114118:
      puVar6 = &DAT_00118c77;
      uVar7 = 0xb62;
      goto LAB_00114158;
    }
    if (bVar2 == 0x55) {
      if ((uVar5 & 1) == 0) goto LAB_00113f90;
      printk(&DAT_00118a7b,"haptic_nv",0xb66,"tiktap_work_routine",iVar11,pbVar12[1],
             (long)*(short *)(pbVar12 + 2));
      pcVar10 = *(code **)(*(long *)(param_1 + 0x108) + 200);
      if (1 < ((ulong)(pcVar10 + -0x114950) >> 3 | (long)pcVar10 << 0x3d)) {
        __cfi_slowpath(0x4247a681b54a0cf7,pcVar10);
      }
      (*pcVar10)(lVar9,pbVar12 + 0x15,(long)*(short *)(pbVar12 + 2));
      *pbVar12 = 0xaa;
      pbVar12 = *(byte **)(pbVar12 + 4);
      local_78 = 0;
      uStack_70 = 0;
      ktime_get_coarse_real_ts64(&local_78);
      timespec64_to_jiffies(&local_78);
      iVar3 = jiffies_to_msecs();
      iVar11 = iVar11 + 1;
    }
    else {
      if ((bVar2 == 0xff) || (bVar2 == 0xaa)) goto LAB_00114118;
LAB_00113f90:
      __const_udelay(0x418958);
    }
    local_78 = 0;
    uStack_70 = 0;
    ktime_get_coarse_real_ts64(&local_78);
    timespec64_to_jiffies(&local_78);
    uVar4 = jiffies_to_msecs();
  } while (uVar4 <= iVar3 + 800U);
LAB_00113f4c:
  printk(&DAT_0011adcf,"haptic_nv",0xb54,"tiktap_work_routine");
LAB_0011415c:
  uVar5 = cpu_latency_qos_request_active(lVar1);
  if ((uVar5 & 1) != 0) {
    cpu_latency_qos_remove_request(lVar1);
  }
LAB_00113e88:
  *(undefined1 *)(param_1 + -6) = 1;
LAB_00113e90:
  mutex_unlock(lVar8);
  if (___stack_chk_guard != local_68) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}

