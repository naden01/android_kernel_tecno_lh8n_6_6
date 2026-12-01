// wd_send_data  entry=001010e8

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void wd_send_data(int param_1)

{
  char *pcVar1;
  undefined8 uVar2;
  undefined8 *in_x18;
  undefined8 unaff_x30;
  undefined8 local_30;
  long local_28;
  
  *in_x18 = unaff_x30;
  local_28 = ___stack_chk_guard;
  local_30 = 0;
  if (g_tid_state == 0) {
    printk(&DAT_0010181c,"wd_send_data");
    goto LAB_001011d0;
  }
  printk(&DAT_00101842,"wd_send_data",param_1);
  local_30 = alloc_msg();
  if (param_1 == 2) {
    pcVar1 = "user_select";
    uVar2 = 10;
LAB_001011a4:
    msg_put_int(&local_30,pcVar1,uVar2);
    submit_msg(&local_30,1,0xd1cb5c7901,"port_water_detect");
  }
  else {
    if (param_1 == 1) {
      pcVar1 = "user_select";
      uVar2 = 5;
      goto LAB_001011a4;
    }
    if (param_1 == 0) {
      pcVar1 = "trigger";
      uVar2 = 1;
      goto LAB_001011a4;
    }
    printk(&DAT_001021a4,"wd_send_data",param_1);
  }
  free_msg(&local_30);
LAB_001011d0:
  if (___stack_chk_guard != local_28) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}

