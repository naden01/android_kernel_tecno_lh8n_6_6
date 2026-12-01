// fsm_firmware_inited  entry=00107adc

void fsm_firmware_inited(undefined8 *param_1,long param_2)

{
  int iVar1;
  undefined8 *in_x18;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  if ((param_1 == (undefined8 *)0x0) || (param_2 == 0)) {
    printk(&DAT_001094e3,"fsm_firmware_inited");
  }
  else {
    printk(&DAT_00109b26,"fsm_firmware_inited",*param_1);
    mutex_lock(&g_fsm_mutex);
    iVar1 = fsm_parse_preset(param_1[1],*(undefined4 *)param_1);
    mutex_unlock(&g_fsm_mutex);
    release_firmware(param_1);
    if (iVar1 != 0) {
      printk(&DAT_0010a095,"fsm_firmware_inited",iVar1);
      g_fsm_fw_init = 0;
    }
  }
  return;
}

