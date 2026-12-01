// silfp_wakelock_ctl  entry=0010f118

void silfp_wakelock_ctl(long param_1,char param_2)

{
  undefined8 *in_x18;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  if (param_2 == '\0') {
    __pm_relax(*(undefined8 *)(param_1 + 0x3c8));
  }
  else {
    pm_wakeup_ws_event(*(undefined8 *)(param_1 + 0x3c8),0x9c4,0);
  }
  return;
}

