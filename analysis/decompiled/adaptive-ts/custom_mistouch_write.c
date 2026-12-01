// custom_mistouch_write  entry=00103900

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void custom_mistouch_write(undefined8 param_1,undefined8 param_2,long param_3)

{
  char cVar1;
  code *pcVar2;
  int iVar3;
  uint uVar4;
  long lVar5;
  char *pcVar6;
  undefined8 uVar7;
  undefined8 *in_x18;
  ulong uVar8;
  uint uVar9;
  undefined8 unaff_x30;
  uint local_2e8 [18];
  undefined8 local_2a0;
  undefined8 local_298;
  undefined8 local_290;
  undefined8 local_288;
  undefined8 uStack_280;
  undefined8 local_278;
  undefined8 uStack_270;
  undefined8 local_268;
  undefined8 local_260;
  undefined8 local_258;
  undefined8 uStack_250;
  undefined8 local_248;
  undefined8 uStack_240;
  undefined8 local_238;
  undefined8 uStack_230;
  undefined8 local_228;
  undefined8 uStack_220;
  undefined8 local_218;
  undefined8 local_210;
  undefined8 local_208;
  undefined8 local_200;
  char local_1f8 [400];
  long local_68;
  
  *in_x18 = unaff_x30;
  local_68 = ___stack_chk_guard;
  memset(local_1f8,0,400);
  lVar5 = DAT_001069c0;
  local_208 = 0;
  local_200 = 0;
  local_218 = 0;
  local_210 = 0;
  local_228 = 0;
  uStack_220 = 0;
  local_238 = 0;
  uStack_230 = 0;
  local_248 = 0;
  uStack_240 = 0;
  local_258 = 0;
  uStack_250 = 0;
  local_268 = 0;
  local_260 = 0;
  local_278 = 0;
  uStack_270 = 0;
  local_288 = 0;
  uStack_280 = 0;
  local_298 = 0;
  local_290 = 0;
  local_2e8[0x10] = 0;
  local_2e8[0x11] = 0;
  local_2a0 = 0;
  local_2e8[0xc] = 0;
  local_2e8[0xd] = 0;
  local_2e8[0xe] = 0;
  local_2e8[0xf] = 0;
  local_2e8[8] = 0;
  local_2e8[9] = 0;
  local_2e8[10] = 0;
  local_2e8[0xb] = 0;
  local_2e8[4] = 0;
  local_2e8[5] = 0;
  local_2e8[6] = 0;
  local_2e8[7] = 0;
  local_2e8[0] = 0;
  local_2e8[1] = 0;
  local_2e8[2] = 0;
  local_2e8[3] = 0;
  if (DAT_001069c0 == 0) {
    printk(&DAT_00108587,"custom_mistouch_write",0x192);
    lVar5 = -0x16;
  }
  else if (param_3 - 1U < 400) {
    __check_object_size(local_1f8,param_3,0);
    iVar3 = _copy_from_user_137(local_1f8,param_2,param_3);
    if (iVar3 == 0) {
      uVar8 = 0;
      uVar9 = 0;
      local_1f8[param_3 + -1] = '\0';
      do {
        cVar1 = local_1f8[uVar8];
        if ((cVar1 == 'X') || (cVar1 == 'x')) {
          if ((int)uVar9 < 0x3c) {
            if (0x18d < uVar8) break;
            if ((byte)(local_1f8[uVar8 + 2] | 0x20U) == 0x20) {
              uVar4 = (byte)local_1f8[uVar8 + 1] - 0x30;
              if (9 < uVar4) {
                uVar4 = 0;
                switch((uint)(byte)local_1f8[uVar8 + 1]) {
                case 0x41:
                case 0x61:
                  uVar4 = 10;
                  break;
                case 0x42:
                case 0x62:
                  uVar4 = 0xb;
                  break;
                case 0x43:
                case 99:
                  uVar4 = 0xc;
                  break;
                case 0x44:
                case 100:
                  uVar4 = 0xd;
                  break;
                case 0x45:
                case 0x65:
                  uVar4 = 0xe;
                  break;
                case 0x46:
                case 0x66:
                  uVar4 = 0xf;
                }
              }
              if (0x3b < uVar9) break;
              local_2e8[uVar9] = uVar4;
              uVar9 = uVar9 + 1;
            }
            else {
              if (0x3b < uVar9) break;
              uVar4 = chartohex(local_1f8[uVar8 + 1]);
              local_2e8[uVar9] = uVar4;
              uVar9 = uVar9 + 1;
            }
          }
        }
        else if (cVar1 == '\0') {
          if (DAT_00106748 == 0xb) {
            pcVar6 = "\x013[tran_touch-ERROR]%s %d:TP already suspended do not set game_mode\n";
            uVar7 = 0x1ad;
LAB_00103d08:
            printk(pcVar6,"custom_mistouch_write",uVar7);
          }
          else {
            if (local_2e8[0] == 6) {
              _DAT_00106758 = CONCAT44(local_2e8[8],local_2e8[7]);
              _DAT_00106770 = CONCAT44(local_2e8[0xe],local_2e8[0xd]);
              DAT_00106760 = local_2e8[9];
              DAT_00106764 = local_2e8[10];
              DAT_00106768 = local_2e8[0xb];
              DAT_0010676c = local_2e8[0xc];
              _DAT_00106778 = local_2a0;
              _DAT_00106790 = local_288;
              _DAT_00106798 = CONCAT44((undefined4)uStack_270,local_278._4_4_);
              _DAT_001067a0 = CONCAT44((undefined4)local_268,uStack_270._4_4_);
              DAT_001067b4 = (undefined4)local_258;
              _DAT_00106780 = local_298;
              _DAT_001067b8 = local_248;
              _DAT_001067c0 = uStack_240;
              _DAT_001067c8 = local_238;
              _DAT_001067d0 = uStack_230;
              _DAT_001067d8 = CONCAT44((undefined4)local_218,uStack_220._4_4_);
              _DAT_00106788 = local_290;
              DAT_001067a8 = local_268._4_4_;
              DAT_001067ac = (undefined4)local_260;
              DAT_001067b0 = (undefined4)((ulong)local_260 >> 0x20);
              DAT_001067e0 = local_218._4_4_;
              DAT_001067e4 = (undefined4)local_210;
              DAT_001067e8 = (undefined4)((ulong)local_210 >> 0x20);
              DAT_001067ec = (undefined4)local_208;
              DAT_001067f0 = (undefined4)((ulong)local_208 >> 0x20);
              DAT_001067f4 = (undefined4)local_200;
              pcVar2 = *(code **)(*(long *)(lVar5 + 0x30) + 0x18);
              __cfi_slowpath(0x9c2ff6c65e783d8c,pcVar2);
              uVar7 = 1;
            }
            else {
              if (local_2e8[0] != 1) {
                pcVar6 = "[tran_touch-INFO]%s %d:can\'t find cmd\n";
                uVar7 = 0x1cd;
                goto LAB_00103d08;
              }
              DAT_001067e8 = 0;
              DAT_001067ec = 0;
              DAT_001067f0 = 0;
              DAT_001067f4 = 0;
              _DAT_001067d8 = 0;
              DAT_001067e0 = 0;
              DAT_001067e4 = 0;
              _DAT_001067c8 = 0;
              _DAT_001067d0 = 0;
              _DAT_001067b8 = 0;
              _DAT_001067c0 = 0;
              DAT_001067a8 = 0;
              DAT_001067ac = 0;
              DAT_001067b0 = 0;
              DAT_001067b4 = 0;
              _DAT_00106798 = 0;
              _DAT_001067a0 = 0;
              _DAT_00106788 = 0;
              _DAT_00106790 = 0;
              _DAT_00106778 = 0;
              _DAT_00106780 = 0;
              DAT_00106768 = 0;
              DAT_0010676c = 0;
              _DAT_00106770 = 0;
              _DAT_00106758 = 0;
              DAT_00106760 = 0;
              DAT_00106764 = 0;
              pcVar2 = *(code **)(*(long *)(lVar5 + 0x30) + 0x18);
              __cfi_slowpath(0x9c2ff6c65e783d8c,pcVar2);
              uVar7 = 2;
            }
            (*pcVar2)(0x6c,uVar7);
          }
          lVar5 = (long)(int)param_3;
          goto LAB_00103c3c;
        }
        uVar8 = uVar8 + 1;
      } while (uVar8 != 400);
                    /* WARNING: Does not return */
      pcVar2 = (code *)SoftwareBreakpoint(0x5512,0x103d14);
      (*pcVar2)();
    }
    printk(&DAT_001084b1,"custom_mistouch_write",0x19c);
    lVar5 = -1;
  }
  else {
    printk(&DAT_0010847b,"custom_mistouch_write",0x196,param_3);
    lVar5 = -0x16;
  }
LAB_00103c3c:
  if (___stack_chk_guard != local_68) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail(lVar5);
  }
  return;
}

