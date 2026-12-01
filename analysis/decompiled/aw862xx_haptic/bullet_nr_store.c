// bullet_nr_store  entry=001114e0

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

long bullet_nr_store(long param_1,undefined8 param_2,undefined8 param_3,long param_4)

{
  long lVar1;
  int iVar2;
  undefined8 *in_x18;
  long lVar3;
  undefined8 unaff_x30;
  undefined4 local_3c;
  long local_38;
  
  *in_x18 = unaff_x30;
  local_38 = ___stack_chk_guard;
  lVar3 = *(long *)(param_1 + 0x98);
  local_3c = 0;
  iVar2 = kstrtouint(param_3,0,&local_3c);
  if (iVar2 < 0) {
    param_4 = (long)iVar2;
  }
  else {
    printk(&DAT_00118a20,"haptic_nv",0x8ec,"bullet_nr_store",local_3c);
    lVar1 = lVar3 + 0x210;
    mutex_lock(lVar1);
    *(undefined4 *)(lVar3 + -0x3c) = local_3c;
    mutex_unlock(lVar1);
  }
  if (___stack_chk_guard != local_38) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return param_4;
}

