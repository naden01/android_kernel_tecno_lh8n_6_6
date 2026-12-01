// dsp_event_callback  entry=00101424

void dsp_event_callback(void)

{
  ulong uVar1;
  int iVar2;
  undefined8 *in_x18;
  code *pcVar3;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  uVar1 = DAT_001069c0;
  if (DAT_00106745 == '\0') {
    printk("[tran_touch-INFO]%s %d:vendor_probe_result is false!\n","dsp_event_callback",0xad);
  }
  else {
    pcVar3 = *(code **)(*(long *)(DAT_001069c0 + 0x30) + 0x10);
    __cfi_slowpath(0x5b83a3fd302a5421,pcVar3);
    (*pcVar3)(0);
  }
  state_change_machine(0,DAT_00106748);
  pcVar3 = *(code **)(PTR_g_tpd_ops_001069b0 + 0x18);
  if (pcVar3 != __typeid__ZTSFiPjE_global_addr) {
    __cfi_slowpath(0xacf1de79d22706ab,pcVar3);
  }
  iVar2 = (*pcVar3)(0);
  if (iVar2 == 0x7d2) {
    pcVar3 = *(code **)(*(long *)(uVar1 + 0x30) + 0x18);
    __cfi_slowpath(0x9c2ff6c65e783d8c,pcVar3);
    (*pcVar3)(0x65,1);
    DAT_0010674c = 0x7d1;
  }
  uVar1 = DAT_001069c0;
  if ((DAT_001069c0 == 0) || (0xfffffffffffff000 < DAT_001069c0)) {
    printk(&DAT_00108227,"tp_state_recovery",0x88);
  }
  else if (DAT_00106745 != '\0') {
    pcVar3 = *(code **)(*(long *)(DAT_001069c0 + 0x30) + 0x18);
    if (pcVar3 != (code *)0x0) {
      __cfi_slowpath(0x9c2ff6c65e783d8c,pcVar3);
      (*pcVar3)(0x67,g_tran_ts);
      printk("[tran_touch-INFO]%s %d:resume recover edge reject state = %d\n","tp_state_recovery",
             0x8f,g_tran_ts);
      if (DAT_00106744 != '\0') {
        pcVar3 = *(code **)(*(long *)(uVar1 + 0x30) + 0x18);
        __cfi_slowpath(0x9c2ff6c65e783d8c,pcVar3);
        (*pcVar3)(100,DAT_00106744);
        printk("[tran_touch-INFO]%s %d:resume recover noise high mode state = %d\n",
               "tp_state_recovery",0x92,DAT_00106744);
      }
      pcVar3 = *(code **)(*(long *)(uVar1 + 0x30) + 0x18);
      __cfi_slowpath(0x9c2ff6c65e783d8c,pcVar3);
      (*pcVar3)(0x6b,DAT_0010673c);
      printk("[tran_touch-INFO]%s %d:resume recover edge leve state = %d\n","tp_state_recovery",0x96
             ,DAT_0010673c);
      pcVar3 = *(code **)(*(long *)(uVar1 + 0x30) + 0x18);
      __cfi_slowpath(0x9c2ff6c65e783d8c,pcVar3);
      (*pcVar3)(0x6a,DAT_001067fd);
      printk("[tran_touch-INFO]%s %d:resume recover transient report rate state = %d\n",
             "tp_state_recovery",0x99,DAT_001067fd);
      pcVar3 = *(code **)(*(long *)(uVar1 + 0x30) + 0x18);
      __cfi_slowpath(0x9c2ff6c65e783d8c,pcVar3);
      (*pcVar3)(0x69,DAT_001067fe);
      printk("[tran_touch-INFO]%s %d:resume recover tran report rate state = %d\n",
             "tp_state_recovery",0x9b,DAT_001067fe);
      pcVar3 = *(code **)(*(long *)(uVar1 + 0x30) + 0x18);
      __cfi_slowpath(0x9c2ff6c65e783d8c,pcVar3);
      (*pcVar3)(0x68,DAT_001067ff);
      printk("[tran_touch-INFO]%s %d:resume recover lock point state = %d\n","tp_state_recovery",
             0x9d,DAT_001067ff);
      pcVar3 = *(code **)(*(long *)(uVar1 + 0x30) + 0x18);
      __cfi_slowpath(0x9c2ff6c65e783d8c,pcVar3);
      (*pcVar3)(0x6c,1);
    }
  }
  mutex_unlock(&DAT_00106810);
  printk("[tran_touch-INFO]%s %d:drm notify tp resume end\n","dsp_event_callback",0xba);
  return;
}

