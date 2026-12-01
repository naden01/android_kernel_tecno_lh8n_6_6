// f0_show  entry=00112438

long f0_show(long param_1,undefined8 param_2,char *param_3)

{
  undefined4 uVar1;
  int iVar2;
  code *pcVar3;
  undefined8 *in_x18;
  long lVar4;
  long lVar5;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  lVar5 = *(long *)(param_1 + 0x98);
  lVar4 = lVar5 + -0xb0;
  mutex_lock(lVar5 + 0x210);
  printk(&DAT_00117776,"haptic_nv",0x390,"upload_lra");
  pcVar3 = *(code **)(*(long *)(lVar5 + 0x2d8) + 0x108);
  if (9 < ((ulong)(pcVar3 + -0x114980) >> 3 | (long)pcVar3 << 0x3d)) {
    __cfi_slowpath(0x288d426c28175a36,pcVar3);
  }
  (*pcVar3)(lVar4,0);
  pcVar3 = *(code **)(*(long *)(lVar5 + 0x2d8) + 0x18);
  if (5 < ((ulong)(pcVar3 + -0x1148c0) >> 3 | (long)pcVar3 << 0x3d)) {
    __cfi_slowpath(0x2afca5cad8734755,pcVar3);
  }
  (*pcVar3)(lVar4);
  printk(&DAT_00117672,"haptic_nv",0x395,"upload_lra",*(undefined4 *)(lVar5 + -0x2c));
  uVar1 = *(undefined4 *)(lVar5 + -0x2c);
  pcVar3 = *(code **)(*(long *)(lVar5 + 0x2d8) + 0x108);
  if (9 < ((ulong)(pcVar3 + -0x114980) >> 3 | (long)pcVar3 << 0x3d)) {
    __cfi_slowpath(0x288d426c28175a36,pcVar3);
  }
  (*pcVar3)(lVar4,uVar1);
  mutex_unlock(lVar5 + 0x210);
  iVar2 = snprintf(param_3,0x1000,"%d\n",(ulong)*(uint *)(lVar5 + -0x60));
  return (long)iVar2;
}

