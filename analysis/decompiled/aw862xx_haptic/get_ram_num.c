// get_ram_num  entry=0010fa08

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void get_ram_num(long param_1)

{
  uint uVar1;
  code *pcVar2;
  undefined8 *in_x18;
  undefined8 unaff_x30;
  int local_3c;
  long local_38;
  
  *in_x18 = unaff_x30;
  local_38 = ___stack_chk_guard;
  local_3c = 0;
  printk(&DAT_00117f6f,"haptic_nv",0x280,"get_ram_num");
  if (*(char *)(param_1 + 1) == '\0') {
    printk(&DAT_00118bee,"haptic_nv",0x282,"get_ram_num");
  }
  else {
    mutex_lock(param_1 + 0x2c0);
    pcVar2 = *(code **)(*(long *)(param_1 + 0x388) + 0x48);
    if (0x21 < ((ulong)(pcVar2 + -0x1149f0) >> 3 | (long)pcVar2 << 0x3d)) {
      __cfi_slowpath(0x1eb60b6cdedc3d1a,pcVar2);
    }
    (*pcVar2)(param_1);
    pcVar2 = *(code **)(*(long *)(param_1 + 0x388) + 0x68);
    if (3 < ((ulong)(pcVar2 + -0x1149d0) >> 3 | (long)pcVar2 << 0x3d)) {
      __cfi_slowpath(0x79d8ee8be3446dc5,pcVar2);
    }
    (*pcVar2)(param_1,1);
    pcVar2 = *(code **)(*(long *)(param_1 + 0x388) + 0x128);
    if (1 < ((ulong)(pcVar2 + -0x114b00) >> 3 | (long)pcVar2 << 0x3d)) {
      __cfi_slowpath(0x7c2752fa94f10174,pcVar2);
    }
    (*pcVar2)(param_1,&local_3c);
    uVar1 = local_3c + ~*(uint *)(param_1 + 900);
    *(char *)(param_1 + 0x378) = (char)(uVar1 >> 2);
    printk(&DAT_00119dc3,"haptic_nv",0x28e,"get_ram_num",local_3c,uVar1 >> 2 & 0xff);
    pcVar2 = *(code **)(*(long *)(param_1 + 0x388) + 0x68);
    if (3 < ((ulong)(pcVar2 + -0x1149d0) >> 3 | (long)pcVar2 << 0x3d)) {
      __cfi_slowpath(0x79d8ee8be3446dc5,pcVar2);
    }
    (*pcVar2)(param_1,0);
    mutex_unlock(param_1 + 0x2c0);
  }
  if (___stack_chk_guard != local_38) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}

