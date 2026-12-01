// osc_save_store  entry=001101f0

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined8 osc_save_store(long param_1,undefined8 param_2,undefined8 param_3,undefined8 param_4)

{
  int iVar1;
  undefined8 *in_x18;
  long lVar2;
  undefined8 unaff_x30;
  undefined4 local_2c;
  long local_28;
  
  *in_x18 = unaff_x30;
  local_28 = ___stack_chk_guard;
  local_2c = 0;
  lVar2 = *(long *)(param_1 + 0x98);
  iVar1 = kstrtouint(param_3,0,&local_2c);
  if (-1 < iVar1) {
    *(undefined4 *)(lVar2 + -0x1c) = local_2c;
  }
  if (___stack_chk_guard != local_28) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return param_4;
}

