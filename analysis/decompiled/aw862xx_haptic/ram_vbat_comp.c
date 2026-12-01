// ram_vbat_comp  entry=0010ffec

void ram_vbat_comp(long param_1)

{
  undefined *puVar1;
  undefined8 uVar2;
  undefined8 *in_x18;
  uint uVar3;
  code *pcVar4;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  printk(&DAT_00117f6f,"haptic_nv",0x3dd,"ram_vbat_comp");
  if (*(char *)(param_1 + 0xd) == '\x01') {
    pcVar4 = *(code **)(*(long *)(param_1 + 0x388) + 0x118);
    if (0x21 < ((ulong)(pcVar4 + -0x1149f0) >> 3 | (long)pcVar4 << 0x3d)) {
      __cfi_slowpath(0x1eb60b6cdedc3d1a,pcVar4);
    }
    (*pcVar4)(param_1);
    uVar3 = 0;
    if (*(uint *)(param_1 + 0x58) != 0) {
      uVar3 = (uint)(*(int *)(param_1 + 0x2c) * 0x1068) / *(uint *)(param_1 + 0x58);
    }
    if (0xb3 < (int)uVar3) {
      uVar3 = 0xb3;
      printk(&DAT_00118580,"haptic_nv",999,"ram_vbat_comp",0xb3);
    }
    pcVar4 = *(code **)(*(long *)(param_1 + 0x388) + 0x98);
    if (9 < ((ulong)(pcVar4 + -0x114980) >> 3 | (long)pcVar4 << 0x3d)) {
      __cfi_slowpath(0x288d426c28175a36,pcVar4);
    }
    (*pcVar4)(param_1,uVar3);
    puVar1 = &DAT_001181ab;
    uVar2 = 0x3eb;
  }
  else {
    pcVar4 = *(code **)(*(long *)(param_1 + 0x388) + 0x98);
    if (9 < ((ulong)(pcVar4 + -0x114980) >> 3 | (long)pcVar4 << 0x3d)) {
      __cfi_slowpath(0x288d426c28175a36,pcVar4);
    }
    (*pcVar4)(param_1,*(undefined4 *)(param_1 + 0x2c));
    uVar3 = *(uint *)(param_1 + 0x2c);
    puVar1 = &DAT_00117373;
    uVar2 = 0x3ef;
  }
  printk(puVar1,"haptic_nv",uVar2,"ram_vbat_comp",uVar3);
  return;
}

