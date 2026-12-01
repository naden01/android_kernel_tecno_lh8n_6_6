// gf_key_nav_adjust_type_value  entry=0010a304

undefined8 gf_key_nav_adjust_type_value(int *param_1,int param_2)

{
  int iVar1;
  
  if (param_2 == 0x40086709) {
    if (*param_1 != 1) {
      return 0;
    }
    iVar1 = 0x10;
  }
  else {
    if (param_2 != 0x4004670e) {
      return 0;
    }
    switch(*param_1) {
    case 1:
      iVar1 = 6;
      break;
    case 2:
      iVar1 = 7;
      break;
    case 3:
      iVar1 = 8;
      break;
    case 4:
      iVar1 = 9;
      break;
    case 5:
      iVar1 = 10;
      break;
    case 6:
      iVar1 = 0xb;
      break;
    case 7:
      iVar1 = 0xc;
      break;
    case 8:
      iVar1 = 0xd;
      break;
    case 9:
      iVar1 = 0xe;
      break;
    case 10:
      iVar1 = 0xf;
      break;
    default:
      goto switchD_0010a34c_default;
    }
  }
  *param_1 = iVar1;
switchD_0010a34c_default:
  return 0;
}

