// aw8624_trig_init  entry=00101448

void aw8624_trig_init(long param_1)

{
  undefined8 *in_x18;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  if (*(char *)(param_1 + 3) == '\0') {
    printk(&DAT_00117f6f,"haptic_nv",0x45b,"aw8624_trig_init");
    printk(&DAT_00117f6f,"haptic_nv",0x450,"aw8624_haptic_set_trig1");
    printk(&DAT_00117f6f,"haptic_nv",0x431,"aw8624_haptic_trig1_param_init");
    *(char *)(param_1 + 0x530) = (char)*(undefined4 *)(param_1 + 0x57c);
    *(char *)(param_1 + 0x531) = (char)*(undefined4 *)(param_1 + 0x580);
    *(char *)(param_1 + 0x534) = (char)*(undefined4 *)(param_1 + 0x584);
    *(char *)(param_1 + 0x537) = (char)*(undefined4 *)(param_1 + 0x588);
    *(char *)(param_1 + 0x538) = (char)*(undefined4 *)(param_1 + 0x58c);
    aw8624_haptic_trig1_param_config(param_1);
  }
  else {
    haptic_nv_i2c_write_bits(param_1,0x20,0xffffffdf,0x20);
    haptic_nv_i2c_write_bits(param_1,0x1c,0xfffffffe,0);
    printk(&DAT_00117c88,"haptic_nv",0x42a,"aw8624_haptic_select_pin");
  }
  return;
}

