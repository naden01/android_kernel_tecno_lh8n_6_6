// tran_test_probe  entry=001003cc

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int tran_test_probe(long param_1)

{
  int iVar1;
  long *plVar2;
  long lVar3;
  ulong uVar4;
  undefined **ppuVar5;
  undefined8 *in_x18;
  undefined8 unaff_x30;
  undefined8 local_60;
  undefined8 uStack_58;
  long *local_50;
  undefined8 uStack_48;
  undefined8 local_40;
  undefined8 local_38;
  undefined8 uStack_30;
  long local_28;
  
  *in_x18 = unaff_x30;
  local_28 = ___stack_chk_guard;
  printk(&DAT_0010344b,"tran_test_probe");
  param_1 = param_1 + 0x10;
  plVar2 = (long *)devm_kmalloc(param_1,0x108,0xdc0);
  if (plVar2 != (long *)0x0) {
    run_path = devm_kmalloc(param_1,10000,0xdc0);
    if (run_path != 0) {
      *plVar2 = param_1;
      plVar2[0x14] = (long)&tran_sysfs_field_tbl;
      __mutex_init(plVar2 + 0x15,"&tat->ops_lock",&tran_test_probe___key);
      lVar3 = tcpc_dev_get_by_name("type_c_port0");
      plVar2[0x1b] = lVar3;
      if (lVar3 == 0) {
        printk(&DAT_00103451,"tran_test_probe");
        iVar1 = -0x13;
      }
      else {
        plVar2[3] = (long)"tran-auto-test";
        *(undefined4 *)(plVar2 + 4) = 1;
        plVar2[7] = (long)&tran_test_probe___key;
        plVar2[8] = 1;
        uStack_30 = 0;
        uStack_48 = 0;
        local_60 = 0;
        uStack_58 = 0;
        plVar2[9] = (long)tran_psy_get_property_cfi_jt;
        plVar2[10] = (long)tran_psy_set_property_cfi_jt;
        plVar2[0xb] = (long)tran_prop_is_writeable_cfi_jt;
        local_40 = 0;
        local_38 = 0;
        local_50 = plVar2;
        uVar4 = devm_power_supply_register(*plVar2,plVar2 + 3,&local_60);
        plVar2[2] = uVar4;
        if (0xfffffffffffff000 < uVar4) {
          printk(&DAT_00103238);
          iVar1 = (int)plVar2[2];
          if (iVar1 != 0) {
            printk(&DAT_00102f28,"tran_test_probe");
            goto LAB_00100444;
          }
        }
        iVar1 = tran_test_check_psy(plVar2);
        if (iVar1 != 0) {
          printk(&DAT_0010393d,"tran_test_probe");
        }
        lVar3 = 0;
        ppuVar5 = &tran_sysfs_field_tbl;
        do {
          *(undefined ***)((long)&tran_test_sysfs_attrs + lVar3) = ppuVar5;
          lVar3 = lVar3 + 8;
          ppuVar5 = ppuVar5 + 7;
        } while (lVar3 != 0x1a0);
        DAT_00101f78 = 0;
        sysfs_create_group(plVar2[2] + 0x38,&tran_test_sysfs_attr_group);
        plVar2[0x1c] = (long)pd_tcp_notifier_call_cfi_jt;
        iVar1 = register_tcp_dev_notifier(plVar2[0x1b],plVar2 + 0x1c,0xf);
        if (iVar1 < 0) {
          printk(&DAT_00102f4a,"tran_test_probe");
          iVar1 = -0x16;
        }
        else {
          printk(&DAT_001037ca,"tran_test_probe");
          iVar1 = 0;
        }
      }
      goto LAB_00100444;
    }
  }
  iVar1 = -0xc;
LAB_00100444:
  if (___stack_chk_guard != local_28) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return iVar1;
}

