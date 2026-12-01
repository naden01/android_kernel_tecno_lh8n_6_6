// aw36515_i2c_probe  entry=00100b18

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined8 aw36515_i2c_probe(long param_1)

{
  ulong uVar1;
  long *plVar2;
  undefined8 uVar3;
  undefined8 *in_x18;
  long lVar4;
  code *pcVar5;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  lVar4 = *(long *)(param_1 + 0x18);
  pcVar5 = *(code **)(*(long *)(lVar4 + 0x10) + 0x20);
  __cfi_slowpath(0x6871e466cec98751,pcVar5);
  uVar1 = (*pcVar5)(lVar4);
  if ((uVar1 & 1) == 0) {
    printk(&DAT_00102c93,"aw36515_i2c_probe");
    uVar3 = 0xffffffed;
  }
  else {
    plVar2 = (long *)kmem_cache_alloc_trace(_DAT_00105130,0xdc0,0x40);
    if (plVar2 == (long *)0x0) {
      uVar3 = 0xfffffff4;
    }
    else {
      *plVar2 = param_1;
      *(long **)(param_1 + 0xb8) = plVar2;
      aw36515_i2c_client = param_1;
      __mutex_init(plVar2 + 2,"&chip->lock",&aw36515_timer_ch1);
      uVar3 = 0;
    }
  }
  return uVar3;
}

