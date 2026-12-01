// rtp_play  entry=0010fda8

void rtp_play(undefined1 *param_1)

{
  uint uVar1;
  uint uVar2;
  char cVar3;
  ulong uVar4;
  uint uVar5;
  undefined8 *in_x18;
  code *pcVar6;
  int *piVar7;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  while( true ) {
    pcVar6 = *(code **)(*(long *)(param_1 + 0x388) + 0x158);
    if (10 < ((ulong)(pcVar6 + -0x114b20) >> 3 | (long)pcVar6 << 0x3d)) {
      __cfi_slowpath(0xba4a49a8aa2ccb60,pcVar6);
    }
    cVar3 = (*pcVar6)(param_1);
    if (cVar3 != '\0') {
      return;
    }
    if (param_1[7] != '\x04') {
      return;
    }
    piVar7 = *(int **)(param_1 + 0x7a8);
    if (piVar7 == (int *)0x0) break;
    uVar5 = *(uint *)(param_1 + 0x68);
    uVar2 = *(uint *)(param_1 + 900);
    pcVar6 = *(code **)(*(long *)(param_1 + 0x388) + 200);
    if (uVar2 <= uVar5) {
      uVar2 = uVar2 >> 2;
    }
    uVar1 = *piVar7 - uVar5;
    if (uVar2 <= *piVar7 - uVar5) {
      uVar1 = uVar2;
    }
    if (1 < ((ulong)(pcVar6 + -0x114950) >> 3 | (long)pcVar6 << 0x3d)) {
      __cfi_slowpath(0x4247a681b54a0cf7,pcVar6);
      uVar5 = *(uint *)(param_1 + 0x68);
    }
    (*pcVar6)(param_1,(long)piVar7 + (ulong)uVar5 + 4,uVar1);
    piVar7 = *(int **)(param_1 + 0x7a8);
    *(uint *)(param_1 + 0x68) = *(int *)(param_1 + 0x68) + uVar1;
    pcVar6 = *(code **)(*(long *)(param_1 + 0x388) + 0x140);
    if (10 < ((ulong)(pcVar6 + -0x114b20) >> 3 | (long)pcVar6 << 0x3d)) {
      __cfi_slowpath(0xba4a49a8aa2ccb60,pcVar6);
    }
    uVar4 = (*pcVar6)(param_1);
    if (((uVar4 & 0xf) == 0) || (*(int *)(param_1 + 0x68) == *piVar7)) {
      if (*(int *)(param_1 + 0x68) == *piVar7) {
        printk(&DAT_00119f99,"haptic_nv",0x223,"judge_rtp_load_end");
      }
      else {
        printk(&DAT_00118c35,"haptic_nv",0x220,"judge_rtp_load_end");
      }
      *(undefined4 *)(param_1 + 0x68) = 0;
      *param_1 = 0;
      pcVar6 = *(code **)(*(long *)(param_1 + 0x388) + 0x110);
      if (3 < ((ulong)(pcVar6 + -0x1149d0) >> 3 | (long)pcVar6 << 0x3d)) {
        __cfi_slowpath(0x79d8ee8be3446dc5,pcVar6);
      }
      (*pcVar6)(param_1,0);
      return;
    }
  }
  printk(&DAT_0011a8e8,"haptic_nv",0x1f7,"write_rtp_data");
  return;
}

