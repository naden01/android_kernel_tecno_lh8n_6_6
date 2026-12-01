// f0_cali  entry=0010e504

void f0_cali(long param_1)

{
  undefined4 uVar1;
  uint uVar2;
  uint uVar3;
  int iVar4;
  undefined8 uVar5;
  code *pcVar6;
  undefined8 *in_x18;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  printk(&DAT_00117f6f,"haptic_nv",0x3c8,"f0_cali");
  printk(&DAT_00117776,"haptic_nv",0x390,"upload_lra");
  pcVar6 = *(code **)(*(long *)(param_1 + 0x388) + 0x108);
  if (9 < ((ulong)(pcVar6 + -0x114980) >> 3 | (long)pcVar6 << 0x3d)) {
    __cfi_slowpath(0x288d426c28175a36,pcVar6);
  }
  (*pcVar6)(param_1,0);
  pcVar6 = *(code **)(*(long *)(param_1 + 0x388) + 0x18);
  if (5 < ((ulong)(pcVar6 + -0x1148c0) >> 3 | (long)pcVar6 << 0x3d)) {
    __cfi_slowpath(0x2afca5cad8734755,pcVar6);
  }
  iVar4 = (*pcVar6)(param_1);
  if (iVar4 == 0) {
    printk(&DAT_00117f6f,"haptic_nv",0x3aa,"judge_within_cali_range");
    iVar4 = *(int *)(param_1 + 0x558);
    uVar2 = (100 - *(int *)(param_1 + 0x554)) * iVar4;
    uVar3 = (*(int *)(param_1 + 0x554) + 100) * iVar4;
    printk(&DAT_0011933d,"haptic_nv",0x3b2,"judge_within_cali_range",iVar4,(ulong)uVar2 / 100,
           (ulong)uVar3 / 100,*(undefined4 *)(param_1 + 0x50));
    if (*(uint *)(param_1 + 0x50) < uVar2 / 100) {
      printk(&DAT_00117fbe,"haptic_nv",0x3b5,"judge_within_cali_range");
      uVar5 = 0x20;
      *(undefined4 *)(param_1 + 0x84) = 0x20;
    }
    else {
      if (*(uint *)(param_1 + 0x50) <= uVar3 / 100) {
        pcVar6 = *(code **)(*(long *)(param_1 + 0x388) + 0x90);
        if (0x21 < ((ulong)(pcVar6 + -0x1149f0) >> 3 | (long)pcVar6 << 0x3d)) {
          __cfi_slowpath(0x1eb60b6cdedc3d1a,pcVar6);
        }
        (*pcVar6)(param_1);
        printk(&DAT_00117672,"haptic_nv",0x395,"upload_lra",*(undefined4 *)(param_1 + 0x84));
        uVar1 = *(undefined4 *)(param_1 + 0x84);
        pcVar6 = *(code **)(*(long *)(param_1 + 0x388) + 0x108);
        if (9 < ((ulong)(pcVar6 + -0x114980) >> 3 | (long)pcVar6 << 0x3d)) {
          __cfi_slowpath(0x288d426c28175a36,pcVar6);
        }
        (*pcVar6)(param_1,uVar1);
        goto LAB_0010e6b0;
      }
      printk(&DAT_0011779f,"haptic_nv",0x3bc,"judge_within_cali_range");
      *(undefined4 *)(param_1 + 0x84) = 0x1f;
      uVar5 = 0x1f;
    }
    printk(&DAT_00117672,"haptic_nv",0x395,"upload_lra",uVar5);
    uVar1 = *(undefined4 *)(param_1 + 0x84);
    pcVar6 = *(code **)(*(long *)(param_1 + 0x388) + 0x108);
    if (9 < ((ulong)(pcVar6 + -0x114980) >> 3 | (long)pcVar6 << 0x3d)) {
      __cfi_slowpath(0x288d426c28175a36,pcVar6);
    }
    (*pcVar6)(param_1,uVar1);
  }
  else {
    printk(&DAT_0011a6ae,"haptic_nv",0x3cb,"f0_cali");
LAB_0010e6b0:
    pcVar6 = *(code **)(*(long *)(param_1 + 0x388) + 0x48);
    if (0x21 < ((ulong)(pcVar6 + -0x1149f0) >> 3 | (long)pcVar6 << 0x3d)) {
      __cfi_slowpath(0x1eb60b6cdedc3d1a,pcVar6);
    }
    (*pcVar6)(param_1);
  }
  return;
}

