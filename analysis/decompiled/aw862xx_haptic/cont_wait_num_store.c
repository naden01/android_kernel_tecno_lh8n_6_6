// cont_wait_num_store  entry=0010aa20

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined8
cont_wait_num_store(long param_1,undefined8 param_2,undefined8 param_3,undefined8 param_4)

{
  undefined4 uVar1;
  int iVar2;
  undefined1 *puVar3;
  undefined8 *in_x18;
  long lVar4;
  undefined8 unaff_x30;
  undefined4 local_4c;
  long local_48;
  
  *in_x18 = unaff_x30;
  local_48 = ___stack_chk_guard;
  local_4c = 0;
  lVar4 = *(long *)(param_1 + 0x98);
  iVar2 = kstrtoint(param_3,0x10,&local_4c);
  if (iVar2 == 0) {
    mutex_lock(lVar4 + 0x210);
    uVar1 = local_4c;
    *(undefined4 *)(lVar4 + 0x634) = local_4c;
    puVar3 = (undefined1 *)__kmalloc(2,0xcc0);
    *puVar3 = 0x1b;
    puVar3[1] = (char)uVar1;
    iVar2 = i2c_transfer_buffer_flags(*(undefined8 *)(lVar4 + 0x2c0),puVar3,2,0);
    if (iVar2 < 0) {
      printk(&DAT_00118375,"haptic_nv",0x81,"haptic_nv_i2c_writes",0x1b);
    }
    kfree(puVar3);
    mutex_unlock(lVar4 + 0x210);
  }
  else {
    printk(&DAT_0011b087,"haptic_nv",0x530,"cont_wait_num_store");
  }
  if (___stack_chk_guard != local_48) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return param_4;
}

