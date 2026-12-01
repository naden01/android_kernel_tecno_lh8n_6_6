// sf_store_set_fun  entry=0010b584

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined8 sf_store_set_fun(undefined8 param_1,undefined8 param_2,char *param_3,undefined8 param_4)

{
  undefined8 *in_x18;
  undefined8 unaff_x30;
  undefined4 local_2c;
  long local_28;
  
  *in_x18 = unaff_x30;
  local_28 = ___stack_chk_guard;
  local_2c = 0;
  sscanf(param_3,"%d",&local_2c);
  printk(&DAT_00117678,"sf_store_set_fun",0x68,local_2c);
  printk(&DAT_0011361c,"sf_store_set_fun",0x6a);
  if (___stack_chk_guard != local_28) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return param_4;
}

