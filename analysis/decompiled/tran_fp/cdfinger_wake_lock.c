// cdfinger_wake_lock  entry=0010c2d4

void cdfinger_wake_lock(long param_1,int param_2)

{
  undefined8 *in_x18;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  printk(&DAT_00113652,"cdfinger_wake_lock",0x65);
  if (param_2 == 0) {
    __pm_relax(*(undefined8 *)(param_1 + 0x240));
  }
  else {
    __pm_stay_awake();
  }
  return;
}

