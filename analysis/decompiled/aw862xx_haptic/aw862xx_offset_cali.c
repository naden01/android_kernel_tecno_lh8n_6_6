// aw862xx_offset_cali  entry=001072e4

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void aw862xx_offset_cali(long param_1)

{
  bool bVar1;
  int iVar2;
  undefined *puVar3;
  undefined8 uVar4;
  long lVar5;
  undefined8 *in_x18;
  int iVar6;
  undefined8 unaff_x30;
  byte local_90 [4];
  undefined1 local_8c [4];
  undefined2 local_88;
  undefined6 uStack_86;
  undefined1 *local_80;
  undefined2 local_78;
  undefined6 uStack_76;
  undefined1 *local_70;
  long local_68;
  
  *in_x18 = unaff_x30;
  local_68 = ___stack_chk_guard;
  local_90[0] = 0;
  printk(&DAT_00117f6f,"haptic_nv",0x287,"aw862xx_offset_cali");
  haptic_nv_i2c_write_bits(param_1,0x43,0xfffffff7,8);
  haptic_nv_i2c_write_bits(param_1,0x52,0xfffffffe,1);
  iVar6 = -2000;
  do {
    local_8c[0] = 0x52;
    lVar5 = *(long *)(param_1 + 0x370);
    _local_88 = CONCAT62(0x10000,*(undefined2 *)(lVar5 + 2));
    _local_78 = CONCAT62(0x10001,*(undefined2 *)(lVar5 + 2));
    local_80 = local_8c;
    local_70 = local_90;
    iVar2 = i2c_transfer(*(undefined8 *)(lVar5 + 0x18),&local_88,2);
    if (iVar2 < 0) {
      uVar4 = 0x6b;
      puVar3 = &DAT_0011a4f1;
LAB_00107414:
      printk(puVar3,"haptic_nv",uVar4,"haptic_nv_i2c_reads",local_8c[0]);
    }
    else if (iVar2 != 2) {
      uVar4 = 0x6f;
      puVar3 = &DAT_0011a298;
      goto LAB_00107414;
    }
    if ((local_90[0] & 1) == 0) goto LAB_00107444;
    bVar1 = iVar6 != -1;
    iVar6 = iVar6 + 1;
  } while (bVar1);
  printk(&DAT_001178f6,"haptic_nv",0x294,"aw862xx_offset_cali");
LAB_00107444:
  haptic_nv_i2c_write_bits(param_1,0x43,0xfffffff7,0);
  if (___stack_chk_guard != local_68) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}

