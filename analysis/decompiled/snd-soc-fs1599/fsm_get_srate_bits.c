// fsm_get_srate_bits  entry=00103000

undefined4 fsm_get_srate_bits(long param_1,uint param_2)

{
  undefined4 uVar1;
  undefined4 uVar2;
  undefined8 *in_x18;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  if (param_1 != 0) {
    if (param_2 < 0xbb81) {
      if ((int)param_2 < 0xac44) {
        if (param_2 == 8000) {
          return 0;
        }
        if (param_2 == 16000) {
          return 3;
        }
        if (param_2 == 32000) {
          uVar2 = 8;
          if ((*(byte *)(param_1 + 0x2e6) & 8) != 0) {
            uVar2 = 6;
          }
          return uVar2;
        }
      }
      else if ((int)param_2 < 0x15888) {
        if (param_2 == 0xac44) {
          return 7;
        }
        if (param_2 == 48000) {
          return 8;
        }
      }
      else {
        if (param_2 == 0x15888) {
          return 9;
        }
        if (param_2 == 96000) {
          return 10;
        }
      }
    }
    else {
      if (*(char *)(param_1 + 0x2cb) == '\a') {
        uVar2 = 10;
        if (param_2 != 96000) {
          uVar2 = 0xffffffea;
        }
        uVar1 = 9;
        if (param_2 != 0x15888) {
          uVar1 = uVar2;
        }
        return uVar1;
      }
      printk(&DAT_00109bef,"fsm_get_srate_bits",*(undefined1 *)(param_1 + 0x2c9));
    }
  }
  return 0xffffffea;
}

