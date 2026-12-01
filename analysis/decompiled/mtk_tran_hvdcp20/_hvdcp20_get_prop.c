// _hvdcp20_get_prop  entry=00100778

undefined8 _hvdcp20_get_prop(long param_1,int param_2,uint *param_3)

{
  uint uVar1;
  undefined8 *in_x18;
  long lVar2;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  lVar2 = *(long *)(param_1 + 0xe0);
  printk(&DAT_00105b90,"_hvdcp20_get_prop",param_2,*param_3);
  if (param_2 == 9) {
    uVar1 = *(uint *)(lVar2 + 0xbc);
  }
  else if (param_2 == 3) {
    uVar1 = (uint)*(byte *)(lVar2 + 0x140);
  }
  else {
    if (param_2 != 0) {
      printk(&DAT_001052f0,"_hvdcp20_get_prop",param_2);
      return 0;
    }
    uVar1 = 10000;
  }
  *param_3 = uVar1;
  return 0;
}

