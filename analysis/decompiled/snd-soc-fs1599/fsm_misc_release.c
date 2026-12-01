// fsm_misc_release  entry=00106d74

undefined8 fsm_misc_release(undefined8 param_1,long param_2)

{
  undefined8 uVar1;
  undefined8 *in_x18;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  if (param_2 == 0) {
    uVar1 = 0xffffffea;
  }
  else {
    g_misc_opened = 0;
    uVar1 = 0;
    if (*(long *)(param_2 + 0xd8) != 0) {
      kfree();
      uVar1 = 0;
    }
  }
  return uVar1;
}

