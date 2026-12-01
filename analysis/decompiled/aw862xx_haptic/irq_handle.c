// irq_handle  entry=0010ccec

undefined8 irq_handle(undefined8 param_1,char *param_2)

{
  int iVar1;
  undefined8 *in_x18;
  code *pcVar2;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  printk(&DAT_00117f6f,"haptic_nv",0x245,"irq_handle");
  do {
    pcVar2 = *(code **)(*(long *)(param_2 + 0x388) + 0x10);
    if (5 < ((ulong)(pcVar2 + -0x1148c0) >> 3 | (long)pcVar2 << 0x3d)) {
      __cfi_slowpath(0x2afca5cad8734755,pcVar2);
    }
    iVar1 = (*pcVar2)(param_2);
    if (param_2[4] == '\0') {
      return 1;
    }
    if (iVar1 == 1) {
      if (*param_2 == '\0') {
        printk(&DAT_001192ba,"haptic_nv",0x253,"irq_handle",0);
      }
      else {
        mutex_lock(param_2 + 0x340);
        rtp_play(param_2);
        mutex_unlock(param_2 + 0x340);
      }
    }
    if (param_2[7] != '\x04') {
      pcVar2 = *(code **)(*(long *)(param_2 + 0x388) + 0x110);
      if (3 < ((ulong)(pcVar2 + -0x1149d0) >> 3 | (long)pcVar2 << 0x3d)) {
        __cfi_slowpath(0x79d8ee8be3446dc5,pcVar2);
      }
      (*pcVar2)(param_2,0);
    }
  } while (iVar1 != 0);
  printk(&DAT_0011931e,"haptic_nv",0x25b,"irq_handle");
  return 1;
}

