// store_gesture_test  entry=001020ec

undefined8
store_gesture_test(undefined8 param_1,undefined8 param_2,char *param_3,undefined8 param_4)

{
  char *pcVar1;
  undefined8 uVar2;
  undefined8 *in_x18;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  if (*param_3 == '1') {
    pcVar1 = "[tran_touch-INFO]%s %d:[GESTURE]gesture test on\n";
    uVar2 = 0x1a5;
    gesturedouble_enabled = 1;
  }
  else {
    if (*param_3 != '0') {
      return param_4;
    }
    gesturedouble_enabled = 0;
    pcVar1 = "[tran_touch-INFO]%s %d:[GESTURE]gesture test off\n";
    uVar2 = 0x1a2;
  }
  printk(pcVar1,"store_gesture_test",uVar2);
  return param_4;
}

