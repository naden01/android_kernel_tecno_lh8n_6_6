// set_jeita_charging_topoff_voltage  entry=001017a4

void set_jeita_charging_topoff_voltage(long param_1)

{
  undefined4 uVar1;
  
  if ((((param_1 != 0) && (*(long *)(param_1 + 0xa28) != 0)) && (*(int *)(param_1 + 0x47c) == 5)) &&
     (*(char *)(param_1 + 0xb58) != '\0')) {
    switch(*(undefined4 *)(param_1 + 0xb5c)) {
    case 1:
      uVar1 = DAT_001036f0;
      break;
    case 2:
    case 3:
      uVar1 = DAT_001036f4;
      break;
    case 4:
      uVar1 = DAT_001036fc;
      break;
    case 5:
      uVar1 = DAT_00103700;
      break;
    case 6:
      uVar1 = DAT_00103704;
      break;
    default:
      uVar1 = 4200000;
    }
    *(undefined4 *)(*(long *)(param_1 + 0xa28) + 0x3c) = uVar1;
  }
  return;
}

