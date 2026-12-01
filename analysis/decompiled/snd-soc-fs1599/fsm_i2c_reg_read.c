// fsm_i2c_reg_read  entry=00107e94

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void fsm_i2c_reg_read(long *param_1,undefined1 param_2,ushort *param_3)

{
  long *plVar1;
  int iVar2;
  undefined8 uVar3;
  long lVar4;
  undefined8 *in_x18;
  undefined8 unaff_x30;
  ushort local_60 [2];
  undefined1 local_5c [4];
  undefined8 local_58;
  undefined1 *local_50;
  undefined8 local_48;
  undefined1 *local_40;
  long local_38;
  
  *in_x18 = unaff_x30;
  local_38 = ___stack_chk_guard;
  local_48 = 0;
  local_40 = (undefined1 *)0x0;
  local_58 = 0;
  local_50 = (undefined1 *)0x0;
  local_60[0] = 0;
  local_5c[0] = param_2;
  if (param_1 == (long *)0x0) {
    uVar3 = 0xffffffea;
  }
  else {
    uVar3 = 0xffffffea;
    if ((param_3 != (ushort *)0x0) && (lVar4 = *param_1, lVar4 != 0)) {
      local_50 = local_5c;
      local_58 = CONCAT62(0x10000,*(undefined2 *)(lVar4 + 2));
      plVar1 = param_1 + 0x37;
      local_48 = CONCAT62(0x20001,*(undefined2 *)(lVar4 + 2));
      local_40 = (undefined1 *)local_60;
      mutex_lock(plVar1);
      iVar2 = i2c_transfer(*(undefined8 *)(*param_1 + 0x18),&local_58,2);
      mutex_unlock(plVar1);
      if (iVar2 != 2) {
        usleep_range(5000,0x1389);
        mutex_lock(plVar1);
        iVar2 = i2c_transfer(*(undefined8 *)(*param_1 + 0x18),&local_58,2);
        mutex_unlock(plVar1);
        if (iVar2 != 2) {
          usleep_range(5000,0x1389);
          mutex_lock(plVar1);
          iVar2 = i2c_transfer(*(undefined8 *)(*param_1 + 0x18),&local_58,2);
          mutex_unlock(plVar1);
          if (iVar2 != 2) {
            usleep_range(5000,0x1389);
            mutex_lock(plVar1);
            iVar2 = i2c_transfer(*(undefined8 *)(*param_1 + 0x18),&local_58,2);
            mutex_unlock(plVar1);
            if (iVar2 != 2) {
              usleep_range(5000,0x1389);
              mutex_lock(plVar1);
              iVar2 = i2c_transfer(*(undefined8 *)(*param_1 + 0x18),&local_58,2);
              mutex_unlock(plVar1);
              if (iVar2 != 2) {
                usleep_range(5000,0x1389);
                printk(&DAT_0010977e,"fsm_i2c_reg_read",local_5c[0],iVar2);
                uVar3 = 0xfffffffb;
                goto LAB_0010805c;
              }
            }
          }
        }
      }
      uVar3 = 0;
      *param_3 = local_60[0] >> 8 | local_60[0] << 8;
    }
  }
LAB_0010805c:
  if (___stack_chk_guard != local_38) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail(uVar3);
  }
  return;
}

