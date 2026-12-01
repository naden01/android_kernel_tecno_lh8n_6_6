// haptic_erase  entry=0010ef58

undefined8 haptic_erase(long param_1)

{
  undefined8 uVar1;
  undefined8 *in_x18;
  long lVar2;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  lVar2 = *(long *)(param_1 + 0x2d8);
  printk(&DAT_00117f6f,"haptic_nv",0xe23,"haptic_erase");
  if (*(char *)(lVar2 + 2) == '\0') {
    uVar1 = 0;
    *(undefined4 *)(lVar2 + 0x4c) = 0;
    *(undefined4 *)(lVar2 + 0x3c) = 0;
  }
  else {
    uVar1 = 0xffffffde;
  }
  return uVar1;
}

