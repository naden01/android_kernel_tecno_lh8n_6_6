// aw862xx_check_qualify  entry=001057b8

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int aw862xx_check_qualify(long param_1)

{
  int iVar1;
  long lVar2;
  undefined8 *in_x18;
  undefined8 unaff_x30;
  char local_50 [4];
  undefined1 local_4c [4];
  undefined2 local_48;
  undefined6 uStack_46;
  undefined1 *local_40;
  undefined2 local_38;
  undefined6 uStack_36;
  undefined1 *local_30;
  long local_28;
  
  *in_x18 = unaff_x30;
  local_28 = ___stack_chk_guard;
  local_50[0] = '\0';
  printk(&DAT_00117f6f,"haptic_nv",0x50b,"aw862xx_check_qualify");
  local_4c[0] = 100;
  lVar2 = *(long *)(param_1 + 0x370);
  local_40 = local_4c;
  _local_48 = CONCAT62(0x10000,*(undefined2 *)(lVar2 + 2));
  _local_38 = CONCAT62(0x10001,*(undefined2 *)(lVar2 + 2));
  local_30 = local_50;
  iVar1 = i2c_transfer(*(undefined8 *)(lVar2 + 0x18),&local_48,2);
  if (iVar1 < 0) {
    printk(&DAT_0011a4f1,"haptic_nv",0x6b,"haptic_nv_i2c_reads",local_4c[0]);
  }
  else if (iVar1 == 2) {
    if (local_50[0] < '\0') {
      iVar1 = 0;
    }
    else {
      printk(&DAT_00119cd9,"haptic_nv",0x512,"aw862xx_check_qualify");
      iVar1 = -0x22;
    }
  }
  else {
    printk(&DAT_0011a298,"haptic_nv",0x6f,"haptic_nv_i2c_reads",local_4c[0]);
    iVar1 = -6;
  }
  if (___stack_chk_guard != local_28) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return iVar1;
}

