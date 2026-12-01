// vibrator_work_routine  entry=0010d2c8

void vibrator_work_routine(long param_1)

{
  undefined4 uVar1;
  char cVar2;
  code *pcVar3;
  undefined8 *in_x18;
  long lVar4;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  lVar4 = param_1 + -0x718;
  printk(&DAT_001195c8,"haptic_nv",0xa48,"vibrator_work_routine",*(undefined1 *)(param_1 + -0x70c));
  mutex_lock(param_1 + -0x458);
  pcVar3 = *(code **)(*(long *)(param_1 + -0x390) + 0x48);
  if (0x21 < ((ulong)(pcVar3 + -0x1149f0) >> 3 | (long)pcVar3 << 0x3d)) {
    __cfi_slowpath(0x1eb60b6cdedc3d1a,pcVar3);
  }
  (*pcVar3)(lVar4);
  if (*(int *)(param_1 + -0x6e8) != 0) {
    printk(&DAT_00117672,"haptic_nv",0x395,"upload_lra",*(undefined4 *)(param_1 + -0x694));
    uVar1 = *(undefined4 *)(param_1 + -0x694);
    pcVar3 = *(code **)(*(long *)(param_1 + -0x390) + 0x108);
    if (9 < ((ulong)(pcVar3 + -0x114980) >> 3 | (long)pcVar3 << 0x3d)) {
      __cfi_slowpath(0x288d426c28175a36,pcVar3);
    }
    (*pcVar3)(lVar4,uVar1);
    cVar2 = *(char *)(param_1 + -0x70c);
    if (cVar2 == '\x02') {
      ram_vbat_comp(lVar4);
      pcVar3 = *(code **)(*(long *)(param_1 + -0x390) + 0x50);
      if (9 < ((ulong)(pcVar3 + -0x114980) >> 3 | (long)pcVar3 << 0x3d)) {
        __cfi_slowpath(0x288d426c28175a36,pcVar3);
      }
      (*pcVar3)(lVar4,*(undefined1 *)(param_1 + -0x70c));
      pcVar3 = *(code **)(*(long *)(param_1 + -0x390) + 0x40);
    }
    else {
      if (cVar2 != '\x03') {
        if (cVar2 == '\x01') {
          printk(&DAT_00117f6f,"haptic_nv",0x3dd,"ram_vbat_comp");
          pcVar3 = *(code **)(*(long *)(param_1 + -0x390) + 0x98);
          if (9 < ((ulong)(pcVar3 + -0x114980) >> 3 | (long)pcVar3 << 0x3d)) {
            __cfi_slowpath(0x288d426c28175a36,pcVar3);
          }
          (*pcVar3)(lVar4,*(undefined4 *)(param_1 + -0x6ec));
          printk(&DAT_00117373,"haptic_nv",0x3f4,"ram_vbat_comp",*(undefined4 *)(param_1 + -0x6ec));
          pcVar3 = *(code **)(*(long *)(param_1 + -0x390) + 0x50);
          if (9 < ((ulong)(pcVar3 + -0x114980) >> 3 | (long)pcVar3 << 0x3d)) {
            __cfi_slowpath(0x288d426c28175a36,pcVar3);
          }
          (*pcVar3)(lVar4,*(undefined1 *)(param_1 + -0x70c));
          pcVar3 = *(code **)(*(long *)(param_1 + -0x390) + 0x40);
          if (0x21 < ((ulong)(pcVar3 + -0x1149f0) >> 3 | (long)pcVar3 << 0x3d)) {
            __cfi_slowpath(0x1eb60b6cdedc3d1a,pcVar3);
          }
          (*pcVar3)(lVar4);
        }
        else {
          printk(&DAT_00119704,"haptic_nv",0xa62,"vibrator_work_routine");
        }
        goto LAB_0010d354;
      }
      pcVar3 = *(code **)(*(long *)(param_1 + -0x390) + 0x58);
    }
    if (0x21 < ((ulong)(pcVar3 + -0x1149f0) >> 3 | (long)pcVar3 << 0x3d)) {
      __cfi_slowpath(0x1eb60b6cdedc3d1a,pcVar3);
    }
    (*pcVar3)(lVar4);
    hrtimer_start_range_ns
              (param_1 + -0x420,
               (long)((*(int *)(param_1 + -0x6dc) % 1000) * 1000000) +
               (long)(*(int *)(param_1 + -0x6dc) / 1000) * 1000000000,0,1);
  }
LAB_0010d354:
  mutex_unlock(param_1 + -0x458);
  return;
}

