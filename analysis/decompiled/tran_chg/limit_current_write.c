// limit_current_write  entry=00101adc

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

ulong limit_current_write(undefined8 param_1,undefined8 param_2,ulong param_3)

{
  code *pcVar1;
  int iVar2;
  long lVar3;
  long lVar4;
  undefined8 *in_x18;
  undefined8 unaff_x30;
  undefined4 local_3c;
  long local_38;
  
  *in_x18 = unaff_x30;
  local_38 = ___stack_chk_guard;
  local_3c = 0;
  lVar3 = __kmalloc(param_3 + 1,0xdc0);
  if (lVar3 == 0) {
    param_3 = 0xfffffffffffffff4;
  }
  else {
    if (param_3 >> 0x1f != 0) {
                    /* WARNING: Does not return */
      pcVar1 = (code *)SoftwareBreakpoint(0x800,0x101be8);
      (*pcVar1)();
    }
    __check_object_size(lVar3,param_3,0);
    lVar4 = _copy_from_user(lVar3,param_2,param_3);
    if (lVar4 == 0) {
      iVar2 = kstrtoint(lVar3,10,&local_3c);
      if (iVar2 == 0) {
        memtest_input_current = local_3c;
        if (1 < TRAN_THERMAL_LOG) {
          printk(&DAT_00104751);
        }
      }
      else {
        param_3 = 0xffffffffffffffea;
      }
    }
    else {
      param_3 = 0xfffffffffffffff2;
    }
    kfree(lVar3);
  }
  if (___stack_chk_guard != local_38) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return param_3;
}

