// aw22xxx_rgb_store  entry=00101120

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined8 aw22xxx_rgb_store(long param_1,undefined8 param_2,char *param_3,undefined8 param_4)

{
  code *pcVar1;
  int iVar2;
  undefined8 *in_x18;
  long lVar3;
  undefined8 unaff_x30;
  undefined8 local_30;
  long local_28;
  
  *in_x18 = unaff_x30;
  local_28 = ___stack_chk_guard;
  local_30 = 0;
  lVar3 = *(long *)(param_1 + 0x98);
  iVar2 = sscanf(param_3,"%x %x",(uint *)&local_30,(uint *)((ulong)&local_30 | 4));
  if (8 < (uint)local_30) {
                    /* WARNING: Does not return */
    pcVar1 = (code *)SoftwareBreakpoint(0x5512,0x1011bc);
    (*pcVar1)();
  }
  *(undefined4 *)(lVar3 + (local_30 & 0xffffffff) * 4 + 0x2f8) = local_30._4_4_;
  if (___stack_chk_guard != local_28) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail(iVar2);
  }
  return param_4;
}

