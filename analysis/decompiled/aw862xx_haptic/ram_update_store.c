// ram_update_store  entry=00112904

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

long ram_update_store(long param_1,undefined8 param_2,undefined8 param_3,long param_4)

{
  code *pcVar1;
  int iVar2;
  undefined8 *in_x18;
  long lVar3;
  undefined8 unaff_x30;
  int local_2c;
  long local_28;
  
  *in_x18 = unaff_x30;
  local_28 = ___stack_chk_guard;
  lVar3 = *(long *)(param_1 + 0x98);
  local_2c = 0;
  iVar2 = kstrtouint(param_3,0,&local_2c);
  if (iVar2 < 0) {
    param_4 = (long)iVar2;
  }
  else if (local_2c != 0) {
    *(undefined2 *)(lVar3 + -0xb0) = 0;
    if (3 < *(uint *)(lVar3 + -0x24)) {
                    /* WARNING: Does not return */
      pcVar1 = (code *)SoftwareBreakpoint(0x5512,0x1129d4);
      (*pcVar1)();
    }
    request_firmware_nowait
              (&__this_module,1,aw_ram_name + (ulong)*(uint *)(lVar3 + -0x24) * 0x40,
               *(undefined8 *)(lVar3 + 0x240),0xcc0,lVar3 + -0xb0,ram_load_cfi_jt);
  }
  if (___stack_chk_guard != local_28) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return param_4;
}

