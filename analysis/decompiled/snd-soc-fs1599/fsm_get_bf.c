// fsm_get_bf  entry=00102c88

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int fsm_get_bf(long param_1,undefined8 param_2,undefined2 *param_3)

{
  uint uVar1;
  int iVar2;
  undefined8 *in_x18;
  undefined8 unaff_x30;
  uint local_3c;
  long local_38;
  
  *in_x18 = unaff_x30;
  local_38 = ___stack_chk_guard;
  local_3c = 0;
  if (param_1 == 0) {
    iVar2 = -0x16;
  }
  else {
    local_3c = (uint)(ushort)param_2;
    iVar2 = fsm_reg_multiread(param_1,param_2,(ulong)&local_3c | 2);
    if (iVar2 == 0) {
      iVar2 = 0;
      if (param_3 != (undefined2 *)0x0) {
        uVar1 = (ushort)local_3c >> 8 & 0xf;
        *param_3 = (short)((~(-1 << (ulong)(((ushort)local_3c >> 0xc) + 1)) << (ulong)uVar1 &
                           local_3c >> 0x10) >> (ulong)uVar1);
      }
    }
    else {
      printk(&DAT_00109980,"fsm_get_bf",(uint)param_2 & 0xffff);
    }
  }
  if (___stack_chk_guard != local_38) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return iVar2;
}

