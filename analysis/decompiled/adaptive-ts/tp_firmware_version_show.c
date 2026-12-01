// tp_firmware_version_show  entry=00105600

long tp_firmware_version_show(undefined8 param_1,undefined8 param_2,char *param_3)

{
  int iVar1;
  uint uVar2;
  uint uVar3;
  uint uVar4;
  undefined8 *in_x18;
  code *pcVar5;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  pcVar5 = *(code **)(*(long *)(DAT_001069c0 + 0x30) + 0x20);
  if ((pcVar5 == (code *)0x0) || (*(long *)(*(long *)(DAT_001069c0 + 0x30) + 0x28) == 0)) {
    uVar2 = 0;
    uVar3 = 0;
    uVar4 = 0;
  }
  else {
    __cfi_slowpath(0x605e5176d60dacab,pcVar5);
    uVar2 = (*pcVar5)();
    pcVar5 = *(code **)(*(long *)(DAT_001069c0 + 0x30) + 0x28);
    __cfi_slowpath(0x605e5176d60dacab,pcVar5);
    uVar3 = (*pcVar5)();
    pcVar5 = *(code **)(*(long *)(DAT_001069c0 + 0x30) + 0x30);
    uVar4 = 0;
    if (pcVar5 != (code *)0x0) {
      __cfi_slowpath(0x605e5176d60dacab,pcVar5);
      uVar4 = (*pcVar5)();
    }
    uVar2 = uVar2 & 0xff;
    uVar3 = uVar3 & 0xff;
    printk("[tran_touch-INFO]%s %d:fw:0x%02x bv:0x%02x\n","tp_firmware_version_show",0x1e,uVar2,
           uVar3);
  }
  iVar1 = strcmp("goodix",*(char **)(DAT_001069c0 + 8));
  if (iVar1 == 0) {
    iVar1 = snprintf(param_3,0x20,"0x%02x_0x%02x,bv:0x%02x_0x%02x\n",uVar2,uVar4 & 0xff,uVar2,
                     uVar4 & 0xff);
  }
  else {
    iVar1 = snprintf(param_3,0x20,"0x%02x,bv:0x%02x\n",uVar2,uVar3);
  }
  return (long)iVar1;
}

