// tpd_probe  entry=001008fc

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined8 tpd_probe(long param_1)

{
  pointer_____offset_0x258___ puVar1;
  uint uVar2;
  undefined *puVar3;
  pointer_____offset_0x258___ puVar4;
  int iVar5;
  int iVar6;
  char *pcVar7;
  long lVar8;
  long lVar9;
  long lVar10;
  long lVar11;
  int *piVar12;
  ulong uVar13;
  undefined8 uVar14;
  undefined8 *in_x18;
  undefined8 unaff_x30;
  uint local_98;
  int local_94;
  undefined8 local_90;
  char local_88 [32];
  long local_68;
  
  *in_x18 = unaff_x30;
  lVar8 = DAT_001069c8;
  local_68 = ___stack_chk_guard;
  printk("[tran_touch]++++++++++%s: In(%d)++++++++++\n","tpd_probe",0x1f7);
  if (lVar8 == 0) {
    pcVar7 = "\x013[tran_touch-ERROR]%s %d:tran platform is NULL!\n";
    uVar14 = 0x1fa;
  }
  else {
    DAT_00106930 = 0xfffffffe0;
    DAT_00106938 = &DAT_00106938;
    DAT_00106940 = &DAT_00106938;
    DAT_00106948 = controller_match_work_cfi_jt;
    DAT_001068d0 = 0xfffffffe0;
    DAT_001068d8 = &DAT_001068d8;
    DAT_001068e0 = &DAT_001068d8;
    DAT_001068e8 = dsp_event_callback_cfi_jt;
    DAT_00106900 = 0xfffffffe0;
    DAT_00106908 = &DAT_00106908;
    DAT_00106910 = &DAT_00106908;
    DAT_00106918 = usb_event_callback_cfi_jt;
    DAT_00106870 = 0;
    __init_swait_queue_head(&DAT_00106878,"&x->wait",&gesture_data_mutex);
    local_90 = 0;
    local_88[0] = '\0';
    local_88[1] = '\0';
    local_88[2] = '\0';
    local_88[3] = '\0';
    local_88[4] = '\0';
    local_88[5] = '\0';
    local_88[6] = '\0';
    local_88[7] = '\0';
    local_98 = 0;
    local_94 = 1;
    local_88[0x10] = '\0';
    local_88[0x11] = '\0';
    local_88[0x12] = '\0';
    local_88[0x13] = '\0';
    local_88[0x14] = '\0';
    local_88[0x15] = '\0';
    local_88[0x16] = '\0';
    local_88[0x17] = '\0';
    local_88[0x18] = '\0';
    local_88[0x19] = '\0';
    local_88[0x1a] = '\0';
    local_88[0x1b] = '\0';
    local_88[0x1c] = '\0';
    local_88[0x1d] = '\0';
    local_88[0x1e] = '\0';
    local_88[0x1f] = '\0';
    local_88[8] = '\0';
    local_88[9] = '\0';
    local_88[10] = '\0';
    local_88[0xb] = '\0';
    local_88[0xc] = '\0';
    local_88[0xd] = '\0';
    local_88[0xe] = '\0';
    local_88[0xf] = '\0';
    uVar14 = *(undefined8 *)(param_1 + 0x2f0);
    printk("[tran_touch]++++++++++%s: In(%d)++++++++++\n","tran_parse_dt",0x151);
    iVar5 = of_property_read_variable_u32_array(uVar14,"supplier-num",&local_90,1,0);
    if (iVar5 < 0) {
      pcVar7 = "\x013[tran_touch-ERROR]%s %d:supplier-num: can not find!\n";
      uVar14 = 0x156;
    }
    else {
      printk("[tran_touch-INFO]%s %d:supplier-num: %d\n","tran_parse_dt",0x159,local_90 & 0xffffffff
            );
      if (0 < (int)local_90) {
        iVar5 = 0;
        do {
          local_88[0x10] = '\0';
          local_88[0x11] = '\0';
          local_88[0x12] = '\0';
          local_88[0x13] = '\0';
          local_88[0x14] = '\0';
          local_88[0x15] = '\0';
          local_88[0x16] = '\0';
          local_88[0x17] = '\0';
          local_88[0x18] = '\0';
          local_88[0x19] = '\0';
          local_88[0x1a] = '\0';
          local_88[0x1b] = '\0';
          local_88[0x1c] = '\0';
          local_88[0x1d] = '\0';
          local_88[0x1e] = '\0';
          local_88[0x1f] = '\0';
          local_88[0] = '\0';
          local_88[1] = '\0';
          local_88[2] = '\0';
          local_88[3] = '\0';
          local_88[4] = '\0';
          local_88[5] = '\0';
          local_88[6] = '\0';
          local_88[7] = '\0';
          local_88[8] = '\0';
          local_88[9] = '\0';
          local_88[10] = '\0';
          local_88[0xb] = '\0';
          local_88[0xc] = '\0';
          local_88[0xd] = '\0';
          local_88[0xe] = '\0';
          local_88[0xf] = '\0';
          snprintf(local_88,0xb,"supplier-%d",iVar5);
          lVar8 = of_get_property(uVar14,local_88,(long)&local_90 + 4);
          if (lVar8 == 0) {
            printk(&DAT_00107693,"tran_parse_dt",0x167,iVar5);
            goto LAB_00100df8;
          }
          printk("[tran_touch-INFO]%s %d:supplier-%d: %s\n","tran_parse_dt",0x16a,iVar5,lVar8);
          snprintf(local_88,0x19,"supplier-vendor-fwname-%d",iVar5);
          lVar9 = of_get_property(uVar14,local_88,(long)&local_90 + 4);
          if (lVar9 == 0) {
            printk(&DAT_001070b6,"tran_parse_dt",0x171,iVar5);
          }
          else {
            printk("[tran_touch-INFO]%s %d:supplier-vendor-fwname-%d: %s\n","tran_parse_dt",0x174,
                   iVar5,lVar8);
          }
          snprintf(local_88,0x1b,"supplier-vendor-testname-%d",iVar5);
          lVar10 = of_get_property(uVar14,local_88,(long)&local_90 + 4);
          if (lVar10 == 0) {
            printk(&DAT_001083e3,"tran_parse_dt",0x17a,iVar5);
          }
          else {
            printk("[tran_touch-INFO]%s %d:supplier-vendor-testname-%d: %s\n","tran_parse_dt",0x17d,
                   iVar5,lVar8);
          }
          snprintf(local_88,0x12,"supplier-vendor-%d",iVar5);
          lVar11 = of_get_property(uVar14,local_88,(long)&local_90 + 4);
          if (lVar11 == 0) {
            printk("[tran_touch-INFO]%s %d:supplier-vendor-%d: can not find!\n","tran_parse_dt",
                   0x184,iVar5);
          }
          else {
            printk("[tran_touch-INFO]%s %d:supplier-vendor-%d: %s\n","tran_parse_dt",0x186,iVar5,
                   lVar11);
          }
          snprintf(local_88,0x16,"supplier-resolution-%d",iVar5);
          iVar6 = of_property_read_variable_u32_array(uVar14,local_88,&local_94,1,0);
          if (iVar6 < 0) {
            printk(&DAT_00108be2,"tran_parse_dt",0x18d,iVar5);
            local_94 = 1;
          }
          printk("[tran_touch-INFO]%s %d:supplier-resolution-%d: %d\n","tran_parse_dt",400,iVar5,
                 local_94);
          piVar12 = (int *)vmalloc(0x38);
          if (piVar12 == (int *)0x0) {
            pcVar7 = "\x013[tran_touch-ERROR]%s %d:request supplier_list mem failed!\n";
            uVar14 = 0x195;
            goto LAB_00100df4;
          }
          *piVar12 = iVar5;
          *(long *)(piVar12 + 2) = lVar8;
          *(long *)(piVar12 + 4) = lVar9;
          *(long *)(piVar12 + 6) = lVar10;
          *(long *)(piVar12 + 8) = lVar11;
          puVar1 = (pointer_____offset_0x258___)(piVar12 + 10);
          piVar12[1] = local_94;
          puVar4 = PTR_LOOP_00106998;
          uVar13 = __list_add_valid(puVar1,PTR_LOOP_00106998,&PTR_LOOP_00106990);
          if ((uVar13 & 1) != 0) {
            PTR_LOOP_00106998 = puVar1;
            *(pointer_____offset_0x258___ **)(piVar12 + 10) = &PTR_LOOP_00106990;
            *(pointer_____offset_0x258___ *)(piVar12 + 0xc) = puVar4;
            *(pointer_____offset_0x258___ *)puVar4 = puVar1;
          }
          iVar5 = iVar5 + 1;
        } while (iVar5 < (int)local_90);
      }
      iVar5 = of_property_read_variable_u32_array(uVar14,"psensor_function",&local_98,1,0);
      if (iVar5 < 0) {
        DAT_00106800 = DAT_00106800 & 0xfffffffe;
      }
      else {
        DAT_00106800 = DAT_00106800 | local_98;
      }
      puVar3 = &DAT_0010886f;
      if ((DAT_00106800 & 1) != 0) {
        puVar3 = &DAT_001072f2;
      }
      printk("[tran_touch-INFO]%s %d:pesnsor_function: %s\n","tran_parse_dt",0x1ae,puVar3);
      iVar5 = of_property_read_variable_u32_array(uVar14,"gesture_function",&local_98,1,0);
      uVar2 = 2;
      if (-1 < iVar5) {
        uVar2 = local_98 << 1;
      }
      DAT_00106800 = DAT_00106800 | uVar2;
      puVar3 = &DAT_0010886f;
      if ((DAT_00106800 & 2) != 0) {
        puVar3 = &DAT_001072f2;
      }
      printk("[tran_touch-INFO]%s %d:gesture_function: %s\n","tran_parse_dt",0x1b7,puVar3);
      pcVar7 = "[tran_touch]----------%s: Exit(%d)----------\n";
      uVar14 = 0x1b9;
    }
LAB_00100df4:
    printk(pcVar7,"tran_parse_dt",uVar14);
LAB_00100df8:
    DAT_00106748 = 10;
    DAT_00106808 = param_1;
    DAT_00106898 = alloc_workqueue(&DAT_00107483,0xe000a,1,"tpd_work_queue");
    tran_register_tp_func(tran_call_tp_cmd_handle_cfi_jt,0);
    pcVar7 = "[tran_touch]----------%s: Exit(%d)----------\n";
    uVar14 = 0x213;
  }
  printk(pcVar7,"tpd_probe",uVar14);
  if (___stack_chk_guard != local_68) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return 0;
}

