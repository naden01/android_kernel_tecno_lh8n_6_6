// water_detect_get_property  entry=001014fc

undefined8 water_detect_get_property(long param_1,int param_2,uint *param_3)

{
  uint uVar1;
  undefined8 *in_x18;
  long lVar2;
  undefined8 unaff_x30;
  
  if (param_2 != 0) {
    return 0xffffffea;
  }
  *in_x18 = unaff_x30;
  lVar2 = *(long *)(param_1 + 0xd8);
  if (*(int *)(lVar2 + 0xf8) == 0) {
    *(undefined4 *)(lVar2 + 0xf0) = 1;
    *(undefined1 *)(lVar2 + 0x38) = 0;
    wd_update_status(lVar2);
    uVar1 = (uint)*(byte *)(lVar2 + 0x38);
  }
  else {
    uVar1 = 0;
  }
  *param_3 = uVar1;
  return 0;
}

