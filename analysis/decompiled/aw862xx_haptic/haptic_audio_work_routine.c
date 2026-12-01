// haptic_audio_work_routine  entry=0010e024

void haptic_audio_work_routine(long param_1)

{
  uint uVar1;
  long lVar2;
  long *plVar3;
  uint uVar4;
  char cVar5;
  ulong uVar6;
  uint uVar7;
  undefined8 *in_x18;
  long lVar8;
  long *plVar9;
  long *plVar10;
  code *pcVar11;
  long *plVar12;
  undefined8 *puVar13;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  printk(&DAT_00117f6f,"haptic_nv",0x567,"haptic_audio_work_routine");
  mutex_lock(param_1 + -0x88);
  puVar13 = (undefined8 *)(param_1 + 0x30);
  *puVar13 = 0;
  plVar10 = *(long **)(param_1 + 0x50);
  plVar12 = (long *)(param_1 + 0x48);
  lVar8 = param_1 + -0x840;
  *(undefined8 *)(param_1 + 0x38) = 0;
  *(undefined8 *)(param_1 + 0x40) = 0;
  if (plVar10 == plVar12) {
    printk(&DAT_00119f79,"haptic_nv",0x543,"parse_haptic_audio_data");
  }
  else {
    if (plVar12 == (long *)*plVar12) {
      uVar7 = 0;
    }
    else {
      uVar7 = (uint)*(byte *)((long *)*plVar12 + -1);
    }
    uVar4 = uVar7 - *(byte *)(plVar10 + -1);
    uVar1 = uVar4 + 0x20;
    if (*(byte *)(plVar10 + -1) <= uVar7) {
      uVar1 = uVar4;
    }
    if (2 < uVar1) {
      uVar7 = 0;
      do {
        if (plVar12 == plVar10) break;
        plVar9 = (long *)plVar10[1];
        if ((*(char *)((long)plVar10 + -6) == '\0') && ((*(byte *)((long)plVar10 + -7) & 1) != 0)) {
          uVar6 = __list_del_entry_valid(plVar10);
          if ((uVar6 & 1) != 0) {
            lVar2 = *plVar10;
            plVar3 = (long *)plVar10[1];
            *(long **)(lVar2 + 8) = plVar3;
            *plVar3 = lVar2;
          }
          *plVar10 = -0x2152ffffffffff00;
          plVar10[1] = -0x2152fffffffffede;
          kfree(plVar10 + -1);
          uVar7 = uVar7 + 1;
        }
        plVar10 = plVar9;
      } while (uVar7 != uVar1);
    }
  }
  plVar10 = *(long **)(param_1 + 0x50);
  if (plVar12 != plVar10) {
    *(char *)puVar13 = (char)plVar10[-1];
    *(undefined1 *)(param_1 + 0x31) = *(undefined1 *)((long)plVar10 + -7);
    *(undefined1 *)(param_1 + 0x32) = *(undefined1 *)((long)plVar10 + -6);
    *(undefined1 *)(param_1 + 0x35) = *(undefined1 *)((long)plVar10 + -3);
    *(undefined1 *)(param_1 + 0x33) = *(undefined1 *)((long)plVar10 + -5);
    *(undefined1 *)(param_1 + 0x34) = *(undefined1 *)((long)plVar10 + -4);
    uVar6 = __list_del_entry_valid(plVar10);
    if ((uVar6 & 1) != 0) {
      lVar2 = *plVar10;
      plVar12 = (long *)plVar10[1];
      *(long **)(lVar2 + 8) = plVar12;
      *plVar12 = lVar2;
    }
    *plVar10 = -0x2152ffffffffff00;
    plVar10[1] = -0x2152fffffffffede;
    kfree(plVar10 + -1);
  }
  if (*(char *)(param_1 + 0x32) != '\0') {
    printk(&DAT_00118e56,"haptic_nv",0x55b,"parse_haptic_audio_data",*(undefined1 *)puVar13,
           *(undefined1 *)(param_1 + 0x31),*(char *)(param_1 + 0x32),*(undefined1 *)(param_1 + 0x35)
           ,*(undefined1 *)(param_1 + 0x33),*(undefined1 *)(param_1 + 0x34));
  }
  plVar12 = (long *)(param_1 + -0x4b8);
  pcVar11 = *(code **)(*plVar12 + 0x150);
  if (10 < ((ulong)(pcVar11 + -0x114b20) >> 3 | (long)pcVar11 << 0x3d)) {
    __cfi_slowpath(0xba4a49a8aa2ccb60,pcVar11);
  }
  cVar5 = (*pcVar11)(lVar8);
  mutex_unlock(param_1 + -0x88);
  if (cVar5 == '\0') {
    return;
  }
  if ((*(byte *)(param_1 + 0x31) & 0xf) != 1) {
    return;
  }
  cVar5 = *(char *)(param_1 + 0x32);
  if (cVar5 == '\x02') {
    mutex_lock(param_1 + -0x580);
    pcVar11 = *(code **)(*plVar12 + 0x48);
  }
  else {
    if (cVar5 == '\b') {
      mutex_lock(param_1 + -0x580);
      pcVar11 = *(code **)(*plVar12 + 0x98);
      if (9 < ((ulong)(pcVar11 + -0x114980) >> 3 | (long)pcVar11 << 0x3d)) {
        __cfi_slowpath(0x288d426c28175a36,pcVar11);
      }
      (*pcVar11)(lVar8,*(undefined1 *)(param_1 + 0x34));
      goto LAB_0010e3b4;
    }
    if (cVar5 != '\x01') {
      return;
    }
    printk(&DAT_00117b15,"haptic_nv",0x576,"haptic_audio_work_routine");
    mutex_lock(param_1 + -0x580);
    pcVar11 = *(code **)(*plVar12 + 0x48);
    if (0x21 < ((ulong)(pcVar11 + -0x1149f0) >> 3 | (long)pcVar11 << 0x3d)) {
      __cfi_slowpath(0x1eb60b6cdedc3d1a,pcVar11);
    }
    (*pcVar11)(lVar8);
    pcVar11 = *(code **)(*plVar12 + 0x50);
    if (9 < ((ulong)(pcVar11 + -0x114980) >> 3 | (long)pcVar11 << 0x3d)) {
      __cfi_slowpath(0x288d426c28175a36,pcVar11);
    }
    (*pcVar11)(lVar8,1);
    pcVar11 = *(code **)(*plVar12 + 0xa8);
    if (5 < ((ulong)(pcVar11 + -0x114900) >> 3 | (long)pcVar11 << 0x3d)) {
      __cfi_slowpath(0x280e06efeabacbd6,pcVar11);
    }
    (*pcVar11)(lVar8,0,*(undefined1 *)(param_1 + 0x35));
    pcVar11 = *(code **)(*plVar12 + 0xb8);
    if (5 < ((ulong)(pcVar11 + -0x114900) >> 3 | (long)pcVar11 << 0x3d)) {
      __cfi_slowpath(0x280e06efeabacbd6,pcVar11);
    }
    (*pcVar11)(lVar8,0,*(undefined1 *)(param_1 + 0x33));
    pcVar11 = *(code **)(*plVar12 + 0x98);
    if (9 < ((ulong)(pcVar11 + -0x114980) >> 3 | (long)pcVar11 << 0x3d)) {
      __cfi_slowpath(0x288d426c28175a36,pcVar11);
    }
    (*pcVar11)(lVar8,*(undefined1 *)(param_1 + 0x34));
    pcVar11 = *(code **)(*plVar12 + 0x40);
  }
  if (0x21 < ((ulong)(pcVar11 + -0x1149f0) >> 3 | (long)pcVar11 << 0x3d)) {
    __cfi_slowpath(0x1eb60b6cdedc3d1a,pcVar11);
  }
  (*pcVar11)(lVar8);
LAB_0010e3b4:
  mutex_unlock(param_1 + -0x580);
  return;
}

