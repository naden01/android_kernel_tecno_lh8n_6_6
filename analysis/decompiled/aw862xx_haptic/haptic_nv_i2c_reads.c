// haptic_nv_i2c_reads  entry=0010ab4c

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int haptic_nv_i2c_reads(long param_1,undefined1 param_2,undefined8 param_3,undefined2 param_4)

{
  int iVar1;
  long lVar2;
  undefined8 *in_x18;
  undefined8 unaff_x30;
  undefined1 local_4c [4];
  undefined2 local_48;
  undefined6 uStack_46;
  undefined1 *local_40;
  undefined1 local_38 [8];
  undefined8 local_30;
  long local_28;
  
  *in_x18 = unaff_x30;
  local_28 = ___stack_chk_guard;
  lVar2 = *(long *)(param_1 + 0x370);
  local_40 = local_4c;
  _local_48 = CONCAT62(0x10000,*(undefined2 *)(lVar2 + 2));
  local_38._4_2_ = param_4;
  local_38._0_4_ = 0x10000;
  local_38 = (undefined1  [8])CONCAT62((uint6)local_38._0_6_ >> 0x10,*(undefined2 *)(lVar2 + 2));
  local_4c[0] = param_2;
  local_30 = param_3;
  iVar1 = i2c_transfer(*(undefined8 *)(lVar2 + 0x18),&local_48,2);
  if (iVar1 < 0) {
    printk(&DAT_0011a4f1,"haptic_nv",0x6b,"haptic_nv_i2c_reads",local_4c[0]);
  }
  else if (iVar1 != 2) {
    printk(&DAT_0011a298,"haptic_nv",0x6f,"haptic_nv_i2c_reads",local_4c[0]);
    iVar1 = -6;
  }
  if (___stack_chk_guard != local_28) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return iVar1;
}

