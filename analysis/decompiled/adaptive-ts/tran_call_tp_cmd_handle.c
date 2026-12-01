// tran_call_tp_cmd_handle  entry=001050f0

undefined4 tran_call_tp_cmd_handle(int param_1,int *param_2)

{
  int iVar1;
  int iVar2;
  undefined4 uVar3;
  undefined8 *in_x18;
  code *pcVar4;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  if (DAT_00106745 != '\0') {
    printk("[tran_touch-INFO]%s %d:get ext cmd 0x%x\n","tran_call_tp_cmd_handle",0x59,param_1);
    if (param_1 == 0x3e9) {
      if (param_2 == (int *)0x0) {
        return 0;
      }
      if (*param_2 == 2) {
        pcVar4 = (code *)**(undefined8 **)(DAT_001069c0 + 0x38);
        __cfi_slowpath(0x86b911eb21626b05,pcVar4);
        (*pcVar4)(0);
        return 1;
      }
      if (*param_2 == 1) {
        pcVar4 = (code *)**(undefined8 **)(DAT_001069c0 + 0x38);
        __cfi_slowpath(0x86b911eb21626b05,pcVar4);
        (*pcVar4)(1);
        return 1;
      }
    }
    else {
      if (param_1 == 0x3ea) {
        pcVar4 = *(code **)(*(long *)(DAT_001069c0 + 0x38) + 8);
        if (pcVar4 == (code *)0x0) {
          return 0;
        }
        if (2 < ((ulong)(pcVar4 + -0x105fb8) >> 3 | (long)pcVar4 << 0x3d)) {
          __cfi_slowpath(0x7e04a0fb7ad8bcd5,pcVar4);
        }
        (*pcVar4)();
        return 1;
      }
      if (param_1 == 0x3eb) {
        pcVar4 = *(code **)(PTR_g_tpd_ops_001069b0 + 0x18);
        if (pcVar4 != __typeid__ZTSFiPjE_global_addr) {
          __cfi_slowpath(0xacf1de79d22706ab,pcVar4);
        }
        iVar1 = (*pcVar4)(0);
        pcVar4 = *(code **)PTR_g_tpd_ops_001069b0;
        if (2 < ((ulong)(pcVar4 + -0x106110) >> 3 | (long)pcVar4 << 0x3d)) {
          __cfi_slowpath(0x2b3a43e29242445,pcVar4);
        }
        iVar2 = (*pcVar4)();
        printk("[tran_touch-INFO]%s %d:Get ps_state=%d gesture_state=%d \n","get_tp_mode",0x3f,iVar1
               ,iVar2);
        if (iVar1 == 0x7d1) {
          return 1;
        }
        uVar3 = 2;
        if (iVar2 == 0 || iVar1 != 2000) {
          uVar3 = 0;
        }
        return uVar3;
      }
    }
  }
  return 0;
}

