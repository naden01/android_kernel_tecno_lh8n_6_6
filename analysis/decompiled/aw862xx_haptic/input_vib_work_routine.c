// input_vib_work_routine  entry=0010d668

void input_vib_work_routine(long param_1)

{
  undefined4 uVar1;
  code *pcVar2;
  undefined8 *in_x18;
  long lVar3;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  lVar3 = param_1 + -0x778;
  printk(&DAT_00117f6f,"haptic_nv",0xa6d,"input_vib_work_routine");
  mutex_lock(param_1 + -0x4b8);
  pcVar2 = *(code **)(*(long *)(param_1 + -0x3f0) + 0x48);
  if (0x21 < ((ulong)(pcVar2 + -0x1149f0) >> 3 | (long)pcVar2 << 0x3d)) {
    __cfi_slowpath(0x1eb60b6cdedc3d1a,pcVar2);
  }
  (*pcVar2)(lVar3);
  if (*(int *)(param_1 + -0x748) != 0) {
    printk(&DAT_00117672,"haptic_nv",0x395,"upload_lra",*(undefined4 *)(param_1 + -0x6f4));
    uVar1 = *(undefined4 *)(param_1 + -0x6f4);
    pcVar2 = *(code **)(*(long *)(param_1 + -0x3f0) + 0x108);
    if (9 < ((ulong)(pcVar2 + -0x114980) >> 3 | (long)pcVar2 << 0x3d)) {
      __cfi_slowpath(0x288d426c28175a36,pcVar2);
    }
    (*pcVar2)(lVar3,uVar1);
    if (*(char *)(param_1 + -0x76c) == '\x02') {
      ram_vbat_comp(lVar3);
      pcVar2 = *(code **)(*(long *)(param_1 + -0x3f0) + 0xf8);
      if (9 < ((ulong)(pcVar2 + -0x114980) >> 3 | (long)pcVar2 << 0x3d)) {
        __cfi_slowpath(0x288d426c28175a36,pcVar2);
      }
      (*pcVar2)(lVar3,*(undefined4 *)(param_1 + -0x738));
      pcVar2 = *(code **)(*(long *)(param_1 + -0x3f0) + 0x50);
      if (9 < ((ulong)(pcVar2 + -0x114980) >> 3 | (long)pcVar2 << 0x3d)) {
        __cfi_slowpath(0x288d426c28175a36,pcVar2);
      }
      (*pcVar2)(lVar3,*(undefined1 *)(param_1 + -0x76c));
      pcVar2 = *(code **)(*(long *)(param_1 + -0x3f0) + 0x40);
      if (0x21 < ((ulong)(pcVar2 + -0x1149f0) >> 3 | (long)pcVar2 << 0x3d)) {
        __cfi_slowpath(0x1eb60b6cdedc3d1a,pcVar2);
      }
      (*pcVar2)(lVar3);
      hrtimer_start_range_ns
                (param_1 + -0x480,
                 (long)((*(int *)(param_1 + -0x73c) % 1000) * 1000000) +
                 (long)(*(int *)(param_1 + -0x73c) / 1000) * 1000000000,0,1);
    }
    else if (*(char *)(param_1 + -0x76c) == '\x01') {
      printk(&DAT_00117f6f,"haptic_nv",0x3dd,"ram_vbat_comp");
      pcVar2 = *(code **)(*(long *)(param_1 + -0x3f0) + 0x98);
      if (9 < ((ulong)(pcVar2 + -0x114980) >> 3 | (long)pcVar2 << 0x3d)) {
        __cfi_slowpath(0x288d426c28175a36,pcVar2);
      }
      (*pcVar2)(lVar3,*(undefined4 *)(param_1 + -0x74c));
      printk(&DAT_00117373,"haptic_nv",0x3f4,"ram_vbat_comp",*(undefined4 *)(param_1 + -0x74c));
      pcVar2 = *(code **)(*(long *)(param_1 + -0x3f0) + 0xa8);
      if (5 < ((ulong)(pcVar2 + -0x114900) >> 3 | (long)pcVar2 << 0x3d)) {
        __cfi_slowpath(0x280e06efeabacbd6,pcVar2);
      }
      (*pcVar2)(lVar3,0,*(undefined4 *)(param_1 + -0x738));
      pcVar2 = *(code **)(*(long *)(param_1 + -0x3f0) + 0xa8);
      if (5 < ((ulong)(pcVar2 + -0x114900) >> 3 | (long)pcVar2 << 0x3d)) {
        __cfi_slowpath(0x280e06efeabacbd6,pcVar2);
      }
      (*pcVar2)(lVar3,1,0);
      pcVar2 = *(code **)(*(long *)(param_1 + -0x3f0) + 0xb8);
      if (5 < ((ulong)(pcVar2 + -0x114900) >> 3 | (long)pcVar2 << 0x3d)) {
        __cfi_slowpath(0x280e06efeabacbd6,pcVar2);
      }
      (*pcVar2)(lVar3,0,0);
      pcVar2 = *(code **)(*(long *)(param_1 + -0x3f0) + 0x50);
      if (9 < ((ulong)(pcVar2 + -0x114980) >> 3 | (long)pcVar2 << 0x3d)) {
        __cfi_slowpath(0x288d426c28175a36,pcVar2);
      }
      (*pcVar2)(lVar3,*(undefined1 *)(param_1 + -0x76c));
      pcVar2 = *(code **)(*(long *)(param_1 + -0x3f0) + 0x40);
      if (0x21 < ((ulong)(pcVar2 + -0x1149f0) >> 3 | (long)pcVar2 << 0x3d)) {
        __cfi_slowpath(0x1eb60b6cdedc3d1a,pcVar2);
      }
      (*pcVar2)(lVar3);
    }
    else {
      printk(&DAT_00119704,"haptic_nv",0xa86,"input_vib_work_routine");
    }
  }
  mutex_unlock(param_1 + -0x4b8);
  return;
}

