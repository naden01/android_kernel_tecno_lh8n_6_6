// wd_update_status  entry=00100d74

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void wd_update_status(long param_1)

{
  int iVar1;
  int iVar2;
  long lVar3;
  undefined *puVar4;
  undefined8 uVar5;
  ulong uVar6;
  char cVar7;
  undefined8 *in_x18;
  char *pcVar8;
  undefined8 unaff_x30;
  undefined8 local_40;
  long local_38;
  
  *in_x18 = unaff_x30;
  local_38 = ___stack_chk_guard;
  if (*(char *)(param_1 + 0xf4) != '\0') goto LAB_00100da4;
  iVar1 = *(int *)(param_1 + 100);
  if (1 < wd_cloud_feedback) {
    iVar2 = cloudengine_getIntByID("1003000005","tran_wd_enable");
    printk("cloudengine get wd cloud en val %d\n",iVar2);
    if (iVar2 == 0) {
      *(undefined1 *)(param_1 + 0x38) = 0;
      goto LAB_00100da4;
    }
  }
  pcVar8 = (char *)(param_1 + 0x38);
  if ((*pcVar8 == '\0') && (*(int *)(param_1 + 0xf0) != 0)) {
    local_40 = 0;
    if (*(long *)(param_1 + 0x30) == 0) {
      lVar3 = get_charger_by_name("primary_chg");
      *(long *)(param_1 + 0x30) = lVar3;
      if (lVar3 != 0) goto LAB_00100e60;
      puVar4 = &DAT_00101eae;
LAB_00100eb8:
      printk(puVar4,"tran_water_detect");
    }
    else {
LAB_00100e60:
      if (*(long *)(param_1 + 0x18) == 0) {
        lVar3 = tran_get_by_name("tran_chg_control");
        *(long *)(param_1 + 0x18) = lVar3;
        if (lVar3 == 0) {
          puVar4 = &DAT_001019ba;
          goto LAB_00100eb8;
        }
      }
      if ((*(int *)(param_1 + 0x100) == 2) && (*(long *)(param_1 + 0x20) == 0)) {
        lVar3 = tran_get_by_name("usbc_analog_switch");
        *(long *)(param_1 + 0x20) = lVar3;
        if (lVar3 == 0) {
          puVar4 = &DAT_00101e6c;
          goto LAB_00100eb8;
        }
      }
      if (g_fake_flooding_water == '\0') {
        switch(*(undefined4 *)(param_1 + 0x100)) {
        case 0:
        case 3:
          if (*(int *)(param_1 + 0xf0) != 0) {
            charger_dev_is_water_detected(*(undefined8 *)(param_1 + 0x30),pcVar8);
          }
          break;
        case 1:
          uVar5 = gpio_to_desc(*(undefined4 *)(param_1 + 0x108));
          gpiod_set_raw_value(uVar5,1);
          uVar5 = gpio_to_desc(*(undefined4 *)(param_1 + 0x104));
          gpiod_set_raw_value(uVar5,1);
          msleep(0x32);
          gpio_to_desc(*(undefined4 *)(param_1 + 0x108));
          iVar2 = gpiod_get_raw_value();
          if (iVar2 == 1) {
            printk(&DAT_00101f6b,"wd_gpio_is_water_detected",1);
            *pcVar8 = '\x01';
          }
          else {
            printk(&DAT_001019e4,"wd_gpio_is_water_detected",iVar2);
            uVar5 = gpio_to_desc(*(undefined4 *)(param_1 + 0x104));
            gpiod_set_raw_value(uVar5,0);
            msleep(0x32);
            gpio_to_desc(*(undefined4 *)(param_1 + 0x108));
            iVar2 = gpiod_get_raw_value();
            if (iVar2 == 0) {
              printk(&DAT_00101d82,"wd_gpio_is_water_detected",0);
              *pcVar8 = '\x01';
            }
            else {
              printk(&DAT_00101dc9,"wd_gpio_is_water_detected",iVar2);
              *pcVar8 = '\0';
            }
          }
          break;
        case 2:
          tran_dev_get_prop(*(undefined8 *)(param_1 + 0x20),0,&local_40);
          *(bool *)(param_1 + 0x38) = (int)local_40 != 0;
        }
        printk(&DAT_00102162,"tran_water_detect","tran_water_detect",
               *(undefined4 *)(param_1 + 0x100),*(undefined1 *)(param_1 + 0x38));
      }
      else {
        *pcVar8 = '\x01';
      }
    }
  }
  if (*(int *)(param_1 + 0xf0) == 0) {
    cVar7 = '\0';
    *pcVar8 = '\0';
  }
  else if (*pcVar8 == '\0') {
    cVar7 = '\0';
  }
  else {
    uVar6 = mt_boot_finish();
    cVar7 = *pcVar8;
    if ((uVar6 & 1) != 0) {
      tran_water_send_uevent_env(param_1,cVar7 != '\0');
      wd_send_data(0);
      printk(&DAT_00101aa3,"wd_update_status",*(undefined1 *)(param_1 + 0x38));
      goto LAB_00100da4;
    }
  }
  printk(&DAT_00101c07,"wd_update_status",cVar7);
  if (*(int *)(param_1 + 0xf0) != 0) {
    hrtimer_start_range_ns(param_1 + 0x68,(long)iVar1 * 1000000000,0,1);
  }
LAB_00100da4:
  if (___stack_chk_guard != local_38) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}

