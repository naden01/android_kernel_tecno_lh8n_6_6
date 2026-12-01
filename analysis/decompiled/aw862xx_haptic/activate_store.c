// activate_store  entry=001137b4

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined8 activate_store(long param_1,undefined8 param_2,undefined8 param_3,undefined8 param_4)

{
  int iVar1;
  undefined4 uVar2;
  code *pcVar3;
  undefined8 *in_x18;
  long lVar4;
  undefined8 unaff_x30;
  uint local_3c;
  long local_38;
  
  *in_x18 = unaff_x30;
  local_38 = ___stack_chk_guard;
  local_3c = 0;
  lVar4 = *(long *)(param_1 + 0x98);
  if (*(char *)(lVar4 + -0xaf) == '\0') {
    printk(&DAT_001177d2,"haptic_nv",0x5f5,"activate_store");
  }
  else {
    iVar1 = kstrtouint(param_3,0,&local_3c);
    if ((-1 < iVar1) && (local_3c < 2)) {
      printk(&DAT_00117ba2,"haptic_nv",0x600,"activate_store",local_3c,
             *(undefined1 *)(lVar4 + -0xa4));
      mutex_lock(lVar4 + 0x210);
      if ((*(uint *)(lVar4 + -0x74) != 0x5f) &&
         (*(uint *)(lVar4 + 0x4c8) <= *(uint *)(lVar4 + -0x74))) {
        uVar2 = 4;
        *(undefined4 *)(lVar4 + -0x7c) = 4;
        pcVar3 = *(code **)(*(long *)(lVar4 + 0x2d8) + 0xf8);
        if (9 < ((ulong)(pcVar3 + -0x114980) >> 3 | (long)pcVar3 << 0x3d)) {
          __cfi_slowpath(0x288d426c28175a36,pcVar3);
          uVar2 = *(undefined4 *)(lVar4 + -0x7c);
        }
        (*pcVar3)(lVar4 + -0xb0,uVar2);
      }
      hrtimer_cancel(lVar4 + 0x248);
      *(uint *)(lVar4 + -0x80) = local_3c;
      mutex_unlock(lVar4 + 0x210);
      queue_work_on(0x20,_system_wq,lVar4 + 0x668);
    }
  }
  if (___stack_chk_guard != local_38) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return param_4;
}

