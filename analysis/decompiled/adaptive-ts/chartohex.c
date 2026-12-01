// chartohex  entry=00102b84

uint chartohex(byte param_1,byte param_2)

{
  uint uVar1;
  uint uVar2;
  
  if ((byte)(param_1 - 0x30) < 10) {
    uVar1 = (uint)param_1 * 0x10 - 0x300;
  }
  else {
    uVar1 = 0xa0;
    switch(param_1) {
    case 0x41:
    case 0x61:
      break;
    case 0x42:
    case 0x62:
      uVar1 = 0xb0;
      break;
    case 0x43:
    case 99:
      uVar1 = 0xc0;
      break;
    case 0x44:
    case 100:
      uVar1 = 0xd0;
      break;
    case 0x45:
    case 0x65:
      uVar1 = 0xe0;
      break;
    case 0x46:
    case 0x66:
      uVar1 = 0xf0;
      break;
    default:
      uVar1 = 0;
    }
  }
  if ((byte)(param_2 - 0x30) < 10) {
    return (uVar1 + param_2) - 0x30;
  }
  switch(param_2) {
  case 0x41:
  case 0x61:
    uVar2 = 10;
    break;
  case 0x42:
  case 0x62:
    uVar2 = 0xb;
    break;
  case 0x43:
  case 99:
    return uVar1 | 0xc;
  case 0x44:
  case 100:
    uVar2 = 0xd;
    break;
  case 0x45:
  case 0x65:
    return uVar1 | 0xe;
  case 0x46:
  case 0x66:
    uVar1 = uVar1 | 0xf;
  default:
    return uVar1;
  }
  return uVar1 | uVar2;
}

