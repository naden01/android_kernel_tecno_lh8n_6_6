// gesture_switch_status  entry=00102028

undefined4 gesture_switch_status(undefined4 param_1)

{
  undefined4 uVar1;
  
  uVar1 = 0;
  switch(param_1) {
  case 0:
    return gesturedouble_enabled;
  case 1:
    return gesturemusic_enabled;
  case 3:
    return gesturechar_enabled;
  case 4:
    uVar1 = gestureclick_enabled;
  }
  return uVar1;
}

