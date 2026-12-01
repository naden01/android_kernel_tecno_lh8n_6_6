// cdf_key_nav_adjust_type_value  entry=0010c330

undefined8 cdf_key_nav_adjust_type_value(int *param_1,int param_2)

{
  int iVar1;
  int iVar2;
  
  iVar2 = *param_1;
  iVar1 = 8;
  switch(iVar2) {
  case 0x67:
    break;
  case 0x68:
  case 0x6b:
    goto code_r0x0010c3a0;
  case 0x69:
    iVar1 = 10;
    break;
  case 0x6a:
    iVar1 = 0xb;
    break;
  case 0x6c:
    iVar1 = 9;
    break;
  default:
    if (iVar2 == 0xfe) {
      iVar1 = 0x10;
      break;
    }
    goto code_r0x0010c3a0;
  }
  iVar2 = iVar1;
  *param_1 = iVar2;
code_r0x0010c3a0:
  if (param_2 != 0x4008fb13) {
    return 0;
  }
  switch(iVar2) {
  case 8:
  case 9:
    *param_1 = 0;
    return 0;
  case 10:
    iVar2 = 0x14;
    break;
  case 0xb:
    iVar2 = 0x13;
    break;
  default:
    goto switchD_0010c3d0_default;
  }
  *param_1 = iVar2;
switchD_0010c3d0_default:
  return 0;
}

