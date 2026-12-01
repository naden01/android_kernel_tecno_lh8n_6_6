// aw8624_haptic_start  entry=00101674

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void aw8624_haptic_start(long param_1)

{
  undefined4 *puVar1;
  undefined4 uVar2;
  int iVar3;
  undefined1 *puVar4;
  undefined *puVar5;
  undefined8 uVar6;
  long lVar7;
  undefined8 *in_x18;
  undefined8 unaff_x30;
  undefined1 local_60 [4];
  undefined1 local_5c [4];
  undefined2 local_58;
  undefined6 uStack_56;
  undefined1 *local_50;
  undefined2 local_48;
  undefined6 uStack_46;
  undefined1 *local_40;
  long local_38;
  
  *in_x18 = unaff_x30;
  local_38 = ___stack_chk_guard;
  puVar1 = (undefined4 *)(param_1 + 0x650);
  if (*(char *)(param_1 + 7) != '\x03') {
    puVar1 = (undefined4 *)(param_1 + 0x654);
  }
  uVar2 = *puVar1;
  puVar4 = (undefined1 *)__kmalloc(2,0xcc0);
  *puVar4 = 0x39;
  puVar4[1] = (char)uVar2;
  iVar3 = i2c_transfer_buffer_flags(*(undefined8 *)(param_1 + 0x370),puVar4,2,0);
  if (iVar3 < 0) {
    printk(&DAT_00118375,"haptic_nv",0x81,"haptic_nv_i2c_writes",0x39);
  }
  kfree(puVar4);
  haptic_nv_i2c_write_bits(param_1,4,0xfffffffe,0);
  local_60[0] = 0;
  local_5c[0] = 2;
  lVar7 = *(long *)(param_1 + 0x370);
  local_50 = local_5c;
  _local_58 = CONCAT62(0x10000,*(undefined2 *)(lVar7 + 2));
  _local_48 = CONCAT62(0x10001,*(undefined2 *)(lVar7 + 2));
  local_40 = local_60;
  iVar3 = i2c_transfer(*(undefined8 *)(lVar7 + 0x18),&local_58,2);
  if (iVar3 < 0) {
    puVar5 = &DAT_0011a4f1;
    uVar6 = 0x6b;
LAB_001017d4:
    printk(puVar5,"haptic_nv",uVar6,"haptic_nv_i2c_reads",local_5c[0]);
  }
  else if (iVar3 != 2) {
    puVar5 = &DAT_0011a298;
    uVar6 = 0x6f;
    goto LAB_001017d4;
  }
  printk(&DAT_0011a77d,"haptic_nv",0x9b,"aw8624_interrupt_clear",local_60[0]);
  haptic_nv_i2c_write_bits(param_1,3,0xffffffdf,0);
  printk(&DAT_0011b031,"haptic_nv",0xe9,"aw8624_play_go",1);
  haptic_nv_i2c_write_bits(param_1,5,0xfffffffe,1);
  uVar6 = ktime_get();
  *(undefined8 *)(param_1 + 0x270) = uVar6;
  local_60[0] = 0;
  local_5c[0] = 0x47;
  lVar7 = *(long *)(param_1 + 0x370);
  local_50 = local_5c;
  _local_58 = CONCAT62(0x10000,*(undefined2 *)(lVar7 + 2));
  _local_48 = CONCAT62(0x10001,*(undefined2 *)(lVar7 + 2));
  local_40 = local_60;
  iVar3 = i2c_transfer(*(undefined8 *)(lVar7 + 0x18),&local_58,2);
  if (iVar3 < 0) {
    puVar5 = &DAT_0011a4f1;
    uVar6 = 0x6b;
  }
  else {
    if (iVar3 == 2) goto LAB_001018fc;
    puVar5 = &DAT_0011a298;
    uVar6 = 0x6f;
  }
  printk(puVar5,"haptic_nv",uVar6,"haptic_nv_i2c_reads",local_5c[0]);
LAB_001018fc:
  printk(&DAT_0011b064,"haptic_nv",0xfe,"aw8624_play_go",0x47,local_60[0]);
  if (___stack_chk_guard != local_38) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}

