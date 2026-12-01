// fsm_stub_dev_init  entry=0010143c

uint fsm_stub_dev_init(long param_1)

{
  int iVar1;
  uint uVar2;
  uint uVar3;
  uint uVar4;
  undefined8 *in_x18;
  code *pcVar5;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  if (param_1 == 0) {
    uVar2 = 0xffffffea;
  }
  else {
    if (((byte)DAT_00108be0 >> 4 & 1) != 0) {
      printk(&DAT_00108fcf,"fsm_stub_dev_init",*(undefined1 *)(param_1 + 0x2c9));
    }
    iVar1 = fsm_check_spkcoef(param_1);
    if (iVar1 != 0) {
      printk(&DAT_0010a0fa,"fsm_stub_dev_init",*(undefined1 *)(param_1 + 0x2c9));
      *(byte *)(param_1 + 0x2a8) = *(byte *)(param_1 + 0x2a8) & 0xfe;
    }
    if ((((byte)DAT_00108be0 >> 4 & 1) == 0) && ((*(byte *)(param_1 + 0x2a8) & 1) != 0)) {
      uVar2 = 0;
    }
    else {
      pcVar5 = *(code **)(param_1 + 0x1f8);
      if (pcVar5 == (code *)0x0) {
        uVar2 = fsm_init_dev_list(param_1);
        if ((uVar2 == 0) && (*(long *)(param_1 + 0x2a0) != 0)) {
          *(byte *)(param_1 + 0x2a8) = *(byte *)(param_1 + 0x2a8) | 1;
          uVar3 = fsm_init_info(param_1);
          pcVar5 = *(code **)(param_1 + 0x1f0);
          if (pcVar5 != (code *)0x0) {
            if (2 < ((ulong)(pcVar5 + -0x108800) >> 3 | (long)pcVar5 << 0x3d)) {
              __cfi_slowpath(0x18f5bb1f4c60bc2,pcVar5);
            }
            uVar2 = (*pcVar5)(param_1);
            uVar3 = uVar2 | uVar3;
          }
          uVar4 = fsm_get_rstrim(param_1);
          pcVar5 = *(code **)(param_1 + 0x240);
          if (pcVar5 == (code *)0x0) {
            printk(&DAT_00109ab3,"fsm_stub_shut_down",*(undefined1 *)(param_1 + 0x2c9));
            uVar2 = 0xffffffea;
          }
          else {
            if (2 < ((ulong)(pcVar5 + -0x108800) >> 3 | (long)pcVar5 << 0x3d)) {
              __cfi_slowpath(0x18f5bb1f4c60bc2,pcVar5);
            }
            uVar2 = (*pcVar5)(param_1);
          }
          uVar2 = uVar4 | uVar3 | uVar2;
          *(uint *)(param_1 + 0x304) = uVar2;
        }
        else {
          printk(&DAT_001094ad,"fsm_stub_dev_init",*(undefined1 *)(param_1 + 0x2c9),uVar2);
        }
      }
      else {
        if (2 < ((ulong)(pcVar5 + -0x108800) >> 3 | (long)pcVar5 << 0x3d)) {
          __cfi_slowpath(0x18f5bb1f4c60bc2,pcVar5);
        }
        uVar2 = (*pcVar5)(param_1);
      }
    }
  }
  return uVar2;
}

