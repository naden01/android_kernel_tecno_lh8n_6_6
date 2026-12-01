// aw22xxx_imax_store  entry=001013b0

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined8 aw22xxx_imax_store(long param_1,undefined8 param_2,char *param_3,undefined8 param_4)

{
  code *pcVar1;
  byte bVar2;
  undefined8 *in_x18;
  long lVar3;
  undefined8 unaff_x30;
  uint local_3c;
  long local_38;
  
  *in_x18 = unaff_x30;
  local_38 = ___stack_chk_guard;
  local_3c = 0;
  lVar3 = *(long *)(param_1 + 0x98);
  sscanf(param_3,"%x",&local_3c);
  *(uint *)(lVar3 + 0x2ec) = local_3c;
  if (0xc < local_3c) {
                    /* WARNING: Does not return */
    pcVar1 = (code *)SoftwareBreakpoint(0x5512,0x10147c);
    (*pcVar1)();
  }
  bVar2 = (&aw22xxx_imax_code)[local_3c];
  lVar3 = lVar3 + -0x10;
  if (0xe < bVar2) {
    bVar2 = 0xf;
  }
  aw22xxx_i2c_write(lVar3,0xff,0);
  aw22xxx_i2c_write(lVar3,0xb,bVar2);
  if (___stack_chk_guard != local_38) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return param_4;
}

