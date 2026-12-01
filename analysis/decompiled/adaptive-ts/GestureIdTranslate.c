// GestureIdTranslate  entry=00101b34

undefined8 GestureIdTranslate(uint param_1)

{
  byte *pbVar1;
  int iVar2;
  long lVar3;
  long lVar4;
  undefined8 *in_x18;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  pbVar1 = *(byte **)(DAT_001069c0 + 0x10);
  g_gtp_gesture = pbVar1[1];
  if (g_gtp_gesture == 0) {
    g_gtp_gesture = 0xff;
    return 0xffffffff;
  }
  if (*pbVar1 != param_1) {
    iVar2 = 1;
    do {
      g_gtp_gesture = pbVar1[(long)iVar2 * 2 + 1];
      if (g_gtp_gesture == 0) {
        g_gtp_gesture = 0xff;
        return 0xffffffff;
      }
      lVar3 = (long)iVar2;
      iVar2 = iVar2 + 1;
    } while (pbVar1[lVar3 * 2] != param_1);
  }
  lVar3 = DAT_001069c0;
  if (g_gtp_gesture != 0x46) {
    printk("[tran_touch-INFO]%s %d:[GESTURE]g_gtp_gesture=0x%x\n","GestureIdTranslate",0x14c);
    lVar3 = DAT_001069c0;
  }
  DAT_001069c0 = lVar3;
  if ((lVar3 == 0) || (*(long *)(lVar3 + 0x28) == 0)) {
    printk(&DAT_00107e46,"GestureHandle",0x15b);
    return 0xffffffff;
  }
  if ((g_gtp_gesture == 0xbe) && (gestureclick_enabled != 0)) {
    printk("[tran_touch-INFO]%s %d:Single finger down\n","GestureHandle",0x160);
    input_event(*(undefined8 *)(lVar3 + 0x28),1,0xbe,1);
    input_event(*(undefined8 *)(lVar3 + 0x28),0,0,0);
    input_event(*(undefined8 *)(lVar3 + 0x28),1,0xbe,0);
    input_event(*(undefined8 *)(lVar3 + 0x28),0,0,0);
    return 2;
  }
  if ((g_gtp_gesture == 0x55) || (g_gtp_gesture == 0x46)) {
    if ((g_gtp_gesture == 0x46) && (DAT_001067f8 == 0)) {
      printk("[tran_touch-INFO]%s %d:gesture FOD key finger down\n","GestureHandle",0x16b);
      input_event(*(undefined8 *)(lVar3 + 0x28),1,0xc3,1);
      input_event(*(undefined8 *)(lVar3 + 0x28),0,0,0);
      DAT_001067f8 = 1;
      return 0;
    }
    if (g_gtp_gesture != 0x55) {
      return 0;
    }
    if (DAT_001067f8 == 1) {
      printk("[tran_touch-INFO]%s %d:gesture FOD key finger up\n","GestureHandle",0x173);
      input_event(*(undefined8 *)(lVar3 + 0x28),1,0xc3,0);
      input_event(*(undefined8 *)(lVar3 + 0x28),0,0,0);
      DAT_001067f8 = 0;
      return 0;
    }
    return 0;
  }
  if (DAT_00106b64 == g_gtp_gesture) {
    lVar4 = 0;
  }
  else if (DAT_00106b70 == g_gtp_gesture) {
    lVar4 = 1;
  }
  else if (DAT_00106b7c == g_gtp_gesture) {
    lVar4 = 2;
  }
  else if (DAT_00106b88 == g_gtp_gesture) {
    lVar4 = 3;
  }
  else if (DAT_00106b94 == g_gtp_gesture) {
    lVar4 = 4;
  }
  else if (DAT_00106ba0 == g_gtp_gesture) {
    lVar4 = 5;
  }
  else if (DAT_00106bac == g_gtp_gesture) {
    lVar4 = 6;
  }
  else if (DAT_00106bb8 == g_gtp_gesture) {
    lVar4 = 7;
  }
  else if (DAT_00106bc4 == g_gtp_gesture) {
    lVar4 = 8;
  }
  else if (DAT_00106bd0 == g_gtp_gesture) {
    lVar4 = 9;
  }
  else if (DAT_00106bdc == g_gtp_gesture) {
    lVar4 = 10;
  }
  else if (DAT_00106be8 == g_gtp_gesture) {
    lVar4 = 0xb;
  }
  else if (DAT_00106bf4 == g_gtp_gesture) {
    lVar4 = 0xc;
  }
  else if (DAT_00106c00 == g_gtp_gesture) {
    lVar4 = 0xd;
  }
  else if (DAT_00106c0c == g_gtp_gesture) {
    lVar4 = 0xe;
  }
  else if (DAT_00106c18 == g_gtp_gesture) {
    lVar4 = 0xf;
  }
  else {
    if (DAT_00106c24 != g_gtp_gesture) goto LAB_00101f40;
    lVar4 = 0x10;
  }
  if ((((&DAT_00106b68)[lVar4 * 3] != 2) || (gesturechar_enabled == 1)) &&
     ((&DAT_00106b63)[lVar4 * 0xc] != '\0')) {
    DAT_001065ab = 0;
    DAT_001065ad = 0;
    DAT_001065aa = g_gtp_gesture;
    input_event(*(long *)(lVar3 + 0x28),1,0xb7,1);
    input_event(*(undefined8 *)(lVar3 + 0x28),0,0,0);
    input_event(*(undefined8 *)(lVar3 + 0x28),1,0xb7,0);
    input_event(*(undefined8 *)(lVar3 + 0x28),0,0,0);
    printk("[tran_touch-INFO]%s %d:[GESTURE]gesture report KEY_F13 done !\n","GestureHandle",0x188);
    return 0;
  }
LAB_00101f40:
  printk("[tran_touch-INFO]%s %d:[GESTURE]Sorry, this gesture has been disabled.\n","GestureHandle",
         0x18c);
  return 1;
}

