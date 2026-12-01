// aw8624_creat_node  entry=00101278

void aw8624_creat_node(long param_1)

{
  int iVar1;
  undefined8 *in_x18;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  iVar1 = sysfs_create_group(*(undefined8 *)(param_1 + 0x100),&aw8624_vibrator_attribute_group);
  if (iVar1 < 0) {
    printk(&DAT_00119c7b,"haptic_nv",0x55b,"aw8624_creat_node");
  }
  return;
}

