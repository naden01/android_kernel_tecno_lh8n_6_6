// tran_fp_release  entry=001061c0

undefined8 tran_fp_release(undefined8 param_1,long param_2)

{
  int iVar1;
  undefined8 uVar2;
  code *pcVar3;
  undefined8 *in_x18;
  long lVar4;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  printk(&DAT_001142df,"tran_fp_release",0x776);
  mutex_lock(&device_list_lock);
  lVar4 = *(long *)(param_2 + 0xd8);
  *(undefined8 *)(param_2 + 0xd8) = 0;
  iVar1 = *(int *)(lVar4 + 0x230) + -1;
  *(int *)(lVar4 + 0x230) = iVar1;
  if (iVar1 == 0) {
    pcVar3 = *(code **)(lVar4 + 0x358);
    if (4 < ((ulong)(pcVar3 + -0x10ff70) >> 3 | (long)pcVar3 << 0x3d)) {
      __cfi_slowpath(0xa556e69c3f73342b,pcVar3);
    }
    (*pcVar3)(lVar4);
    if (*(long *)(lVar4 + 0x140) != 0) {
      kfree();
      *(undefined8 *)(lVar4 + 0x140) = 0;
    }
  }
  *(undefined1 *)(lVar4 + 0x234) = 0;
  mutex_unlock(&device_list_lock);
  lVar4 = g_tran_fp_datap;
  uVar2 = 0;
  if (g_fp_name_flg == 8) {
    printk(&DAT_00118f3a,"tran_fp_fasync",0x707,0);
    uVar2 = fasync_helper(0xffffffff,param_2,0,lVar4 + 0x460);
  }
  return uVar2;
}

