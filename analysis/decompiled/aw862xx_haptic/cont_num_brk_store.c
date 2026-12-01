// cont_num_brk_store  entry=001053c0

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined8 cont_num_brk_store(long param_1,undefined8 param_2,undefined8 param_3,undefined8 param_4)

{
  int iVar1;
  uint uVar2;
  undefined8 *in_x18;
  long lVar3;
  undefined8 unaff_x30;
  uint local_3c;
  long local_38;
  
  *in_x18 = unaff_x30;
  local_38 = ___stack_chk_guard;
  local_3c = 0;
  lVar3 = *(long *)(param_1 + 0x98);
  iVar1 = kstrtoint(param_3,0x10,&local_3c);
  if (iVar1 == 0) {
    mutex_lock(lVar3 + 0x210);
    uVar2 = local_3c;
    if (6 < local_3c) {
      uVar2 = 7;
    }
    *(uint *)(lVar3 + 0x528) = uVar2;
    haptic_nv_i2c_write_bits(lVar3 + -0xb0,0x78,0xfffffff0);
    mutex_unlock(lVar3 + 0x210);
  }
  else {
    printk(&DAT_0011b087,"haptic_nv",0x4c6,"cont_num_brk_store");
  }
  if (___stack_chk_guard != local_38) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return param_4;
}

