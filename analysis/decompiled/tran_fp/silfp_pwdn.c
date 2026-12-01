// silfp_pwdn  entry=0010eb58

void silfp_pwdn(long param_1,char param_2)

{
  bool bVar1;
  code *pcVar2;
  undefined8 *in_x18;
  long lVar3;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  printk(&DAT_00116f60,"silfp_pwdn",0xd0,"silfp_pwdn",*(undefined4 *)(param_1 + 0x1e8));
  if (param_2 == '\x02') {
    pcVar2 = *(code **)(param_1 + 0x318);
    if (1 < ((ulong)(pcVar2 + -0x10fe28) >> 3 | (long)pcVar2 << 0x3d)) {
      __cfi_slowpath(0x1b8c2353e0d59f4a,pcVar2);
    }
    (*pcVar2)(param_1,0);
    pcVar2 = *(code **)(param_1 + 0x310);
    if (1 < ((ulong)(pcVar2 + -0x10fe28) >> 3 | (long)pcVar2 << 0x3d)) {
      __cfi_slowpath(0x1b8c2353e0d59f4a,pcVar2);
    }
    (*pcVar2)(param_1,0);
    lVar3 = -200;
    do {
      __const_udelay(0x418958);
      bVar1 = lVar3 != -1;
      lVar3 = lVar3 + 1;
    } while (bVar1);
    pcVar2 = *(code **)(param_1 + 0x310);
    if (1 < ((ulong)(pcVar2 + -0x10fe28) >> 3 | (long)pcVar2 << 0x3d)) {
      __cfi_slowpath(0x1b8c2353e0d59f4a,pcVar2);
    }
    (*pcVar2)(param_1,1);
    pcVar2 = *(code **)(param_1 + 0x318);
    if (1 < ((ulong)(pcVar2 + -0x10fe28) >> 3 | (long)pcVar2 << 0x3d)) {
      __cfi_slowpath(0x1b8c2353e0d59f4a,pcVar2);
    }
    (*pcVar2)(param_1,1);
  }
  pinctrl_select_state(*(undefined8 *)(param_1 + 0x200),*(undefined8 *)(param_1 + 0x218));
  if (*(int *)(param_1 + 0x39c) != 0) {
    pinctrl_select_state(*(undefined8 *)(param_1 + 0x200),*(undefined8 *)(param_1 + 0x210));
  }
  if (param_2 == '\x01') {
    pcVar2 = *(code **)(param_1 + 0x318);
    if (1 < ((ulong)(pcVar2 + -0x10fe28) >> 3 | (long)pcVar2 << 0x3d)) {
      __cfi_slowpath(0x1b8c2353e0d59f4a,pcVar2);
    }
    (*pcVar2)(param_1,0);
    pcVar2 = *(code **)(param_1 + 0x310);
    if (1 < ((ulong)(pcVar2 + -0x10fe28) >> 3 | (long)pcVar2 << 0x3d)) {
      __cfi_slowpath(0x1b8c2353e0d59f4a,pcVar2);
    }
    (*pcVar2)(param_1,0);
  }
  return;
}

