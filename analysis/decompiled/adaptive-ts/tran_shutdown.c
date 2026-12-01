// tran_shutdown  entry=00100f28

void tran_shutdown(void)

{
  long lVar1;
  code *pcVar2;
  undefined8 *in_x18;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  lVar1 = DAT_001069c8;
  printk("[tran_touch]++++++++++%s: In(%d)++++++++++\n","tran_shutdown",0x235);
  if ((lVar1 != 0) && (pcVar2 = *(code **)(*(long *)(lVar1 + 8) + 8), pcVar2 != (code *)0x0)) {
    if (1 < ((ulong)(pcVar2 + -0x1060f8) >> 3 | (long)pcVar2 << 0x3d)) {
      __cfi_slowpath(0x4fc348806e209b62,pcVar2);
    }
    (*pcVar2)(&g_tran_ts);
  }
  return;
}

