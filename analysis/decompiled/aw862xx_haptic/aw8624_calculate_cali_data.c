// aw8624_calculate_cali_data  entry=001030e8

void aw8624_calculate_cali_data(long param_1)

{
  char cVar1;
  uint uVar2;
  int iVar3;
  undefined8 *in_x18;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  cVar1 = *(char *)(param_1 + 8);
  iVar3 = *(int *)(param_1 + 0x50) * 0x19;
  uVar2 = 0;
  if (iVar3 != 0) {
    uVar2 = ((*(int *)(param_1 + 0x50) - *(int *)(param_1 + 0x558)) * 100000) / iVar3;
  }
  if ((int)uVar2 < 0) {
    uVar2 = -uVar2;
    iVar3 = 0x20;
    if (cVar1 != '\x01') {
      iVar3 = 0x10;
    }
    if (uVar2 % 10 < 5) {
      uVar2 = iVar3 - uVar2 / 10;
    }
    else {
      uVar2 = iVar3 + ~(uVar2 / 10);
    }
  }
  else if (uVar2 % 10 < 5) {
    iVar3 = 0x20;
    if (cVar1 != '\x01') {
      iVar3 = 0x10;
    }
    uVar2 = uVar2 / 10 + iVar3;
  }
  else {
    iVar3 = 0x21;
    if (cVar1 != '\x01') {
      iVar3 = 0x11;
    }
    uVar2 = iVar3 + uVar2 / 10;
  }
  if (cVar1 == '\x01') {
    if ((int)uVar2 < 0x20) {
      uVar2 = (uVar2 & 0xff) + 0x20;
    }
    else {
      uVar2 = (uVar2 & 0xff) - 0x20;
    }
  }
  else if (((int)uVar2 < 0x10) || ((uVar2 & 0xfffffff0) == 0x20)) {
    uVar2 = (uVar2 & 0xff) + 0x10;
  }
  else {
    uVar2 = uVar2 + 0xf0;
  }
  *(uint *)(param_1 + 0x84) = uVar2 & 0xff;
  printk(&DAT_00117ec5,"haptic_nv",0x28a,"aw8624_calculate_cali_data");
  return;
}

