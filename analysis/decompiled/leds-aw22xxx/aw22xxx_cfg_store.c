// aw22xxx_cfg_store  entry=00101620

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined8 aw22xxx_cfg_store(long param_1,undefined8 param_2,char *param_3,undefined8 param_4)

{
  int iVar1;
  undefined8 *in_x18;
  long lVar2;
  undefined8 unaff_x30;
  undefined4 local_2c;
  long local_28;
  
  *in_x18 = unaff_x30;
  local_28 = ___stack_chk_guard;
  lVar2 = *(long *)(param_1 + 0x98);
  local_2c = 0;
  if (*(int *)(lVar2 + 0x31c) == 1) {
    param_4 = 0xffffffffffffffea;
  }
  else {
    iVar1 = sscanf(param_3,"%d",&local_2c);
    if ((iVar1 == 1) && (*(char *)(lVar2 + 0x2f7) = (char)local_2c, (char)local_2c != '\0')) {
      queue_work_on(0x20,_system_wq,lVar2 + 0x238);
    }
  }
  if (___stack_chk_guard != local_28) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return param_4;
}

