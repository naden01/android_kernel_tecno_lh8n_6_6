// tiktap_unlocked_ioctl  entry=00114204

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void tiktap_unlocked_ioctl(undefined8 param_1,int param_2,undefined8 param_3)

{
  long lVar1;
  undefined8 uVar2;
  long lVar3;
  undefined1 *puVar4;
  code *pcVar5;
  undefined1 *puVar6;
  undefined8 *in_x18;
  undefined8 unaff_x30;
  undefined4 local_2c;
  long local_28;
  
  *in_x18 = unaff_x30;
  lVar3 = g_aw_haptic;
  local_28 = ___stack_chk_guard;
  local_2c = 0;
  if (param_2 == 0xff09) {
    lVar1 = g_aw_haptic + 0x2c0;
    puVar6 = *(undefined1 **)(*(undefined1 **)(g_aw_haptic + 0x2b8) + 4);
    **(undefined1 **)(g_aw_haptic + 0x2b8) = 0xff;
    puVar4 = *(undefined1 **)(puVar6 + 4);
    *puVar6 = 0xff;
    puVar6 = *(undefined1 **)(puVar4 + 4);
    *puVar4 = 0xff;
    puVar4 = *(undefined1 **)(puVar6 + 4);
    *puVar6 = 0xff;
    puVar6 = *(undefined1 **)(puVar4 + 4);
    *puVar4 = 0xff;
    puVar4 = *(undefined1 **)(puVar6 + 4);
    *puVar6 = 0xff;
    puVar6 = *(undefined1 **)(puVar4 + 4);
    *puVar4 = 0xff;
    puVar4 = *(undefined1 **)(puVar6 + 4);
    *puVar6 = 0xff;
    puVar6 = *(undefined1 **)(puVar4 + 4);
    *puVar4 = 0xff;
    puVar4 = *(undefined1 **)(puVar6 + 4);
    *puVar6 = 0xff;
    puVar6 = *(undefined1 **)(puVar4 + 4);
    *puVar4 = 0xff;
    puVar4 = *(undefined1 **)(puVar6 + 4);
    *puVar6 = 0xff;
    puVar6 = *(undefined1 **)(puVar4 + 4);
    *puVar4 = 0xff;
    puVar4 = *(undefined1 **)(puVar6 + 4);
    *puVar6 = 0xff;
    *puVar4 = 0xff;
    **(undefined1 **)(puVar4 + 4) = 0xff;
    *(undefined1 *)(lVar3 + 0x27a) = 1;
    mutex_lock(lVar1);
    pcVar5 = *(code **)(*(long *)(lVar3 + 0x388) + 0x48);
    if (0x21 < ((ulong)(pcVar5 + -0x1149f0) >> 3 | (long)pcVar5 << 0x3d)) {
      __cfi_slowpath(0x1eb60b6cdedc3d1a,pcVar5);
    }
    (*pcVar5)(lVar3);
    mutex_unlock(lVar1);
    queue_work_on(0x20,_system_wq,lVar3 + 0x280);
  }
  else {
    if (param_2 == 0xff01) {
      printk(&DAT_00118287,"haptic_nv",0xb8f,"tiktap_unlocked_ioctl");
      local_2c = *(undefined4 *)(lVar3 + 0x50);
LAB_001143c4:
      lVar3 = _copy_to_user(param_3,&local_2c);
      uVar2 = 0;
      if (lVar3 != 0) {
        uVar2 = 0xfffffffffffffff2;
      }
      goto LAB_00114320;
    }
    if (param_2 == 0xff0b) {
      printk(&DAT_001173f2,"haptic_nv",0xb95,"tiktap_unlocked_ioctl");
      puVar6 = *(undefined1 **)(*(undefined1 **)(lVar3 + 0x2b8) + 4);
      **(undefined1 **)(lVar3 + 0x2b8) = 0xff;
      puVar4 = *(undefined1 **)(puVar6 + 4);
      *puVar6 = 0xff;
      puVar6 = *(undefined1 **)(puVar4 + 4);
      *puVar4 = 0xff;
      puVar4 = *(undefined1 **)(puVar6 + 4);
      *puVar6 = 0xff;
      puVar6 = *(undefined1 **)(puVar4 + 4);
      *puVar4 = 0xff;
      puVar4 = *(undefined1 **)(puVar6 + 4);
      *puVar6 = 0xff;
      puVar6 = *(undefined1 **)(puVar4 + 4);
      *puVar4 = 0xff;
      puVar4 = *(undefined1 **)(puVar6 + 4);
      *puVar6 = 0xff;
      puVar6 = *(undefined1 **)(puVar4 + 4);
      *puVar4 = 0xff;
      puVar4 = *(undefined1 **)(puVar6 + 4);
      *puVar6 = 0xff;
      puVar6 = *(undefined1 **)(puVar4 + 4);
      *puVar4 = 0xff;
      puVar4 = *(undefined1 **)(puVar6 + 4);
      *puVar6 = 0xff;
      puVar6 = *(undefined1 **)(puVar4 + 4);
      *puVar4 = 0xff;
      puVar4 = *(undefined1 **)(puVar6 + 4);
      *puVar6 = 0xff;
      *puVar4 = 0xff;
      **(undefined1 **)(puVar4 + 4) = 0xff;
      *(undefined1 *)(lVar3 + 0x27a) = 1;
      mutex_lock(lVar3 + 0x2c0);
      pcVar5 = *(code **)(*(long *)(lVar3 + 0x388) + 0x48);
      if (0x21 < ((ulong)(pcVar5 + -0x1149f0) >> 3 | (long)pcVar5 << 0x3d)) {
        __cfi_slowpath(0x1eb60b6cdedc3d1a,pcVar5);
      }
      (*pcVar5)(lVar3);
      mutex_unlock(lVar3 + 0x2c0);
    }
    else {
      if (param_2 == 0xff02) {
        printk(&DAT_00117e2a,"haptic_nv",0xb89,"tiktap_unlocked_ioctl");
        local_2c = *(undefined4 *)(lVar3 + 0x28);
        goto LAB_001143c4;
      }
      printk(&DAT_0011b18e,"haptic_nv",0xba6,"tiktap_unlocked_ioctl");
    }
  }
  uVar2 = 0;
LAB_00114320:
  if (___stack_chk_guard != local_28) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail(uVar2);
  }
  return;
}

