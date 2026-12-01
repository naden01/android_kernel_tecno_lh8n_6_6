// cali_show  entry=00112248

long cali_show(long param_1,undefined8 param_2,char *param_3)

{
  undefined4 uVar1;
  int iVar2;
  code *pcVar3;
  undefined8 *in_x18;
  long lVar4;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  lVar4 = *(long *)(param_1 + 0x98);
  mutex_lock(lVar4 + 0x210);
  printk(&DAT_00117672,"haptic_nv",0x395,"upload_lra",*(undefined4 *)(lVar4 + -0x2c));
  uVar1 = *(undefined4 *)(lVar4 + -0x2c);
  pcVar3 = *(code **)(*(long *)(lVar4 + 0x2d8) + 0x108);
  if (9 < ((ulong)(pcVar3 + -0x114980) >> 3 | (long)pcVar3 << 0x3d)) {
    __cfi_slowpath(0x288d426c28175a36,pcVar3);
  }
  (*pcVar3)(lVar4 + -0xb0,uVar1);
  pcVar3 = *(code **)(*(long *)(lVar4 + 0x2d8) + 0x18);
  if (5 < ((ulong)(pcVar3 + -0x1148c0) >> 3 | (long)pcVar3 << 0x3d)) {
    __cfi_slowpath(0x2afca5cad8734755,pcVar3);
  }
  (*pcVar3)(lVar4 + -0xb0);
  mutex_unlock(lVar4 + 0x210);
  iVar2 = snprintf(param_3,0x1000,"%d\n",(ulong)*(uint *)(lVar4 + -0x60));
  return (long)iVar2;
}

