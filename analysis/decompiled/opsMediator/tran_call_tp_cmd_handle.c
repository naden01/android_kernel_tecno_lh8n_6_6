// tran_call_tp_cmd_handle  entry=001001d8

undefined8 tran_call_tp_cmd_handle(ulong param_1,undefined8 param_2)

{
  code *pcVar1;
  undefined8 uVar2;
  undefined8 *in_x18;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  pcVar1 = tran_module_intf_1_0;
  if (tran_module_intf_1_0 == (code *)0x0) {
    uVar2 = 0xffffffff;
  }
  else {
    if (tran_module_intf_1_0 != __typeid__ZTSFjjPvE_global_addr) {
      __cfi_slowpath(0xa808b520a5a32ac4,tran_module_intf_1_0);
      param_1 = param_1 & 0xffffffff;
    }
    uVar2 = (*pcVar1)(param_1,param_2);
  }
  return uVar2;
}

