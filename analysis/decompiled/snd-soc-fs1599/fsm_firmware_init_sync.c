// fsm_firmware_init_sync  entry=00107bb0

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int fsm_firmware_init_sync(long param_1)

{
  long lVar1;
  int iVar2;
  undefined *puVar3;
  undefined8 *in_x18;
  undefined8 unaff_x30;
  undefined4 *local_40;
  long local_38;
  
  *in_x18 = unaff_x30;
  local_38 = ___stack_chk_guard;
  local_40 = (undefined4 *)0x0;
  if (param_1 == 0) {
    puVar3 = &DAT_00109f9c;
  }
  else {
    if (((byte)DAT_00108be0 >> 3 & 1) == 0) {
      if (DAT_00108c30 != 0) {
        iVar2 = 0x350b;
        goto LAB_00107c00;
      }
    }
    else {
      printk(&DAT_001091c3,"fsm_firmware_init_sync");
      DAT_00108be0 = DAT_00108be0 & 0xfffffff7;
      if (DAT_00108c30 != 0) {
        kfree();
      }
      DAT_00108c30 = 0;
    }
    lVar1 = g_fsm_pdev;
    if (g_fsm_pdev != 0) {
      g_fsm_fw_init = 0;
      printk(&DAT_001099df,"fsm_firmware_init_sync",param_1);
      iVar2 = request_firmware(&local_40,param_1,lVar1);
      if (iVar2 == 0) {
        iVar2 = fsm_parse_preset(*(undefined8 *)(local_40 + 2),*local_40);
        release_firmware(local_40);
        if (iVar2 == 0) {
          g_fsm_fw_init = 1;
        }
        else {
          printk(&DAT_0010a095,"fsm_firmware_init_sync",iVar2);
        }
      }
      else {
        printk(&DAT_0010986b,"fsm_firmware_init_sync",param_1,iVar2);
      }
      goto LAB_00107c00;
    }
    puVar3 = &DAT_00109f23;
  }
  printk(puVar3,"fsm_firmware_init_sync");
  iVar2 = -0x16;
LAB_00107c00:
  if (___stack_chk_guard != local_38) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return iVar2;
}

