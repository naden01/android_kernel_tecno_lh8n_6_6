// aw22xxx_reg_show  entry=001019b4

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

long aw22xxx_reg_show(long param_1,undefined8 param_2,long param_3)

{
  char cVar1;
  int iVar2;
  undefined8 *in_x18;
  long lVar3;
  long lVar4;
  ulong uVar5;
  undefined8 unaff_x30;
  char local_60 [4];
  byte local_5c [4];
  long local_58;
  
  *in_x18 = unaff_x30;
  local_58 = ___stack_chk_guard;
  local_5c[0] = 0;
  local_60[0] = '\0';
  lVar3 = *(long *)(param_1 + 0x98) + -0x10;
  aw22xxx_i2c_read(lVar3,0xff,local_60);
  cVar1 = local_60[0];
  uVar5 = 0;
  lVar4 = 0;
  do {
    if ((cVar1 != '\0') || (((&aw22xxx_reg_access)[uVar5] & 1) != 0)) {
      aw22xxx_i2c_read(lVar3,uVar5 & 0xffffffff,local_5c);
      iVar2 = snprintf((char *)(param_3 + lVar4),0x1000 - lVar4,"reg:0x%02x=0x%02x \n",(uint)uVar5,
                       (uint)local_5c[0]);
      lVar4 = lVar4 + iVar2;
    }
    uVar5 = uVar5 + 1;
  } while (uVar5 != 0x100);
  if (___stack_chk_guard != local_58) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return lVar4;
}

