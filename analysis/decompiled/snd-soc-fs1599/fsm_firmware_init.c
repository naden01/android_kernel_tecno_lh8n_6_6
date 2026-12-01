// fsm_firmware_init  entry=001079dc

int fsm_firmware_init(long param_1)

{
  long lVar1;
  int iVar2;
  undefined *puVar3;
  undefined8 *in_x18;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  lVar1 = g_fsm_pdev;
  if (param_1 == 0) {
    puVar3 = &DAT_00109f9c;
  }
  else {
    if (DAT_00108c30 != 0) {
      return 0x350b;
    }
    if ((g_fsm_fw_init & 1) != 0) {
      return 0x350b;
    }
    if (g_fsm_pdev != 0) {
      printk(&DAT_0010975d,"fsm_firmware_init",param_1);
      iVar2 = request_firmware_nowait
                        (&__this_module,1,param_1,lVar1,0xcc0,lVar1,fsm_firmware_inited_cfi_jt);
      if (iVar2 == 0) {
        g_fsm_fw_init = 1;
        return 0;
      }
      printk(&DAT_0010986b,"fsm_firmware_init",param_1,iVar2);
      return iVar2;
    }
    puVar3 = &DAT_00109f23;
  }
  printk(puVar3,"fsm_firmware_init");
  return -0x16;
}

