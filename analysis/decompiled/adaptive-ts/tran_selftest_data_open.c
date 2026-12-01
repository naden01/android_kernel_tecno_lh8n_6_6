// tran_selftest_data_open  entry=00104c5c

undefined8 tran_selftest_data_open(undefined8 param_1,undefined8 param_2)

{
  long lVar1;
  void *__s;
  undefined8 uVar2;
  code *pcVar3;
  undefined8 *in_x18;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  lVar1 = DAT_001069c0;
  __s = (void *)vmalloc(0xa000);
  if (__s == (void *)0x0) {
    printk(&DAT_00108b32,"tran_selftest_data_open",0x3b9);
    uVar2 = 0;
  }
  else {
    *(void **)(lVar1 + 0x18) = __s;
    memset(__s,0,0xa000);
    pcVar3 = *(code **)(*(long *)(lVar1 + 0x30) + 0x40);
    if (pcVar3 != __typeid__ZTSFiPcE_global_addr) {
      __cfi_slowpath(0xf8ea10d0b8f3433,pcVar3);
    }
    (*pcVar3)(__s);
    uVar2 = single_open(param_2,seq_file_demo_show_cfi_jt,__s);
  }
  return uVar2;
}

