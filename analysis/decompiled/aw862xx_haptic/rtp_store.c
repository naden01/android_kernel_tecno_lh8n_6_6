// rtp_store  entry=00110c84

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined8 rtp_store(long param_1,undefined8 param_2,undefined8 param_3,undefined8 param_4)

{
  uint uVar1;
  int iVar2;
  undefined8 *in_x18;
  long lVar3;
  undefined8 unaff_x30;
  uint local_3c;
  long local_38;
  
  *in_x18 = unaff_x30;
  local_38 = ___stack_chk_guard;
  lVar3 = *(long *)(param_1 + 0x98);
  local_3c = 0;
  uVar1 = *(uint *)(lVar3 + -0x34);
  iVar2 = kstrtouint(param_3,0,&local_3c);
  if (iVar2 < 0) {
    printk(&DAT_0011977c,"haptic_nv",0x9c9,"rtp_store");
  }
  else if (*(int *)(lVar3 + 0x2d4) == 0) {
    printk(&DAT_00118230,"haptic_nv",0x9ce,"rtp_store");
  }
  else {
    mutex_lock(lVar3 + 0x210);
    if ((local_3c == 0) || (uVar1 <= local_3c)) {
      *(undefined4 *)(lVar3 + -0x80) = 0;
      if (local_3c != 0) {
        printk(&DAT_00118409,"haptic_nv",0x9da,"rtp_store",local_3c);
      }
    }
    else {
      *(undefined4 *)(lVar3 + -0x80) = 1;
      *(uint *)(lVar3 + -0x28) = local_3c;
    }
    mutex_unlock(lVar3 + 0x210);
    queue_work_on(0x20,_system_wq,lVar3 + 0x3c8);
  }
  if (___stack_chk_guard != local_38) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return param_4;
}

