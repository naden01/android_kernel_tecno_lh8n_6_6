// haptic_nv_i2c_write_bits  entry=0010ad14

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int haptic_nv_i2c_write_bits(long param_1,undefined1 param_2,byte param_3,byte param_4)

{
  int iVar1;
  undefined1 *puVar2;
  undefined *puVar3;
  undefined8 uVar4;
  long lVar5;
  undefined8 *in_x18;
  undefined8 unaff_x30;
  byte local_70 [4];
  undefined1 local_6c [4];
  undefined2 local_68;
  undefined6 uStack_66;
  undefined1 *local_60;
  undefined2 local_58;
  undefined6 uStack_56;
  undefined1 *local_50;
  long local_48;
  
  local_50 = local_70;
  *in_x18 = unaff_x30;
  local_48 = ___stack_chk_guard;
  local_70[0] = 0;
  lVar5 = *(long *)(param_1 + 0x370);
  local_60 = local_6c;
  _local_68 = CONCAT62(0x10000,*(undefined2 *)(lVar5 + 2));
  _local_58 = CONCAT62(0x10001,*(undefined2 *)(lVar5 + 2));
  local_6c[0] = param_2;
  iVar1 = i2c_transfer(*(undefined8 *)(lVar5 + 0x18),&local_68,2);
  if (iVar1 < 0) {
    printk(&DAT_0011a4f1,"haptic_nv",0x6b,"haptic_nv_i2c_reads",local_6c[0]);
LAB_0010ae98:
    puVar3 = &DAT_0011a129;
    uVar4 = 0x8f;
  }
  else {
    if (iVar1 != 2) {
      printk(&DAT_0011a298,"haptic_nv",0x6f,"haptic_nv_i2c_reads",local_6c[0]);
      iVar1 = -6;
      goto LAB_0010ae98;
    }
    local_70[0] = local_70[0] & param_3 | param_4 & (param_3 ^ 0xff);
    puVar2 = (undefined1 *)kmem_cache_alloc_trace(_memstart_addr,0xcc0,2);
    *puVar2 = param_2;
    puVar2[1] = local_70[0];
    iVar1 = i2c_transfer_buffer_flags(*(undefined8 *)(param_1 + 0x370),puVar2,2,0);
    if (-1 < iVar1) {
      kfree(puVar2);
      iVar1 = 0;
      goto LAB_0010ae10;
    }
    printk(&DAT_00118375,"haptic_nv",0x81,"haptic_nv_i2c_writes",param_2);
    kfree(puVar2);
    puVar3 = &DAT_0011aea7;
    uVar4 = 0x97;
  }
  printk(puVar3,"haptic_nv",uVar4,"haptic_nv_i2c_write_bits",iVar1);
LAB_0010ae10:
  if (___stack_chk_guard != local_48) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return iVar1;
}

