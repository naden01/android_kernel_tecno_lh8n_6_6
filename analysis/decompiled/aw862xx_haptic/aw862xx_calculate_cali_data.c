// aw862xx_calculate_cali_data  entry=00107f24

void aw862xx_calculate_cali_data(long param_1)

{
  uint uVar1;
  int iVar2;
  int iVar3;
  undefined8 *in_x18;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  iVar2 = *(int *)(param_1 + 0x50) * 0x18;
  uVar1 = 0;
  if (iVar2 != 0) {
    uVar1 = ((*(int *)(param_1 + 0x50) - *(int *)(param_1 + 0x558)) * 100000) / iVar2;
  }
  printk(&DAT_0011a5f9,"haptic_nv",0x2ae,"aw862xx_calculate_cali_data",uVar1);
  if ((int)uVar1 < 0) {
    if (-uVar1 % 10 < 5) {
      iVar2 = 0x20;
    }
    else {
      iVar2 = 0x1f;
    }
    iVar2 = iVar2 - -uVar1 / 10;
  }
  else if (uVar1 % 10 < 5) {
    iVar2 = uVar1 / 10 + 0x20;
  }
  else {
    iVar2 = uVar1 / 10 + 0x21;
  }
  iVar3 = 0x20;
  if (0x1f < iVar2) {
    iVar3 = 0xe0;
  }
  *(uint *)(param_1 + 0x84) = iVar3 + iVar2 & 0xff;
  printk(&DAT_00117ec5,"haptic_nv",0x2c0,"aw862xx_calculate_cali_data");
  return;
}

