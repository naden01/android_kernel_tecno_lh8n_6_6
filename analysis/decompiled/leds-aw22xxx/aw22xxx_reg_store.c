// aw22xxx_reg_store  entry=00101ab4

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined8 aw22xxx_reg_store(long param_1,undefined8 param_2,char *param_3,undefined8 param_4)

{
  int iVar1;
  undefined8 *in_x18;
  long lVar2;
  undefined8 unaff_x30;
  undefined8 local_30;
  long local_28;
  
  *in_x18 = unaff_x30;
  local_28 = ___stack_chk_guard;
  lVar2 = *(long *)(param_1 + 0x98);
  local_30 = 0;
  iVar1 = sscanf(param_3,"%x %x",(uint *)&local_30,(uint *)((ulong)&local_30 | 4));
  if (iVar1 == 2) {
    aw22xxx_i2c_write(lVar2 + -0x10,local_30 & 0xffffffff,local_30._4_4_);
  }
  if (___stack_chk_guard != local_28) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return param_4;
}

