// fsm_probe  entry=00104b24

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint fsm_probe(long param_1,undefined1 param_2)

{
  undefined *puVar1;
  undefined *puVar2;
  undefined2 uVar3;
  uint uVar4;
  uint uVar5;
  ulong uVar6;
  undefined8 *in_x18;
  undefined8 unaff_x30;
  undefined2 local_3c [2];
  long local_38;
  
  *in_x18 = unaff_x30;
  local_38 = ___stack_chk_guard;
  if (param_1 == 0) {
    uVar5 = 0xffffffea;
  }
  else {
    mutex_lock(&g_fsm_mutex);
    *(undefined1 *)(param_1 + 0x2c9) = param_2;
    local_3c[0] = 0;
    uVar4 = fsm_i2c_reg_read(param_1,1,local_3c);
    if (uVar4 != 0) {
      local_3c[0] = 0;
      printk(&DAT_0010a0d9,"fsm_reg_read",*(undefined1 *)(param_1 + 0x2c9),1,0,uVar4);
    }
    uVar3 = local_3c[0];
    uVar5 = fsm_detect_device(param_1,local_3c[0]);
    uVar5 = uVar5 | uVar4;
    if (uVar5 == 0) {
      printk(&DAT_00109d5c,"fsm_probe",*(ushort *)(param_1 + 0x2c8) >> 8,uVar3);
      *(undefined8 *)(param_1 + 0x2ce) = 0;
      puVar1 = (undefined *)(param_1 + 8);
      *(undefined2 *)(param_1 + 0x2ca) = uVar3;
      *(ushort *)(param_1 + 0x2e2) = (ushort)*(byte *)(param_1 + 0x2e2);
      *(undefined **)(param_1 + 8) = puVar1;
      *(undefined **)(param_1 + 0x10) = puVar1;
      puVar2 = fsm_dev_list;
      uVar6 = __list_add_valid(puVar1,&fsm_dev_list,fsm_dev_list);
      if ((uVar6 & 1) != 0) {
        *(undefined **)(puVar2 + 8) = puVar1;
        *(undefined **)(param_1 + 8) = puVar2;
        *(undefined ***)(param_1 + 0x10) = &fsm_dev_list;
        fsm_dev_list = puVar1;
      }
      uVar5 = 0;
      g_fsm_config = g_fsm_config + '\x01';
    }
    else {
      *(ushort *)(param_1 + 0x2c8) = *(ushort *)(param_1 + 0x2c8) & 0xff;
    }
    mutex_unlock(&g_fsm_mutex);
  }
  if (___stack_chk_guard != local_38) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return uVar5;
}

