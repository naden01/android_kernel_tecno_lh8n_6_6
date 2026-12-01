// wakeup_enable_set  entry=0010d000

undefined8 wakeup_enable_set(undefined8 param_1,undefined8 param_2,char *param_3,undefined8 param_4)

{
  long lVar1;
  int iVar2;
  undefined8 *in_x18;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  lVar1 = g_tran_fp_datap;
  iVar2 = strncmp(param_3,"enable",6);
  if (iVar2 == 0) {
    *(undefined1 *)(lVar1 + 0x478) = 1;
    DataMemoryBarrier(2,2);
  }
  else {
    iVar2 = strncmp(param_3,"disable",7);
    if (iVar2 == 0) {
      *(undefined1 *)(lVar1 + 0x478) = 0;
      DataMemoryBarrier(2,2);
    }
    else {
      param_4 = 0xffffffffffffffea;
    }
  }
  return param_4;
}

