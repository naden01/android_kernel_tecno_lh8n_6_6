// cdfinger_release_wakelock  entry=0010c210

void cdfinger_release_wakelock(long param_1)

{
  undefined8 *in_x18;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  printk(&DAT_001191bd,"cdfinger_release_wakelock",0x50);
  __pm_relax(*(undefined8 *)(param_1 + 0x240));
  printk(&DAT_00118618,"cdfinger_release_wakelock",0x56);
  return;
}

