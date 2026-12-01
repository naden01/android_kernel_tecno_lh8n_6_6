// egf_key_nav_adjust_type_value  entry=0010fbe4

undefined8 egf_key_nav_adjust_type_value(undefined4 *param_1,int param_2)

{
  undefined4 uVar1;
  
  if (param_2 == 0x31) {
    switch(*param_1) {
    case 0:
      uVar1 = 0xfe;
      break;
    case 1:
      uVar1 = 3;
      break;
    case 2:
      uVar1 = 8;
      break;
    case 3:
      uVar1 = 9;
      break;
    case 4:
      uVar1 = 10;
      break;
    case 5:
      uVar1 = 0xb;
      break;
    case 6:
      uVar1 = 0x13;
      break;
    case 7:
      uVar1 = 0x14;
      break;
    case 8:
      uVar1 = 1;
      break;
    default:
      goto switchD_0010fc10_default;
    }
    *param_1 = uVar1;
  }
switchD_0010fc10_default:
  return 0;
}

