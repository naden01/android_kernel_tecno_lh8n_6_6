// aw22xxx_effect_store  entry=001014c0

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined8 aw22xxx_effect_store(ulong param_1,undefined8 param_2,char *param_3,undefined8 param_4)

{
  uint uVar1;
  undefined8 *in_x18;
  long lVar2;
  undefined8 unaff_x30;
  undefined4 local_2c;
  long local_28;
  
  *in_x18 = unaff_x30;
  local_28 = ___stack_chk_guard;
  local_2c = 0;
  lVar2 = *(long *)(param_1 + 0x98);
  if (*(int *)(lVar2 + 0x31c) == 1) {
    param_4 = 0xffffffffffffffea;
  }
  else {
    uVar1 = sscanf(param_3,"%d",&local_2c);
    param_1 = (ulong)uVar1;
    *(char *)(lVar2 + 0x2f6) = (char)local_2c;
  }
  if (___stack_chk_guard != local_28) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail(param_1);
  }
  return param_4;
}

