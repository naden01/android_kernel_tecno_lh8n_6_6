// focaltech_customize_input_init  entry=0010e354

undefined8 focaltech_customize_input_init(long param_1)

{
  int iVar1;
  undefined8 uVar2;
  undefined8 *in_x18;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  printk(&DAT_0011247e,"focaltech_customize_input_init",0x134);
  if (ff_g_config != 0) {
    input_set_capability(*(undefined8 *)(param_1 + 0x138),1,*(undefined4 *)(ff_g_config + 4));
    input_set_capability(*(undefined8 *)(param_1 + 0x138),1,*(undefined4 *)(ff_g_config + 8));
    input_set_capability(*(undefined8 *)(param_1 + 0x138),1,*(undefined4 *)(ff_g_config + 0xc));
    input_set_capability(*(undefined8 *)(param_1 + 0x138),1,*(undefined4 *)(ff_g_config + 0x10));
    input_set_capability(*(undefined8 *)(param_1 + 0x138),1,*(undefined4 *)(ff_g_config + 0x14));
    input_set_capability(*(undefined8 *)(param_1 + 0x138),1,*(undefined4 *)(ff_g_config + 0x18));
    input_set_capability(*(undefined8 *)(param_1 + 0x138),1,*(undefined4 *)(ff_g_config + 0x1c));
    input_set_capability(*(undefined8 *)(param_1 + 0x138),1,*(undefined4 *)(ff_g_config + 0x20));
  }
  iVar1 = input_register_device(*(undefined8 *)(param_1 + 0x138));
  if (iVar1 == 0) {
    printk(&DAT_00112e9f,"focaltech_customize_input_init",0x147);
    uVar2 = 0;
  }
  else {
    printk(&DAT_00113a0b,"focaltech_customize_input_init",0x142,iVar1);
    input_free_device(*(undefined8 *)(param_1 + 0x138));
    *(undefined8 *)(param_1 + 0x138) = 0;
    uVar2 = 0xffffffed;
  }
  return uVar2;
}

