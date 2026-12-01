// silfp_keyevent  entry=0010ee7c

undefined8 silfp_keyevent(long param_1,uint *param_2)

{
  short sVar1;
  ushort uVar2;
  code *pcVar3;
  bool bVar4;
  undefined8 uVar5;
  uint uVar6;
  uint uVar7;
  ulong uVar8;
  undefined8 *in_x18;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  if (*(long *)(param_1 + 0x138) == 0) {
    printk(&DAT_0011867f,"silfp_keyevent",0x124,"silfp_keyevent");
    return 0xffffffff;
  }
  uVar6 = *param_2;
  if (uVar6 - 1 < 9) {
    if (uVar6 == 9) {
      param_2[0] = 5;
      param_2[1] = 0;
LAB_0010ef04:
      uVar6 = 5;
      uVar8 = 4;
    }
    else {
      if (uVar6 == 8) {
        param_2[0] = 5;
        param_2[1] = 1;
        goto LAB_0010ef04;
      }
      uVar8 = (ulong)(uVar6 - 1);
    }
    sVar1 = *(short *)(param_1 + uVar8 * 2 + 0x3d0);
    if (sVar1 == 0) goto LAB_0010ef1c;
    printk(&DAT_0011503a,"silfp_keyevent",0x138,"silfp_keyevent",sVar1);
    if (0xf < *param_2 - 1) {
LAB_0010f0ac:
                    /* WARNING: Does not return */
      pcVar3 = (code *)SoftwareBreakpoint(0x5512,0x10f0b0);
      (*pcVar3)();
    }
    uVar2 = *(ushort *)(param_1 + (ulong)(*param_2 - 1) * 2 + 0x3d0);
    uVar6 = (uint)uVar2;
    if (uVar2 == 0) {
      return 0;
    }
    uVar7 = param_2[1];
    uVar5 = *(undefined8 *)(param_1 + 0x138);
    if (uVar7 == 2) {
      input_event(uVar5,1,uVar6,1);
      input_event(*(undefined8 *)(param_1 + 0x138),0,0,0);
      if (0xf < *param_2 - 1) goto LAB_0010f0ac;
      uVar5 = *(undefined8 *)(param_1 + 0x138);
      uVar6 = (uint)*(ushort *)(param_1 + (ulong)(*param_2 - 1) * 2 + 0x3d0);
      bVar4 = false;
      goto LAB_0010f078;
    }
  }
  else {
LAB_0010ef1c:
    if (uVar6 - 1 < 7) {
      uVar6 = *(uint *)(&DAT_001198d4 + (ulong)(uVar6 - 1) * 8);
      printk(&DAT_00117d4d,"silfp_keyevent",0x14c,"silfp_keyevent",uVar6);
      uVar5 = *(undefined8 *)(param_1 + 0x138);
      if (param_2[1] == 2) {
        input_event(uVar5,1,uVar6,1);
        input_event(*(undefined8 *)(param_1 + 0x138),0,0,0);
        uVar5 = *(undefined8 *)(param_1 + 0x138);
        bVar4 = false;
      }
      else {
        bVar4 = param_2[1] != 0;
      }
      goto LAB_0010f078;
    }
    printk(&DAT_001192af,"silfp_keyevent",0x15f,"silfp_keyevent");
    uVar6 = *param_2;
    uVar7 = param_2[1];
    uVar5 = *(undefined8 *)(param_1 + 0x138);
  }
  bVar4 = uVar7 != 0;
LAB_0010f078:
  input_event(uVar5,1,uVar6,bVar4);
  input_event(*(undefined8 *)(param_1 + 0x138),0,0,0);
  return 0;
}

