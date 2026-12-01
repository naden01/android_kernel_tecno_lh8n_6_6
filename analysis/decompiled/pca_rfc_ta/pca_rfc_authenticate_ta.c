// pca_rfc_authenticate_ta  entry=00100a20

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int pca_rfc_authenticate_ta(long param_1,uint *param_2)

{
  uint uVar1;
  bool bVar2;
  int iVar3;
  ulong uVar4;
  long lVar5;
  undefined *puVar6;
  undefined8 *in_x18;
  long lVar7;
  undefined8 unaff_x30;
  undefined8 local_60;
  uint local_54;
  undefined4 local_50;
  uint local_4c;
  undefined8 local_48;
  undefined4 local_40;
  undefined1 local_3c;
  long local_38;
  
  *in_x18 = unaff_x30;
  local_38 = ___stack_chk_guard;
  lVar7 = *(long *)(param_1 + 0x6b0);
  local_48 = 0;
  local_4c = 0;
  local_54 = 0;
  local_50 = 0;
  local_60 = 0;
  local_3c = 0;
  local_40 = 0;
  printk(&DAT_001015dd,"pca_rfc_authenticate_ta");
  uVar4 = power_supply_get_by_name("usb_switch");
  if ((uVar4 == 0) || (0xfffffffffffff000 < uVar4)) {
    printk(&DAT_001014a3,"pca_get_rfc_switch_status");
    lVar5 = 0;
  }
  else {
    lVar5 = power_supply_get_drvdata();
  }
  printk(&DAT_0010127c,"pca_get_rfc_switch_status",*(undefined1 *)(lVar5 + 0x178));
  if (*(char *)(lVar5 + 0x178) == '\0') {
    puVar6 = &DAT_0010167c;
LAB_00100ae4:
    printk(puVar6,"pca_rfc_authenticate_ta");
  }
  else {
    if (*(int *)(lVar7 + 0x48) < 5) {
      lVar5 = *(long *)(lVar7 + 0x18);
      if (lVar5 == 0) {
        lVar5 = prop_ta_device_get_by_name("rfc_ta");
        *(long *)(lVar7 + 0x18) = lVar5;
        if (lVar5 == 0) {
          printk(&DAT_00101845);
          iVar3 = -0x13;
          goto LAB_00100b10;
        }
      }
      if (*(char *)(*(long *)(lVar7 + 8) + 0x18) == '\0') {
        prop_ta_device_get_mfinfo(lVar5,&local_60,8);
        if ((((((char)local_60 == 'A') && (local_60._1_1_ == 'B')) && (local_60._2_1_ == 'C')) &&
            ((local_60._3_1_ == 'D' && (local_60._4_1_ == 'I')))) &&
           ((local_60._5_1_ == 'P' && (local_60._6_1_ == '3')))) {
          bVar2 = local_60._7_1_ == '3';
        }
        else {
          bVar2 = false;
        }
        printk(&DAT_0010143b,bVar2);
        if (((((char)local_60 == 'A') && (local_60._1_1_ == 'B')) &&
            ((local_60._2_1_ == 'C' &&
             (((local_60._3_1_ == 'D' && (local_60._4_1_ == 'I')) && (local_60._5_1_ == 'P')))))) &&
           ((local_60._6_1_ == '3' && (local_60._7_1_ == '3')))) goto LAB_00100c60;
        iVar3 = prop_ta_device_authentication(*(undefined8 *)(lVar7 + 0x18));
        if (-1 < iVar3) goto LAB_00100ce4;
        puVar6 = &DAT_00101261;
      }
      else {
LAB_00100c60:
        iVar3 = prop_ta_device_set_voltage_current
                          (*(undefined8 *)(*(long *)(param_1 + 0x6b0) + 0x18),0x157c,0x898);
        if (-1 < iVar3) {
          printk(&DAT_001013fb,"pca_rfc_enable_charging",1,0x157c,0x898,iVar3);
LAB_00100ce4:
          iVar3 = prop_ta_device_get_fwcode(*(undefined8 *)(lVar7 + 0x18),&local_40,4);
          if (iVar3 < 0) {
            puVar6 = &DAT_0010159a;
          }
          else {
            local_3c = 0;
            printk(&DAT_0010131f,&local_40);
            iVar3 = prop_ta_device_get_min_voltage
                              (*(undefined8 *)(lVar7 + 0x18),(long)&local_48 + 4);
            if (iVar3 < 0) {
              puVar6 = &DAT_001015e7;
            }
            else {
              iVar3 = prop_ta_device_get_max_voltage(*(undefined8 *)(lVar7 + 0x18),&local_48);
              if (iVar3 < 0) {
                puVar6 = &DAT_00101526;
              }
              else {
                iVar3 = prop_ta_device_get_max_current(*(undefined8 *)(lVar7 + 0x18),&local_4c);
                if (iVar3 < 0) {
                  puVar6 = &DAT_001017be;
                }
                else {
                  iVar3 = prop_ta_device_get_power_limit(*(undefined8 *)(lVar7 + 0x18),&local_50);
                  if (iVar3 < 0) {
                    puVar6 = &DAT_00101552;
                  }
                  else {
                    iVar3 = prop_ta_device_get_max_power_duration
                                      (*(undefined8 *)(lVar7 + 0x18),&local_54);
                    if (-1 < iVar3) {
                      printk(&DAT_001015fc,local_50,local_48._4_4_,local_48 & 0xffffffff,local_4c,
                             *param_2,param_2[1],param_2[2],local_54);
                      if ((*(char *)(*(long *)(lVar7 + 8) + 1) != '\0') && ((uint)local_48 < 0x2ee1)
                         ) {
                        iVar3 = -0x65;
                        goto LAB_00100b10;
                      }
                      if ((local_48._4_4_ <= *param_2) &&
                         ((param_2[1] <= (uint)local_48 && (param_2[2] <= local_4c)))) {
                        param_2[3] = local_48._4_4_;
                        param_2[4] = (uint)local_48;
                        param_2[5] = local_4c;
                        *(undefined1 *)(param_2 + 7) = *(undefined1 *)(*(long *)(lVar7 + 8) + 0x10);
                        *(undefined1 *)(param_2 + 8) = **(undefined1 **)(lVar7 + 8);
                        *(undefined1 *)((long)param_2 + 0x1e) =
                             *(undefined1 *)(*(long *)(lVar7 + 8) + 0x11);
                        *(undefined1 *)((long)param_2 + 0x1f) =
                             *(undefined1 *)(*(long *)(lVar7 + 8) + 0x12);
                        param_2[9] = *(uint *)(*(long *)(lVar7 + 8) + 4);
                        param_2[10] = *(uint *)(*(long *)(lVar7 + 8) + 8);
                        param_2[0xb] = *(uint *)(*(long *)(lVar7 + 8) + 0xc);
                        uVar1 = *(uint *)(*(long *)(lVar7 + 8) + 0x14);
                        *(char *)((long)param_2 + 0x1d) = (char)local_50;
                        param_2[0xc] = uVar1;
                        param_2[0xd] = local_54;
                        tran_auto_test_set_property(0x33,1);
                        goto LAB_00100b10;
                      }
                      puVar6 = &DAT_00101343;
                      goto LAB_00100ae4;
                    }
                    puVar6 = &DAT_001012c5;
                  }
                }
              }
            }
          }
          printk(puVar6,iVar3);
          goto LAB_00100b10;
        }
        printk(&DAT_001014ef,iVar3);
        puVar6 = &DAT_001017e3;
      }
      printk(puVar6,iVar3);
      iVar3 = -0x65;
      goto LAB_00100b10;
    }
    printk(&DAT_00101650);
  }
  iVar3 = -0x16;
LAB_00100b10:
  if (___stack_chk_guard != local_38) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return iVar3;
}

