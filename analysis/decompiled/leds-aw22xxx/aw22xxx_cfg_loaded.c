// aw22xxx_cfg_loaded  entry=001022e4

void aw22xxx_cfg_loaded(ulong *param_1,long param_2)

{
  byte *pbVar1;
  byte bVar2;
  code *pcVar3;
  uint uVar4;
  undefined8 *in_x18;
  byte bVar5;
  int iVar6;
  ulong uVar7;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  printk(&DAT_00105385,"aw22xxx_cfg_loaded");
  bVar5 = *(byte *)(param_2 + 0x306);
  if (param_1 == (ulong *)0x0) {
    if (0x25 < bVar5) {
LAB_001024c4:
                    /* WARNING: Does not return */
      pcVar3 = (code *)SoftwareBreakpoint(0x5512,0x1024c8);
      (*pcVar3)();
    }
    printk(&DAT_00105ab0,"aw22xxx_cfg_loaded",aw22xxx_cfg_name + (ulong)bVar5 * 0x40);
    release_firmware(0);
  }
  else {
    if (0x25 < bVar5) goto LAB_001024c4;
    printk(&DAT_00105d03,"aw22xxx_cfg_loaded",aw22xxx_cfg_name + (ulong)bVar5 * 0x40,*param_1);
    if (*param_1 != 0) {
      uVar7 = 0;
      bVar5 = 0;
      iVar6 = 2;
      do {
        pbVar1 = (byte *)(param_1[1] + uVar7);
        bVar2 = *pbVar1;
        if (bVar2 == 0xff) {
          bVar5 = pbVar1[1];
        }
        if ((*(char *)(param_2 + 0x307) == '\x01') || (bVar5 != 1)) {
          aw22xxx_i2c_write(param_2,bVar2,pbVar1[1]);
          if ((bVar5 == 0) &&
             ((*(char *)(param_1[1] + uVar7) == '\x02' &&
              ((((char *)(param_1[1] + uVar7))[1] & 1U) != 0)))) {
            msleep(2);
          }
        }
        else {
          uVar4 = bVar2 - 0x10;
          if (uVar4 < 0x1b) {
            uVar4 = *(uint *)(param_2 + 0x308 + ((ulong)(uVar4 & 0xff) / 3) * 4) >>
                    (ulong)((((uVar4 & 0xff) / 3) * -3 + uVar4 & 0xff) * -8 + 0x10 & 0x1f);
          }
          else {
            uVar4 = (uint)pbVar1[1];
          }
          aw22xxx_i2c_write(param_2,bVar2,uVar4);
        }
        uVar7 = (ulong)iVar6;
        iVar6 = iVar6 + 2;
      } while (uVar7 < *param_1);
    }
    release_firmware(param_1);
    printk(&DAT_00105433,"aw22xxx_cfg_loaded");
    if (*(char *)(param_2 + 0x306) == '\b') {
      *(undefined4 *)(param_2 + 0x330) = 1;
    }
    mutex_unlock(param_2 + 0x2c0);
  }
  return;
}

