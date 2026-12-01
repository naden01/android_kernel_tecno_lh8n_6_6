// ta_dev_set_usb_ctrl_hvdcp20  entry=00104330

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void ta_dev_set_usb_ctrl_hvdcp20(long param_1,undefined4 param_2)

{
  long lVar1;
  undefined8 uVar2;
  undefined8 *in_x18;
  long lVar3;
  undefined8 unaff_x30;
  undefined8 local_30;
  long local_28;
  
  *in_x18 = unaff_x30;
  local_28 = ___stack_chk_guard;
  local_30 = 0;
  if (param_1 == 0) {
    uVar2 = 0xffffffea;
  }
  else {
    lVar3 = *(long *)(param_1 + 0x6c0);
    lVar1 = *(long *)(lVar3 + 0x18);
    if (lVar1 == 0) {
      lVar1 = tran_get_by_name("usb_control");
      *(long *)(lVar3 + 0x18) = lVar1;
    }
    local_30 = CONCAT44(local_30._4_4_,param_2);
    uVar2 = tran_dev_set_prop(lVar1,0xf,&local_30);
  }
  if (___stack_chk_guard != local_28) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail(uVar2);
  }
  return;
}

