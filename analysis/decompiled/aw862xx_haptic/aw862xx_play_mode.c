// aw862xx_play_mode  entry=00106d14

void aw862xx_play_mode(long param_1,byte param_2)

{
  undefined4 uVar1;
  int iVar2;
  undefined1 *puVar3;
  undefined2 *puVar4;
  undefined8 uVar5;
  undefined1 uVar6;
  undefined8 *in_x18;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  if (*(int *)(param_1 + 0x28) == 4) {
    printk(&DAT_00117f6f,"haptic_nv",0xcd,"aw86214_play_mode_config");
    if (param_2 - 1 < 2) {
      printk(&DAT_00117f6f,"haptic_nv",0xbf,"aw86214_brk_en");
      puVar4 = (undefined2 *)__kmalloc(2,0xcc0);
      *puVar4 = 0x21;
      iVar2 = i2c_transfer_buffer_flags(*(undefined8 *)(param_1 + 0x370),puVar4,2,0);
      if (iVar2 < 0) {
        printk(&DAT_00118375,"haptic_nv",0x81,"haptic_nv_i2c_writes",0x21);
      }
      kfree(puVar4);
      goto code_r0x00106e88;
    }
    if (param_2 != 3) {
      return;
    }
    printk(&DAT_00117f6f,"haptic_nv",0xbf,"aw86214_brk_en");
    uVar1 = *(undefined4 *)(param_1 + 0x6e8);
    puVar3 = (undefined1 *)__kmalloc(2,0xcc0);
    *puVar3 = 0x21;
    puVar3[1] = (char)uVar1;
    iVar2 = i2c_transfer_buffer_flags(*(undefined8 *)(param_1 + 0x370),puVar3,2,0);
    if (iVar2 < 0) {
      printk(&DAT_00118375,"haptic_nv",0x81,"haptic_nv_i2c_writes",0x21);
    }
    kfree(puVar3);
code_r0x00106edc:
    printk(&DAT_0011a0d3,"haptic_nv",0x14d,"aw862xx_play_mode");
    uVar5 = 2;
    *(undefined1 *)(param_1 + 7) = 3;
  }
  else {
code_r0x00106e88:
    switch(param_2) {
    case 0:
      printk(&DAT_0011a0af,"haptic_nv",0x13a,"aw862xx_play_mode");
      *(undefined1 *)(param_1 + 7) = 0;
      aw862xx_play_stop(param_1);
      return;
    case 1:
      printk(&DAT_0011726a,"haptic_nv",0x13f,"aw862xx_play_mode");
      uVar6 = 1;
      break;
    case 2:
      printk(&DAT_00118d6a,"haptic_nv",0x146,"aw862xx_play_mode");
      uVar6 = 2;
      break;
    case 3:
      goto code_r0x00106edc;
    case 4:
      printk(&DAT_00118d8f,"haptic_nv",0x154,"aw862xx_play_mode");
      *(undefined1 *)(param_1 + 7) = 4;
      uVar5 = 1;
      goto LAB_0010700c;
    case 5:
      printk(&DAT_00117936,"haptic_nv",0x15b,"aw862xx_play_mode");
      uVar6 = 5;
      break;
    default:
      printk(&DAT_00119eb7,"haptic_nv",0x162,"aw862xx_play_mode");
      return;
    }
    uVar5 = 0;
    *(undefined1 *)(param_1 + 7) = uVar6;
  }
LAB_0010700c:
  haptic_nv_i2c_write_bits(param_1,8,0xfffffffc,uVar5);
  return;
}

