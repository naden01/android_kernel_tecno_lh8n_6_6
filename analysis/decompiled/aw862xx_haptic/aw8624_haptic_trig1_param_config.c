// aw8624_haptic_trig1_param_config  entry=00104d80

void aw8624_haptic_trig1_param_config(long param_1)

{
  int iVar1;
  undefined1 *puVar2;
  undefined8 *in_x18;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  printk(&DAT_00117f6f,"haptic_nv",0x43b,"aw8624_haptic_trig1_param_config");
  if ((*(char *)(param_1 + 0x530) == '\0') || (*(char *)(param_1 + 3) != '\0')) {
    printk(&DAT_00117f6f,"haptic_nv",0x431,"aw8624_haptic_trig1_param_init");
    *(char *)(param_1 + 0x530) = (char)*(undefined4 *)(param_1 + 0x57c);
    *(char *)(param_1 + 0x531) = (char)*(undefined4 *)(param_1 + 0x580);
    *(char *)(param_1 + 0x534) = (char)*(undefined4 *)(param_1 + 0x584);
    *(char *)(param_1 + 0x537) = (char)*(undefined4 *)(param_1 + 0x588);
    *(char *)(param_1 + 0x538) = (char)*(undefined4 *)(param_1 + 0x58c);
    haptic_nv_i2c_write_bits(param_1,0x20,0xffffffdf,0x20);
    haptic_nv_i2c_write_bits(param_1,0x1c,0xfffffffe,0);
    printk(&DAT_00117c88,"haptic_nv",0x42a,"aw8624_haptic_select_pin");
  }
  else {
    haptic_nv_i2c_write_bits(param_1,0x20,0xffffffdf,0);
    haptic_nv_i2c_write_bits(param_1,0x1c,0xfffffffe,1);
    printk(&DAT_00119697,"haptic_nv",0x422,"aw8624_haptic_select_pin");
    haptic_nv_i2c_write_bits(param_1,0x1b,0xfffffffe,*(undefined1 *)(param_1 + 0x531));
    haptic_nv_i2c_write_bits(param_1,0x1b,0xfffffffd,(ulong)*(byte *)(param_1 + 0x534) << 1);
    puVar2 = (undefined1 *)__kmalloc(2,0xcc0);
    *puVar2 = 0x14;
    puVar2[1] = *(undefined1 *)(param_1 + 0x537);
    iVar1 = i2c_transfer_buffer_flags(*(undefined8 *)(param_1 + 0x370),puVar2,2,0);
    if (iVar1 < 0) {
      printk(&DAT_00118375,"haptic_nv",0x81,"haptic_nv_i2c_writes",0x14);
    }
    kfree(puVar2);
    puVar2 = (undefined1 *)__kmalloc(2,0xcc0);
    *puVar2 = 0x17;
    puVar2[1] = *(undefined1 *)(param_1 + 0x538);
    iVar1 = i2c_transfer_buffer_flags(*(undefined8 *)(param_1 + 0x370),puVar2,2,0);
    if (iVar1 < 0) {
      printk(&DAT_00118375,"haptic_nv",0x81,"haptic_nv_i2c_writes",0x17);
    }
    kfree(puVar2);
  }
  return;
}

