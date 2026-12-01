// aw8624_play_mode  entry=00101cdc

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void aw8624_play_mode(long param_1,undefined1 param_2)

{
  undefined4 *puVar1;
  int iVar2;
  undefined1 *puVar3;
  undefined *puVar4;
  undefined8 uVar5;
  undefined8 uVar6;
  undefined8 uVar7;
  long lVar8;
  undefined8 *in_x18;
  undefined1 uVar9;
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
  switch(param_2) {
  case 0:
    printk(&DAT_0011a0af,"haptic_nv",0xae,"aw8624_play_mode");
    *(undefined1 *)(param_1 + 7) = 0;
    haptic_nv_i2c_write_bits(param_1,3,0xffffffdf,0x20);
    uVar6 = 4;
    uVar5 = 0xfffffffe;
    uVar7 = 1;
    goto LAB_00102060;
  case 1:
    printk(&DAT_0011726a,"haptic_nv",0xb8,"aw8624_play_mode");
    uVar9 = 1;
    goto LAB_00101edc;
  case 2:
    printk(&DAT_00118d6a,"haptic_nv",0xc0,"aw8624_play_mode");
    *(undefined1 *)(param_1 + 7) = 2;
    haptic_nv_i2c_write_bits(param_1,4,0xfffffff3,0);
    puVar1 = (undefined4 *)(param_1 + 0x650);
    if (*(char *)(param_1 + 7) != '\x03') {
      puVar1 = (undefined4 *)(param_1 + 0x654);
    }
    uVar9 = (undefined1)*puVar1;
    goto LAB_00101f18;
  case 3:
    printk(&DAT_0011a0d3,"haptic_nv",0xd8,"aw8624_play_mode");
    *(undefined1 *)(param_1 + 7) = 3;
    uVar6 = 8;
    break;
  case 4:
    printk(&DAT_00118d8f,"haptic_nv",200,"aw8624_play_mode");
    *(undefined1 *)(param_1 + 7) = 4;
    uVar6 = 4;
    break;
  case 5:
    printk(&DAT_00117936,"haptic_nv",0xd0,"aw8624_play_mode");
    uVar9 = 5;
LAB_00101edc:
    uVar6 = 0;
    *(undefined1 *)(param_1 + 7) = uVar9;
    break;
  default:
    printk(&DAT_00119eb7,"haptic_nv",0xe0,"aw8624_play_mode");
    goto LAB_00102064;
  }
  haptic_nv_i2c_write_bits(param_1,4,0xfffffff3,uVar6);
  puVar1 = (undefined4 *)(param_1 + 0x650);
  if (*(char *)(param_1 + 7) != '\x03') {
    puVar1 = (undefined4 *)(param_1 + 0x654);
  }
  uVar9 = (undefined1)*puVar1;
LAB_00101f18:
  puVar3 = (undefined1 *)__kmalloc(2,0xcc0);
  *puVar3 = 0x39;
  puVar3[1] = uVar9;
  iVar2 = i2c_transfer_buffer_flags(*(undefined8 *)(param_1 + 0x370),puVar3,2,0);
  if (iVar2 < 0) {
    printk(&DAT_00118375,"haptic_nv",0x81,"haptic_nv_i2c_writes",0x39);
  }
  kfree(puVar3);
  haptic_nv_i2c_write_bits(param_1,4,0xfffffffe,0);
  local_60[0] = 0;
  local_5c[0] = 2;
  lVar8 = *(long *)(param_1 + 0x370);
  local_50 = local_5c;
  _local_58 = CONCAT62(0x10000,*(undefined2 *)(lVar8 + 2));
  _local_48 = CONCAT62(0x10001,*(undefined2 *)(lVar8 + 2));
  local_40 = local_60;
  iVar2 = i2c_transfer(*(undefined8 *)(lVar8 + 0x18),&local_58,2);
  if (iVar2 < 0) {
    puVar4 = &DAT_0011a4f1;
    uVar6 = 0x6b;
LAB_00102028:
    printk(puVar4,"haptic_nv",uVar6,"haptic_nv_i2c_reads",local_5c[0]);
  }
  else if (iVar2 != 2) {
    puVar4 = &DAT_0011a298;
    uVar6 = 0x6f;
    goto LAB_00102028;
  }
  printk(&DAT_0011a77d,"haptic_nv",0x9b,"aw8624_interrupt_clear",local_60[0]);
  uVar6 = 3;
  uVar5 = 0xffffffdf;
  uVar7 = 0;
LAB_00102060:
  haptic_nv_i2c_write_bits(param_1,uVar6,uVar5,uVar7);
LAB_00102064:
  if (___stack_chk_guard != local_38) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}

