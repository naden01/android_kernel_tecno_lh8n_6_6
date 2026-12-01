// wd_notifier_call  entry=00101274

undefined8 wd_notifier_call(undefined8 param_1,undefined8 param_2,undefined8 *param_3)

{
  int iVar1;
  undefined8 uVar2;
  undefined8 *in_x18;
  char *__s1;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  if (param_3 == (undefined8 *)0x0) {
    uVar2 = 0xffffffff;
  }
  else {
    __s1 = (char *)*param_3;
    iVar1 = strcmp(__s1,"1003000005");
    if (iVar1 == 0) {
      printk(&DAT_001017a6,"wd_notifier_call",__s1,param_3[1]);
      cloudengine_feed_back("1003000005",1);
      uVar2 = 0;
      wd_cloud_feedback = 2;
    }
    else {
      wd_cloud_feedback = 1;
      printk(&DAT_00101f2d,"wd_notifier_call");
      uVar2 = 0;
    }
  }
  return uVar2;
}

