// hw_reset_set  entry=0010d094

long hw_reset_set(undefined8 param_1,undefined8 param_2,char *param_3,long param_4)

{
  long lVar1;
  int iVar2;
  code *pcVar3;
  undefined8 *in_x18;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  lVar1 = g_tran_fp_datap;
  iVar2 = strncmp(param_3,"reset",5);
  if (iVar2 == 0) {
    pcVar3 = *(code **)(lVar1 + 0x340);
    if (pcVar3 != __typeid__ZTSFiP12tran_fp_datajjE_global_addr) {
      __cfi_slowpath(0xe4a4acbb66f7559b,pcVar3);
    }
    iVar2 = (*pcVar3)(lVar1,*(undefined4 *)(lVar1 + 900),*(undefined4 *)(lVar1 + 0x388));
    if (iVar2 != 0) {
      param_4 = (long)iVar2;
    }
  }
  else {
    param_4 = -0x16;
  }
  return param_4;
}

