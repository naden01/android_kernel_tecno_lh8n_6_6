// sf_key_nav_adjust_type_value  entry=0010b4b0

undefined8 sf_key_nav_adjust_type_value(undefined4 *param_1,int param_2)

{
  if (param_2 == 0x40087309) {
    switch(*param_1) {
    case 2:
      *param_1 = 3;
      break;
    case 3:
      *param_1 = 4;
      break;
    case 4:
      *param_1 = 0x10;
      break;
    case 5:
      *param_1 = 0x11;
      break;
    case 6:
      *param_1 = 8;
      break;
    case 7:
      *param_1 = 10;
      break;
    case 8:
      *param_1 = 0xb;
      break;
    case 10:
      *param_1 = 0x12;
      break;
    case 0xb:
    case 0xc:
    case 0xd:
    case 0xe:
    case 0xf:
    case 0x10:
    case 0x11:
    case 0x12:
      *param_1 = 0;
    }
  }
  return 0;
}

