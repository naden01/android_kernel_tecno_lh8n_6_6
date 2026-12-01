// aw22xxx_task1_store  entry=00100e84

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined8 aw22xxx_task1_store(long param_1,undefined8 param_2,char *param_3,undefined8 param_4)

{
  long lVar1;
  int iVar2;
  undefined8 *in_x18;
  long lVar3;
  undefined8 unaff_x30;
  undefined4 local_2c;
  long local_28;
  
  *in_x18 = unaff_x30;
  local_28 = ___stack_chk_guard;
  local_2c = 0;
  lVar3 = *(long *)(param_1 + 0x98);
  iVar2 = sscanf(param_3,"%x",&local_2c);
  lVar1 = ___stack_chk_guard;
  *(char *)(lVar3 + 0x2f5) = (char)local_2c;
  if (lVar1 != local_28) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail(iVar2);
  }
  return param_4;
}

