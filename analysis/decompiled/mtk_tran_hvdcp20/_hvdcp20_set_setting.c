// _hvdcp20_set_setting  entry=001009c8

undefined8 _hvdcp20_set_setting(long param_1,undefined4 *param_2)

{
  undefined8 *in_x18;
  long lVar1;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  printk(&DAT_0010530f,"_hvdcp20_set_setting",*param_2,param_2[1],param_2[2],param_2[4],param_2[5],
         *(undefined1 *)(param_2 + 6));
  lVar1 = *(long *)(param_1 + 0xe0);
  mutex_lock(lVar1 + 0x10);
  __pm_stay_awake(*(undefined8 *)(lVar1 + 0x40));
  *(undefined4 *)(lVar1 + 0x110) = *param_2;
  *(uint *)(lVar1 + 0x118) = (uint)*(byte *)(param_2 + 6);
  *(undefined4 *)(lVar1 + 0x120) = param_2[1];
  *(undefined4 *)(lVar1 + 0x128) = param_2[4];
  *(undefined4 *)(lVar1 + 0x124) = param_2[2];
  *(undefined4 *)(lVar1 + 300) = param_2[5];
  __pm_relax(*(undefined8 *)(lVar1 + 0x40));
  mutex_unlock(lVar1 + 0x10);
  return 0;
}

