// fsm_stub_switch_preset  entry=00100918

uint fsm_stub_switch_preset(long param_1)

{
  uint uVar1;
  uint uVar2;
  undefined *puVar3;
  undefined8 *in_x18;
  code *pcVar4;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  if (param_1 == 0) {
    return 0xffffffea;
  }
  if (((DAT_00108bbe & *(ushort *)(param_1 + 0x2d2)) == 0) ||
     (((*(ushort *)(param_1 + 0x2e2) & 0xff) != 0 &&
      (((ushort)DAT_00108bd4 & *(ushort *)(param_1 + 0x2e2)) == 0)))) {
    if ((*(byte *)(param_1 + 0x2e6) >> 2 & 1) == 0) {
      uVar2 = 0;
    }
    else {
      pcVar4 = *(code **)(param_1 + 0x238);
      if (pcVar4 == (code *)0x0) {
        printk(&DAT_00109ab3,"fsm_stub_set_mute",*(undefined1 *)(param_1 + 0x2c9));
        uVar1 = 0xffffffea;
      }
      else {
        if (pcVar4 != __typeid__ZTSFiP7fsm_deviE_global_addr) {
          __cfi_slowpath(0xc7c9098b249cdb70,pcVar4);
        }
        uVar1 = (*pcVar4)(param_1,2);
      }
      usleep_range(30000,0x7531);
      pcVar4 = *(code **)(param_1 + 0x240);
      if (pcVar4 == (code *)0x0) {
        printk(&DAT_00109ab3,"fsm_stub_shut_down",*(undefined1 *)(param_1 + 0x2c9));
        uVar2 = 0xffffffea;
      }
      else {
        if (2 < ((ulong)(pcVar4 + -0x108800) >> 3 | (long)pcVar4 << 0x3d)) {
          __cfi_slowpath(0x18f5bb1f4c60bc2,pcVar4);
        }
        uVar2 = (*pcVar4)(param_1);
      }
      uVar2 = uVar2 | uVar1;
    }
    uVar1 = (uint)*(byte *)(param_1 + 0x2c9);
    puVar3 = &DAT_00109483;
  }
  else {
    if (((DAT_00108be0 >> 5 & 1) == 0) && (*(ushort *)(param_1 + 0x2d4) == DAT_00108bbe)) {
      if (((DAT_00108be0 >> 0x11 & 1) == 0) || ((*(byte *)(param_1 + 0x2e6) >> 2 & 1) != 0)) {
        return 0;
      }
      pcVar4 = *(code **)(param_1 + 0x220);
      if (pcVar4 == (code *)0x0) {
        printk(&DAT_00109ab3,"fsm_stub_start_up",*(undefined1 *)(param_1 + 0x2c9));
        uVar1 = 0xffffffea;
      }
      else {
        if (2 < ((ulong)(pcVar4 + -0x108800) >> 3 | (long)pcVar4 << 0x3d)) {
          __cfi_slowpath(0x18f5bb1f4c60bc2,pcVar4);
        }
        uVar1 = (*pcVar4)(param_1);
      }
      usleep_range(10000,0x2711);
      pcVar4 = *(code **)(param_1 + 0x238);
      if (pcVar4 == (code *)0x0) {
        printk(&DAT_00109ab3,"fsm_stub_set_mute",*(undefined1 *)(param_1 + 0x2c9));
        return uVar1 | 0xffffffea;
      }
      if (pcVar4 != __typeid__ZTSFiP7fsm_deviE_global_addr) {
        __cfi_slowpath(0xc7c9098b249cdb70,pcVar4);
      }
      uVar2 = (*pcVar4)(param_1,0);
      return uVar2 | uVar1;
    }
    pcVar4 = *(code **)(param_1 + 0x210);
    if (pcVar4 != (code *)0x0) {
      if (2 < ((ulong)(pcVar4 + -0x108800) >> 3 | (long)pcVar4 << 0x3d)) {
        __cfi_slowpath(0x18f5bb1f4c60bc2,pcVar4);
      }
      uVar1 = (*pcVar4)(param_1);
      return uVar1;
    }
    if (((DAT_00108be0 >> 0x11 & 1) == 0) || ((*(byte *)(param_1 + 0x2e6) >> 2 & 1) == 0)) {
      uVar1 = 0;
    }
    else {
      pcVar4 = *(code **)(param_1 + 0x238);
      if (pcVar4 == (code *)0x0) {
        printk(&DAT_00109ab3,"fsm_stub_set_mute",*(undefined1 *)(param_1 + 0x2c9));
        uVar2 = 0xffffffea;
      }
      else {
        if (pcVar4 != __typeid__ZTSFiP7fsm_deviE_global_addr) {
          __cfi_slowpath(0xc7c9098b249cdb70,pcVar4);
        }
        uVar2 = (*pcVar4)(param_1,2);
      }
      usleep_range(30000,0x7531);
      pcVar4 = *(code **)(param_1 + 0x240);
      if (pcVar4 == (code *)0x0) {
        printk(&DAT_00109ab3,"fsm_stub_shut_down",*(undefined1 *)(param_1 + 0x2c9));
        uVar1 = 0xffffffea;
      }
      else {
        if (2 < ((ulong)(pcVar4 + -0x108800) >> 3 | (long)pcVar4 << 0x3d)) {
          __cfi_slowpath(0x18f5bb1f4c60bc2,pcVar4);
        }
        uVar1 = (*pcVar4)(param_1);
      }
      uVar1 = uVar1 | uVar2;
    }
    uVar2 = fsm_write_reg_tbl(param_1,DAT_00108bbe);
    uVar2 = uVar2 | uVar1;
    *(ushort *)(param_1 + 0x2d4) = DAT_00108bbe;
    if ((DAT_00108be0._2_1_ >> 1 & 1) != 0) {
      if ((*(byte *)(param_1 + 0x2e6) >> 2 & 1) == 0) {
        pcVar4 = *(code **)(param_1 + 0x220);
        if (pcVar4 == (code *)0x0) {
          printk(&DAT_00109ab3,"fsm_stub_start_up",*(undefined1 *)(param_1 + 0x2c9));
          uVar1 = 0xffffffea;
        }
        else {
          if (2 < ((ulong)(pcVar4 + -0x108800) >> 3 | (long)pcVar4 << 0x3d)) {
            __cfi_slowpath(0x18f5bb1f4c60bc2,pcVar4);
          }
          uVar1 = (*pcVar4)(param_1);
        }
        uVar2 = uVar1 | uVar2;
        usleep_range(10000,0x2711);
      }
      pcVar4 = *(code **)(param_1 + 0x238);
      if (pcVar4 == (code *)0x0) {
        printk(&DAT_00109ab3,"fsm_stub_set_mute",*(undefined1 *)(param_1 + 0x2c9));
        uVar1 = 0xffffffea;
      }
      else {
        if (pcVar4 != __typeid__ZTSFiP7fsm_deviE_global_addr) {
          __cfi_slowpath(0xc7c9098b249cdb70,pcVar4);
        }
        uVar1 = (*pcVar4)(param_1,0);
      }
      uVar2 = uVar1 | uVar2;
      printk(&DAT_00108fb8,"fsm_stub_switch_preset",*(undefined1 *)(param_1 + 0x2c9));
    }
    if (uVar2 == 0) {
      return 0;
    }
    puVar3 = &DAT_00109b17;
    uVar1 = uVar2;
  }
  printk(puVar3,"fsm_stub_switch_preset",uVar1);
  return uVar2;
}

