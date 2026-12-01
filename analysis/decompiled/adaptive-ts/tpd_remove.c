// tpd_remove  entry=00100e9c

undefined8 tpd_remove(void)

{
  code *pcVar1;
  undefined8 *in_x18;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  if ((DAT_001069c8 != 0) &&
     (pcVar1 = *(code **)(*(long *)(DAT_001069c8 + 8) + 8), pcVar1 != (code *)0x0)) {
    if (1 < ((ulong)(pcVar1 + -0x1060f8) >> 3 | (long)pcVar1 << 0x3d)) {
      __cfi_slowpath(0x4fc348806e209b62,pcVar1);
    }
    (*pcVar1)(&g_tran_ts);
  }
  return 0;
}

