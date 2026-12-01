// tran_fp_power_onoff  entry=00109964

int tran_fp_power_onoff(long param_1,ulong param_2)

{
  int iVar1;
  undefined *puVar2;
  undefined8 uVar3;
  undefined8 *in_x18;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  if (*(int *)(param_1 + 0xd8) != 1) {
    return 0;
  }
  if (*(int *)(param_1 + 0xd4) == 3) {
    if ((param_2 & 1) != 0) {
      if ((*(int *)(param_1 + 0xdc) != 0) ||
         (iVar1 = regulator_enable(*(undefined8 *)(param_1 + 0xb8)), iVar1 == 0)) goto LAB_00109a00;
      puVar2 = &DAT_00117c2a;
      uVar3 = 0x147;
LAB_00109afc:
      printk(puVar2,"tran_fp_power_onoff",uVar3,iVar1);
      return iVar1;
    }
    if ((*(int *)(param_1 + 0xdc) == 1) &&
       (iVar1 = regulator_disable(*(undefined8 *)(param_1 + 0xb8)), iVar1 != 0)) {
      puVar2 = &DAT_00112df7;
      uVar3 = 0x150;
      goto LAB_00109afc;
    }
  }
  else {
    if (*(int *)(param_1 + 0xd4) == 1) {
      if ((param_2 & 1) != 0) {
        if (*(int *)(param_1 + 0xdc) != 0) {
          return 0;
        }
        iVar1 = regulator_enable(*(undefined8 *)(param_1 + 0xb8));
        if (iVar1 == 0) {
          *(undefined4 *)(param_1 + 0xdc) = 1;
          return 0;
        }
        puVar2 = &DAT_00115380;
        uVar3 = 0x131;
        goto LAB_00109afc;
      }
      if (*(int *)(param_1 + 0xdc) != 1) {
        return 0;
      }
      iVar1 = regulator_disable(*(undefined8 *)(param_1 + 0xb8));
      if (iVar1 != 0) {
        puVar2 = &DAT_00115bbd;
        uVar3 = 0x13a;
        goto LAB_00109afc;
      }
      goto LAB_00109aa4;
    }
    if ((param_2 & 1) != 0) {
LAB_00109a00:
      if (*(int *)(param_1 + 0xdc) == 0) {
        uVar3 = gpio_to_desc(*(undefined4 *)(param_1 + 0xd0));
        gpiod_direction_output_raw(uVar3,1);
        __const_udelay(0x418958);
        *(undefined4 *)(param_1 + 0xdc) = 1;
        return 0;
      }
      return 0;
    }
  }
  if (*(int *)(param_1 + 0xdc) != 1) {
    return 0;
  }
  uVar3 = gpio_to_desc(*(undefined4 *)(param_1 + 0xd0));
  gpiod_direction_output_raw(uVar3,0);
  __const_udelay(0x418958);
LAB_00109aa4:
  *(undefined4 *)(param_1 + 0xdc) = 0;
  return 0;
}

