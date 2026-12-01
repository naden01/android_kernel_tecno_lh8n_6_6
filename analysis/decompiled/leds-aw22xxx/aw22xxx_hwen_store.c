// aw22xxx_hwen_store  entry=00101820

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined8 aw22xxx_hwen_store(long param_1,undefined8 param_2,char *param_3,undefined8 param_4)

{
  int iVar1;
  undefined8 uVar2;
  undefined8 *in_x18;
  long lVar3;
  undefined8 unaff_x30;
  int local_3c;
  long local_38;
  
  *in_x18 = unaff_x30;
  local_38 = ___stack_chk_guard;
  lVar3 = *(long *)(param_1 + 0x98);
  local_3c = 0;
  iVar1 = sscanf(param_3,"%x",&local_3c);
  if (iVar1 == 1) {
    if (local_3c == 1) {
      aw22xxx_hw_reset(lVar3 + -0x10);
    }
    else {
      printk(&DAT_00105385,"aw22xxx_hw_off");
      if ((lVar3 + -0x10 == 0) || (0x1ff < *(uint *)(lVar3 + 0x2e0))) {
        _dev_err(*(undefined8 *)(lVar3 + -8),"%s:  failed\n","aw22xxx_hw_off");
      }
      else {
        uVar2 = gpio_to_desc();
        gpiod_set_raw_value_cansleep(uVar2,0);
        msleep(1);
      }
    }
  }
  if (___stack_chk_guard != local_38) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return param_4;
}

