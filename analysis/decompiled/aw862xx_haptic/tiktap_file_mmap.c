// tiktap_file_mmap  entry=00114568

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int tiktap_file_mmap(undefined8 param_1,long *param_2)

{
  long lVar1;
  int iVar2;
  long lVar3;
  undefined *puVar4;
  undefined8 uVar5;
  ulong uVar6;
  undefined8 *in_x18;
  long lVar7;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  lVar1 = g_aw_haptic;
  if (param_2 == (long *)0x0) {
LAB_001145a8:
    uVar6 = (long)(*(ulong *)(lVar1 + 0x2b8) << 8) >> 8;
    if ((uVar6 ^ 0xffffff8000000000) < (-1L << (_vabits_actual - 1U & 0x3f)) + 0x8000000000U) {
      uVar6 = _memstart_addr + (*(ulong *)(lVar1 + 0x2b8) & 0x7fffffffff);
    }
    else {
      uVar6 = uVar6 - _kimage_voffset;
    }
    iVar2 = remap_pfn_range(param_2,*param_2,uVar6 >> 0xc,param_2[1] - *param_2,param_2[9]);
    if (iVar2 == 0) {
      puVar4 = &DAT_00118ec1;
      uVar5 = 0xbd8;
    }
    else {
      puVar4 = &DAT_0011a1c1;
      uVar5 = 0xbd4;
    }
    printk(puVar4,"haptic_nv",uVar5,"tiktap_file_mmap");
  }
  else {
    lVar3 = sp_el0;
    lVar7 = param_2[9];
    lVar3 = vm_get_page_prot(*(ulong *)(*(long *)(lVar3 + 0x518) + 0x100) | 0xfb);
    if (lVar7 == lVar3) {
      if (param_2[1] - *param_2 == 0x4000) goto LAB_001145a8;
      puVar4 = &DAT_00117bd8;
      uVar5 = 0xbcb;
    }
    else {
      puVar4 = &DAT_0011adfc;
      uVar5 = 0xbc5;
    }
    printk(puVar4,"haptic_nv",uVar5,"tiktap_file_mmap");
    iVar2 = -1;
  }
  return iVar2;
}

