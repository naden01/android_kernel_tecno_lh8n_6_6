// haptic_set_gain_work_routine  entry=0010e91c

void haptic_set_gain_work_routine(long param_1)

{
  uint uVar1;
  int iVar2;
  undefined8 *in_x18;
  uint uVar3;
  code *pcVar4;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  uVar1 = *(uint *)(param_1 + -0x6ec);
  if (uVar1 < 0x7fff) {
    uVar3 = 0x1e;
    if (uVar1 >> 0xe != 0) {
      uVar3 = 0x1e;
      if (0xeff < uVar1 - 0x3fff) {
        uVar3 = uVar1 - 0x3fff >> 7;
      }
    }
  }
  else {
    uVar3 = 0x80;
  }
  *(uint *)(param_1 + -0x71c) = uVar3;
  printk(&DAT_0011956d,"haptic_nv",0xe3d,"haptic_set_gain_work_routine");
  iVar2 = *(int *)(param_1 + -0x6f0);
  if ((*(char *)(param_1 + -0x73b) == '\x01') && (iVar2 != 0)) {
    printk(&DAT_00117344,"haptic_nv",0xe41,"haptic_set_gain_work_routine",0x1068,iVar2);
    uVar1 = *(uint *)(param_1 + -0x71c);
    uVar3 = 0;
    if (*(uint *)(param_1 + -0x6f0) != 0) {
      uVar3 = (uVar1 * 0x1068) / *(uint *)(param_1 + -0x6f0);
    }
    if (0xb3 < (uVar3 & 0xfc)) {
      uVar3 = 0xb3;
      printk(&DAT_0011818a,"haptic_nv",0xe48,"haptic_set_gain_work_routine",0xb3);
      uVar1 = *(uint *)(param_1 + -0x71c);
    }
    printk(&DAT_00117739,"haptic_nv",0xe4c,"haptic_set_gain_work_routine",uVar1,uVar3 & 0xff);
    pcVar4 = *(code **)(*(long *)(param_1 + -0x3c0) + 0x98);
    if (9 < ((ulong)(pcVar4 + -0x114980) >> 3 | (long)pcVar4 << 0x3d)) {
      __cfi_slowpath(0x288d426c28175a36,pcVar4);
    }
    (*pcVar4)(param_1 + -0x748,uVar3);
  }
  else {
    printk(&DAT_0011af57,"haptic_nv",0xe50,"haptic_set_gain_work_routine",iVar2,
           *(undefined4 *)(param_1 + -0x71c));
    pcVar4 = *(code **)(*(long *)(param_1 + -0x3c0) + 0x98);
    if (9 < ((ulong)(pcVar4 + -0x114980) >> 3 | (long)pcVar4 << 0x3d)) {
      __cfi_slowpath(0x288d426c28175a36,pcVar4);
    }
    (*pcVar4)(param_1 + -0x748,*(undefined4 *)(param_1 + -0x71c));
  }
  return;
}

