// aw862xx_trig_init  entry=001065d8

void aw862xx_trig_init(long param_1)

{
  undefined8 uVar1;
  undefined8 *in_x18;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  printk(&DAT_00117f6f,"haptic_nv",0x42b,"aw862xx_trig_init");
  if (*(int *)(param_1 + 0x28) - 2U < 2) {
    printk(&DAT_00117f6f,"haptic_nv",0x423,"aw862xx_set_trig");
    *(char *)(param_1 + 0x533) = (char)*(undefined4 *)(param_1 + 0x57c);
    uVar1 = 0;
    *(char *)(param_1 + 0x534) = (char)*(undefined4 *)(param_1 + 0x580);
    *(char *)(param_1 + 0x535) = (char)*(undefined4 *)(param_1 + 0x584);
    *(char *)(param_1 + 0x537) = (char)*(undefined4 *)(param_1 + 0x588);
    *(char *)(param_1 + 0x536) = (char)*(undefined4 *)(param_1 + 0x58c);
    *(char *)(param_1 + 0x538) = (char)*(undefined4 *)(param_1 + 0x590);
    *(char *)(param_1 + 0x532) = (char)*(undefined4 *)(param_1 + 0x594);
  }
  else {
    if (*(int *)(param_1 + 0x28) != 1) {
      return;
    }
    printk(&DAT_00117f6f,"haptic_nv",0x423,"aw862xx_set_trig");
    *(char *)(param_1 + 0x533) = (char)*(undefined4 *)(param_1 + 0x57c);
    *(char *)(param_1 + 0x534) = (char)*(undefined4 *)(param_1 + 0x580);
    *(char *)(param_1 + 0x535) = (char)*(undefined4 *)(param_1 + 0x584);
    *(char *)(param_1 + 0x537) = (char)*(undefined4 *)(param_1 + 0x588);
    *(char *)(param_1 + 0x536) = (char)*(undefined4 *)(param_1 + 0x58c);
    *(char *)(param_1 + 0x538) = (char)*(undefined4 *)(param_1 + 0x590);
    *(char *)(param_1 + 0x532) = (char)*(undefined4 *)(param_1 + 0x594);
    aw862xx_haptic_trig_param_config(param_1,0);
    printk(&DAT_00117f6f,"haptic_nv",0x423,"aw862xx_set_trig");
    *(char *)(param_1 + 0x53c) = (char)*(undefined4 *)(param_1 + 0x598);
    *(char *)(param_1 + 0x53d) = (char)*(undefined4 *)(param_1 + 0x59c);
    *(char *)(param_1 + 0x53e) = (char)*(undefined4 *)(param_1 + 0x5a0);
    *(char *)(param_1 + 0x540) = (char)*(undefined4 *)(param_1 + 0x5a4);
    *(char *)(param_1 + 0x53f) = (char)*(undefined4 *)(param_1 + 0x5a8);
    *(char *)(param_1 + 0x541) = (char)*(undefined4 *)(param_1 + 0x5ac);
    *(char *)(param_1 + 0x53b) = (char)*(undefined4 *)(param_1 + 0x5b0);
    aw862xx_haptic_trig_param_config(param_1,1);
    printk(&DAT_00117f6f,"haptic_nv",0x423,"aw862xx_set_trig");
    *(char *)(param_1 + 0x545) = (char)*(undefined4 *)(param_1 + 0x5b4);
    *(char *)(param_1 + 0x546) = (char)*(undefined4 *)(param_1 + 0x5b8);
    *(char *)(param_1 + 0x547) = (char)*(undefined4 *)(param_1 + 0x5bc);
    *(char *)(param_1 + 0x549) = (char)*(undefined4 *)(param_1 + 0x5c0);
    *(char *)(param_1 + 0x548) = (char)*(undefined4 *)(param_1 + 0x5c4);
    *(char *)(param_1 + 0x54a) = (char)*(undefined4 *)(param_1 + 0x5c8);
    *(char *)(param_1 + 0x544) = (char)*(undefined4 *)(param_1 + 0x5cc);
    uVar1 = 2;
  }
  aw862xx_haptic_trig_param_config(param_1,uVar1);
  return;
}

