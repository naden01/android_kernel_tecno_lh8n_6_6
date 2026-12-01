// gesture_clear_data  entry=0010191c

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void gesture_clear_data(void)

{
  undefined8 *in_x18;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  mutex_lock(&gesture_data_mutex);
  _DAT_001065aa = 0;
  mutex_unlock(&gesture_data_mutex);
  return;
}

