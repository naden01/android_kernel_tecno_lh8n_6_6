// water_detect_set_property  entry=00101328

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void water_detect_set_property(long param_1,int param_2,int *param_3)

{
  int iVar1;
  undefined8 uVar2;
  undefined8 *in_x18;
  long lVar3;
  undefined8 unaff_x30;
  undefined8 local_30;
  long local_28;
  
  *in_x18 = unaff_x30;
  local_28 = ___stack_chk_guard;
  if (3 < param_2 - 1U) {
    uVar2 = 0xffffffea;
    goto LAB_001013ec;
  }
  lVar3 = *(long *)(param_1 + 0xd8);
  switch(param_2) {
  case 1:
    iVar1 = *param_3;
    *(int *)(lVar3 + 0xf8) = iVar1;
    if (iVar1 == 10) {
      local_30 = 1;
      tran_dev_set_prop(*(undefined8 *)(lVar3 + 0x18),10,&local_30);
      uVar2 = 2;
LAB_001014d0:
      wd_send_data(uVar2);
      iVar1 = *(int *)(lVar3 + 0xf8);
    }
    else if (iVar1 == 5) {
      uVar2 = 1;
      local_30 = 1;
      tran_dev_set_prop(*(undefined8 *)(lVar3 + 0x18),0xb,&local_30);
      if (*(int *)(lVar3 + 0xfc) != 0) {
        tran_ignore_water();
        uVar2 = 1;
      }
      goto LAB_001014d0;
    }
    printk(&DAT_00101b9c,"water_detect_set_property",iVar1,*(undefined4 *)(lVar3 + 0xfc));
    break;
  case 2:
    *(int *)(lVar3 + 0xfc) = *param_3;
    printk(&DAT_001018a9,"water_detect_set_property");
    break;
  case 3:
    if ((*param_3 != 0) && (*(int *)(lVar3 + 0x100) == 3)) {
      uVar2 = gpio_to_desc(*(undefined4 *)(lVar3 + 0x10c));
      gpiod_set_raw_value(uVar2,1);
      printk(&DAT_00101edc,"usb_id_switch_gpio_control","usb_id_switch_gpio_control",1);
    }
    break;
  case 4:
    if (*param_3 != 0) {
      if (*(int *)(lVar3 + 0x100) == 3) {
        uVar2 = gpio_to_desc(*(undefined4 *)(lVar3 + 0x10c));
        gpiod_set_raw_value(uVar2,0);
        printk(&DAT_00101edc,"usb_id_switch_gpio_control","usb_id_switch_gpio_control",0);
      }
      *(undefined4 *)(lVar3 + 0xf0) = 0;
      tran_water_plug_out_reset(lVar3);
    }
  }
  uVar2 = 0;
LAB_001013ec:
  if (___stack_chk_guard != local_28) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail(uVar2);
  }
  return;
}

