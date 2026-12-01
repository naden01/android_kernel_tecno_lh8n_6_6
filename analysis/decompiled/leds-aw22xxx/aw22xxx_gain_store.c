// aw22xxx_gain_store  entry=00100b9c

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined8 aw22xxx_gain_store(long param_1,undefined8 param_2,char *param_3,undefined8 param_4)

{
  undefined8 *in_x18;
  long lVar1;
  long lVar2;
  undefined8 unaff_x30;
  undefined4 local_3c;
  long local_38;
  
  *in_x18 = unaff_x30;
  local_38 = ___stack_chk_guard;
  local_3c = 0;
  lVar2 = *(long *)(param_1 + 0x98);
  lVar1 = lVar2 + -0x10;
  sscanf(param_3,"%x",&local_3c);
  lVar2 = lVar2 + 0x2b0;
  mutex_lock(lVar2);
  aw22xxx_i2c_write(lVar1,0xff,0);
  aw22xxx_i2c_write(lVar1,0xc,1);
  aw22xxx_i2c_write(lVar1,5,0xe1);
  aw22xxx_i2c_write(lVar1,6,0x3f);
  aw22xxx_i2c_write(lVar1,4,7);
  aw22xxx_i2c_write(lVar1,5,0xe2);
  aw22xxx_i2c_write(lVar1,6,0);
  aw22xxx_i2c_write(lVar1,4,7);
  aw22xxx_i2c_write(lVar1,5,0xe0);
  aw22xxx_i2c_write(lVar1,6,local_3c);
  aw22xxx_i2c_write(lVar1,4,7);
  mutex_unlock(lVar2);
  if (___stack_chk_guard != local_38) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return param_4;
}

