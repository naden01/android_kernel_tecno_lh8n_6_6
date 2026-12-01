// SetDozeStatus  entry=00101fe0

void SetDozeStatus(void)

{
  gesture_status =
       (uint)(((gesturedouble_enabled != 0 || gesturechar_enabled != 0) || gesturemusic_enabled != 0
              ) || gestureclick_enabled != 0);
  return;
}

