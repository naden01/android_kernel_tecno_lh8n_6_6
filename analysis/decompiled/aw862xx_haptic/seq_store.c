// seq_store  entry=0011307c

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined8 seq_store(long param_1,undefined8 param_2,char *param_3,undefined8 param_4)

{
  int iVar1;
  code *pcVar2;
  undefined8 *in_x18;
  long lVar3;
  undefined8 unaff_x30;
  undefined8 local_40;
  long local_38;
  
  *in_x18 = unaff_x30;
  local_38 = ___stack_chk_guard;
  lVar3 = *(long *)(param_1 + 0x98);
  local_40 = 0;
  iVar1 = sscanf(param_3,"%X %X",(uint *)&local_40,(uint *)((ulong)&local_40 | 4));
  if (iVar1 == 2) {
    if ((uint)local_40 < 8) {
      if (local_40._4_4_ <= *(byte *)(lVar3 + 0x2c8)) {
        printk(&DAT_0011a716,"haptic_nv",0x6b4,"seq_store");
        mutex_lock(lVar3 + 0x210);
        if ((uint)local_40 < 8) {
          *(char *)(lVar3 + -0xa2 + (local_40 & 0xffffffff)) = (char)(local_40 >> 0x20);
          pcVar2 = *(code **)(*(long *)(lVar3 + 0x2d8) + 0xa8);
          if (5 < ((ulong)(pcVar2 + -0x114900) >> 3 | (long)pcVar2 << 0x3d)) {
            __cfi_slowpath(0x280e06efeabacbd6,pcVar2);
          }
          if ((uint)local_40 < 8) {
            (*pcVar2)(lVar3 + -0xb0,local_40 & 0xffffffff,
                      *(undefined1 *)(lVar3 + -0xa2 + (local_40 & 0xffffffff)));
            mutex_unlock(lVar3 + 0x210);
            goto LAB_001130d8;
          }
        }
                    /* WARNING: Does not return */
        pcVar2 = (code *)SoftwareBreakpoint(0x5512,0x1131dc);
        (*pcVar2)();
      }
    }
    printk(&DAT_00117b77,"haptic_nv",0x6b1,"seq_store");
  }
LAB_001130d8:
  if (___stack_chk_guard != local_38) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return param_4;
}

