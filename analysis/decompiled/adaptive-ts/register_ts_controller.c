// register_ts_controller  entry=00100420

undefined8 register_ts_controller(long param_1)

{
  char *pcVar1;
  pointer_____offset_0x268___ puVar2;
  long *plVar3;
  ulong uVar4;
  undefined8 uVar5;
  undefined8 *in_x18;
  pointer_____offset_0x268___ puVar6;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  if ((param_1 == 0) || (DAT_00106740 == 1)) {
    pcVar1 = "controller is null";
    if (param_1 != 0) {
      pcVar1 = "TRAN_NOT_RUN_MODE";
    }
    printk("[tran_touch-INFO]%s %d:Don\'t register reason %s\n","register_ts_controller",0x113,
           pcVar1);
    uVar5 = 0xffffffff;
  }
  else {
    plVar3 = (long *)vmalloc(0x18);
    if (plVar3 == (long *)0x0) {
      printk(&DAT_00108dde,"register_ts_controller",0x11a);
      uVar5 = 0xffffffff;
    }
    else {
      puVar6 = (pointer_____offset_0x268___)(plVar3 + 1);
      *(undefined8 *)puVar6 = 0;
      *plVar3 = param_1;
      plVar3[2] = 0;
      mutex_lock(&DAT_00106840);
      puVar2 = PTR_LOOP_001069a8;
      uVar4 = __list_add_valid(puVar6,PTR_LOOP_001069a8,&PTR_LOOP_001069a0);
      if ((uVar4 & 1) != 0) {
        PTR_LOOP_001069a8 = puVar6;
        plVar3[1] = (long)&PTR_LOOP_001069a0;
        plVar3[2] = (long)puVar2;
        *(pointer_____offset_0x268___ *)puVar2 = puVar6;
      }
      mutex_unlock(&DAT_00106840);
      uVar4 = queue_work_on(0x20,DAT_00106890,&DAT_00106930);
      if ((uVar4 & 1) == 0) {
        printk(&DAT_00108171,"register_ts_controller",0x128);
      }
      uVar5 = 0;
    }
  }
  return uVar5;
}

