// aw22xxx_task0_store  entry=00100f44

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined8 aw22xxx_task0_store(long param_1,undefined8 param_2,char *param_3,undefined8 param_4)

{
  undefined8 *in_x18;
  long lVar1;
  undefined8 unaff_x30;
  undefined4 local_2c;
  long local_28;
  
  *in_x18 = unaff_x30;
  local_28 = ___stack_chk_guard;
  local_2c = 0;
  lVar1 = *(long *)(param_1 + 0x98);
  sscanf(param_3,"%x",&local_2c);
  *(char *)(lVar1 + 0x2f4) = (char)local_2c;
  queue_work_on(0x20,_system_wq,lVar1 + 0x1d8);
  if (___stack_chk_guard != local_28) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return param_4;
}

