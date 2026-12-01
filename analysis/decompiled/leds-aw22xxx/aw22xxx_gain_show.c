// aw22xxx_gain_show  entry=00100b10

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

long aw22xxx_gain_show(long param_1,undefined8 param_2,char *param_3)

{
  int iVar1;
  undefined8 *in_x18;
  undefined8 unaff_x30;
  byte local_2c [4];
  long local_28;
  
  *in_x18 = unaff_x30;
  local_28 = ___stack_chk_guard;
  local_2c[0] = 0;
  aw22xxx_i2c_read(*(long *)(param_1 + 0x98) + -0x10,0xe,local_2c);
  iVar1 = snprintf(param_3,0x1000,"gain = 0x%02x\n",(uint)local_2c[0]);
  if (___stack_chk_guard != local_28) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return (long)iVar1;
}

