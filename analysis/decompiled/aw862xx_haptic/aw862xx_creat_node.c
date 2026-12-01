// aw862xx_creat_node  entry=0010639c

void aw862xx_creat_node(long param_1)

{
  int iVar1;
  undefined8 *in_x18;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  iVar1 = sysfs_create_group(*(undefined8 *)(param_1 + 0x100),&aw862xx_vibrator_attribute_group);
  if (iVar1 < 0) {
    printk(&DAT_00119c7b,"haptic_nv",0x62a,"aw862xx_creat_node");
  }
  if ((*(int *)(param_1 + 0x28) - 1U < 3) &&
     (iVar1 = sysfs_create_group(*(undefined8 *)(param_1 + 0x100),&aw8622x_vibrator_attribute_group)
     , iVar1 < 0)) {
    printk(&DAT_0011a4a6,"haptic_nv",0x631,"aw862xx_creat_node");
  }
  return;
}

