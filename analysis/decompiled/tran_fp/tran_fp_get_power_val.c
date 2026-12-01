// tran_fp_get_power_val  entry=001066b0

ulong tran_fp_get_power_val(long param_1,undefined4 *param_2)

{
  undefined4 uVar1;
  undefined *puVar2;
  undefined8 uVar3;
  undefined8 *in_x18;
  ulong uVar4;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  if (*(int *)(param_1 + 0xd4) == 1) {
    uVar4 = *(ulong *)(param_1 + 0xb8);
    if (0xfffffffffffff000 < uVar4) {
      printk(&DAT_00117b5d,"tran_fp_get_power_val",0x170,uVar4 & 0xffffffff);
      goto LAB_00106780;
    }
    uVar1 = regulator_get_voltage(uVar4);
    *param_2 = uVar1;
    puVar2 = &DAT_00112c75;
    uVar3 = 0x175;
  }
  else {
    if (0x1ff < *(uint *)(param_1 + 0xd0)) {
      printk(&DAT_0011692b,"tran_fp_get_power_val",0x17d);
      uVar4 = 0xffffffea;
      goto LAB_00106780;
    }
    gpio_to_desc();
    uVar1 = gpiod_get_raw_value_cansleep();
    *param_2 = uVar1;
    puVar2 = &DAT_00118467;
    uVar3 = 0x17b;
  }
  printk(puVar2,"tran_fp_get_power_val",uVar3,uVar1);
  uVar4 = 0;
LAB_00106780:
  return uVar4 & 0xffffffff;
}

