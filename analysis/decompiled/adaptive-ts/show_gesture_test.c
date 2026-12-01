// show_gesture_test  entry=001020ac

long show_gesture_test(undefined8 param_1,undefined8 param_2,char *param_3)

{
  int iVar1;
  undefined8 *in_x18;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  iVar1 = sprintf(param_3,"%d\n",(ulong)gesture_status);
  return (long)iVar1;
}

