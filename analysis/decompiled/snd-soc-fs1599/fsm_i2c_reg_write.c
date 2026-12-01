// fsm_i2c_reg_write  entry=001080c0

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void fsm_i2c_reg_write(long *param_1,undefined1 param_2,undefined8 param_3)

{
  long *plVar1;
  int iVar2;
  undefined8 uVar3;
  undefined8 *in_x18;
  undefined8 unaff_x30;
  undefined1 local_4c;
  undefined1 local_4b;
  undefined1 local_4a;
  undefined8 local_48;
  undefined1 *local_40;
  long local_38;
  
  *in_x18 = unaff_x30;
  local_38 = ___stack_chk_guard;
  local_48 = 0;
  local_40 = (undefined1 *)0x0;
  if ((param_1 == (long *)0x0) || (*param_1 == 0)) {
    uVar3 = 0xffffffea;
  }
  else {
    local_4b = (undefined1)((ulong)param_3 >> 8);
    local_4a = (undefined1)param_3;
    plVar1 = param_1 + 0x37;
    local_40 = &local_4c;
    local_48 = CONCAT62(0x30000,*(undefined2 *)(*param_1 + 2));
    local_4c = param_2;
    mutex_lock(plVar1);
    iVar2 = i2c_transfer(*(undefined8 *)(*param_1 + 0x18),&local_48,1);
    mutex_unlock(plVar1);
    if (iVar2 != 1) {
      usleep_range(5000,0x1389);
      mutex_lock(plVar1);
      iVar2 = i2c_transfer(*(undefined8 *)(*param_1 + 0x18),&local_48,1);
      mutex_unlock(plVar1);
      if (iVar2 != 1) {
        usleep_range(5000,0x1389);
        mutex_lock(plVar1);
        iVar2 = i2c_transfer(*(undefined8 *)(*param_1 + 0x18),&local_48,1);
        mutex_unlock(plVar1);
        if (iVar2 != 1) {
          usleep_range(5000,0x1389);
          mutex_lock(plVar1);
          iVar2 = i2c_transfer(*(undefined8 *)(*param_1 + 0x18),&local_48,1);
          mutex_unlock(plVar1);
          if (iVar2 != 1) {
            usleep_range(5000,0x1389);
            mutex_lock(plVar1);
            iVar2 = i2c_transfer(*(undefined8 *)(*param_1 + 0x18),&local_48,1);
            mutex_unlock(plVar1);
            if (iVar2 != 1) {
              usleep_range(5000,0x1389);
              printk(&DAT_00109b8f,"fsm_i2c_reg_write",param_2,iVar2);
              uVar3 = 0xfffffffb;
              goto LAB_00108258;
            }
          }
        }
      }
    }
    uVar3 = 0;
  }
LAB_00108258:
  if (___stack_chk_guard != local_38) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail(uVar3);
  }
  return;
}

