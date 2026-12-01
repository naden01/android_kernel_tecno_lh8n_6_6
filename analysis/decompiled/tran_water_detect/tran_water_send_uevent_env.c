// tran_water_send_uevent_env  entry=00100208

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void tran_water_send_uevent_env(long *param_1,uint param_2)

{
  int iVar1;
  char *__s;
  undefined8 uVar2;
  undefined4 uVar3;
  undefined8 *in_x18;
  uint uVar4;
  uint uVar5;
  undefined8 unaff_x30;
  undefined8 local_c8;
  char *local_c0 [3];
  char local_a8 [56];
  char local_70 [56];
  long local_38;
  
  *in_x18 = unaff_x30;
  local_38 = ___stack_chk_guard;
  local_70[0x30] = '\0';
  local_70[0x31] = '\0';
  local_70[0x20] = '\0';
  local_70[0x21] = '\0';
  local_70[0x22] = '\0';
  local_70[0x23] = '\0';
  local_70[0x24] = '\0';
  local_70[0x25] = '\0';
  local_70[0x26] = '\0';
  local_70[0x27] = '\0';
  local_70[0x28] = '\0';
  local_70[0x29] = '\0';
  local_70[0x2a] = '\0';
  local_70[0x2b] = '\0';
  local_70[0x2c] = '\0';
  local_70[0x2d] = '\0';
  local_70[0x2e] = '\0';
  local_70[0x2f] = '\0';
  local_70[0x10] = '\0';
  local_70[0x11] = '\0';
  local_70[0x12] = '\0';
  local_70[0x13] = '\0';
  local_70[0x14] = '\0';
  local_70[0x15] = '\0';
  local_70[0x16] = '\0';
  local_70[0x17] = '\0';
  local_70[0x18] = '\0';
  local_70[0x19] = '\0';
  local_70[0x1a] = '\0';
  local_70[0x1b] = '\0';
  local_70[0x1c] = '\0';
  local_70[0x1d] = '\0';
  local_70[0x1e] = '\0';
  local_70[0x1f] = '\0';
  local_70[0] = '\0';
  local_70[1] = '\0';
  local_70[2] = '\0';
  local_70[3] = '\0';
  local_70[4] = '\0';
  local_70[5] = '\0';
  local_70[6] = '\0';
  local_70[7] = '\0';
  local_70[8] = '\0';
  local_70[9] = '\0';
  local_70[10] = '\0';
  local_70[0xb] = '\0';
  local_70[0xc] = '\0';
  local_70[0xd] = '\0';
  local_70[0xe] = '\0';
  local_70[0xf] = '\0';
  local_a8[0x30] = '\0';
  local_a8[0x31] = '\0';
  local_a8[0x20] = '\0';
  local_a8[0x21] = '\0';
  local_a8[0x22] = '\0';
  local_a8[0x23] = '\0';
  local_a8[0x24] = '\0';
  local_a8[0x25] = '\0';
  local_a8[0x26] = '\0';
  local_a8[0x27] = '\0';
  local_a8[0x28] = '\0';
  local_a8[0x29] = '\0';
  local_a8[0x2a] = '\0';
  local_a8[0x2b] = '\0';
  local_a8[0x2c] = '\0';
  local_a8[0x2d] = '\0';
  local_a8[0x2e] = '\0';
  local_a8[0x2f] = '\0';
  local_a8[0x10] = '\0';
  local_a8[0x11] = '\0';
  local_a8[0x12] = '\0';
  local_a8[0x13] = '\0';
  local_a8[0x14] = '\0';
  local_a8[0x15] = '\0';
  local_a8[0x16] = '\0';
  local_a8[0x17] = '\0';
  local_a8[0x18] = '\0';
  local_a8[0x19] = '\0';
  local_a8[0x1a] = '\0';
  local_a8[0x1b] = '\0';
  local_a8[0x1c] = '\0';
  local_a8[0x1d] = '\0';
  local_a8[0x1e] = '\0';
  local_a8[0x1f] = '\0';
  local_a8[0] = '\0';
  local_a8[1] = '\0';
  local_a8[2] = '\0';
  local_a8[3] = '\0';
  local_a8[4] = '\0';
  local_a8[5] = '\0';
  local_a8[6] = '\0';
  local_a8[7] = '\0';
  local_a8[8] = '\0';
  local_a8[9] = '\0';
  local_a8[10] = '\0';
  local_a8[0xb] = '\0';
  local_a8[0xc] = '\0';
  local_a8[0xd] = '\0';
  local_a8[0xe] = '\0';
  local_a8[0xf] = '\0';
  local_c0[1] = (char *)0x0;
  local_c0[2] = (char *)0x0;
  local_c8 = 1;
  local_c0[0] = (char *)0x0;
  uVar3 = 10;
  if ((param_2 & 1) == 0) {
    uVar3 = 0xb;
  }
  tran_dev_set_prop(param_1[3],uVar3,&local_c8);
  __s = (char *)get_zeroed_page(0xa20);
  if (__s == (char *)0x0) {
    _dev_err((undefined8 *)*param_1 + 2,"out of memory in extcon_set_state\n");
    uVar2 = 0xfffffff4;
  }
  else {
    iVar1 = sprintf(__s,"%s\n",*(undefined8 *)*param_1);
    if (iVar1 < 1) {
      uVar4 = 0;
    }
    else {
      if (__s[iVar1 - 1U] == '\n') {
        __s[iVar1 - 1U] = '\0';
      }
      snprintf(local_70,0x32,"UEVENT_NAME=%s",__s);
      uVar4 = 1;
      local_c0[0] = local_70;
    }
    iVar1 = sprintf(__s,"%d\n",(ulong)(param_2 & 1));
    uVar5 = uVar4;
    if (0 < iVar1) {
      if (__s[iVar1 - 1U] == '\n') {
        __s[iVar1 - 1U] = '\0';
      }
      snprintf(local_a8,0x32,"WATER_STATE=%s",__s);
      uVar5 = uVar4 + 1;
      local_c0[uVar4] = local_a8;
    }
    local_c0[uVar5] = (char *)0x0;
    _dev_err(*param_1 + 0x10,"name_buf:%s\n",local_70);
    _dev_err(*param_1 + 0x10,"state_buf:%s\n",local_a8);
    kobject_uevent_env(*param_1 + 0x10,2,local_c0);
    free_pages(__s,0);
    uVar2 = 0;
  }
  if (___stack_chk_guard != local_38) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail(uVar2);
  }
  return;
}

