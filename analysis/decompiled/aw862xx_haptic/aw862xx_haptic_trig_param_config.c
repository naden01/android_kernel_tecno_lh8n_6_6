// aw862xx_haptic_trig_param_config  entry=00109d50

void aw862xx_haptic_trig_param_config(long param_1,char param_2)

{
  uint uVar1;
  char cVar2;
  byte bVar3;
  int iVar4;
  undefined1 *puVar5;
  undefined *puVar6;
  undefined8 uVar7;
  char *pcVar8;
  undefined8 *in_x18;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  uVar1 = *(uint *)(param_1 + 0x28) & 0xfffffffe;
  if ((uVar1 == 2) && (*(char *)(param_1 + 3) != '\0')) {
    *(char *)(param_1 + 0x533) = (char)*(undefined4 *)(param_1 + 0x57c);
    *(char *)(param_1 + 0x534) = (char)*(undefined4 *)(param_1 + 0x580);
    *(char *)(param_1 + 0x535) = (char)*(undefined4 *)(param_1 + 0x584);
    *(char *)(param_1 + 0x537) = (char)*(undefined4 *)(param_1 + 0x588);
    *(char *)(param_1 + 0x536) = (char)*(undefined4 *)(param_1 + 0x58c);
    *(char *)(param_1 + 0x538) = (char)*(undefined4 *)(param_1 + 0x590);
    *(char *)(param_1 + 0x532) = (char)*(undefined4 *)(param_1 + 0x594);
    haptic_nv_i2c_write_bits(param_1,0x44,0xfffffff7,8);
    puVar6 = &DAT_00117c88;
    pcVar8 = "aw862xx_haptic_select_pin";
    uVar7 = 0x3ad;
  }
  else if (param_2 == '\x02') {
    haptic_nv_i2c_write_bits
              (param_1,0x3a,0xffffff1f,
               ((uint)*(byte *)(param_1 + 0x545) << 1 | (uint)*(byte *)(param_1 + 0x546) << 2 |
               (uint)*(byte *)(param_1 + 0x544)) << 5);
    cVar2 = *(char *)(param_1 + 0x547);
    bVar3 = *(byte *)(param_1 + 0x549);
    puVar5 = (undefined1 *)__kmalloc(2,0xcc0);
    *puVar5 = 0x35;
    puVar5[1] = bVar3 | cVar2 << 7;
    iVar4 = i2c_transfer_buffer_flags(*(undefined8 *)(param_1 + 0x370),puVar5,2,0);
    if (iVar4 < 0) {
      printk(&DAT_00118375,"haptic_nv",0x81,"haptic_nv_i2c_writes",0x35);
    }
    kfree(puVar5);
    cVar2 = *(char *)(param_1 + 0x548);
    bVar3 = *(byte *)(param_1 + 0x54a);
    puVar5 = (undefined1 *)__kmalloc(2,0xcc0);
    *puVar5 = 0x38;
    puVar5[1] = bVar3 | cVar2 << 7;
    iVar4 = i2c_transfer_buffer_flags(*(undefined8 *)(param_1 + 0x370),puVar5,2,0);
    if (iVar4 < 0) {
      printk(&DAT_00118375,"haptic_nv",0x81,"haptic_nv_i2c_writes",0x38);
    }
    kfree(puVar5);
    puVar6 = &DAT_0011a978;
    pcVar8 = "aw862xx_haptic_trig_param_config";
    uVar7 = 0x419;
  }
  else if (param_2 == '\x01') {
    haptic_nv_i2c_write_bits
              (param_1,0x39,0xfffffff1,
               ((uint)*(byte *)(param_1 + 0x53c) << 1 | (uint)*(byte *)(param_1 + 0x53d) << 2 |
               (uint)*(byte *)(param_1 + 0x53b)) << 1);
    cVar2 = *(char *)(param_1 + 0x53e);
    bVar3 = *(byte *)(param_1 + 0x540);
    puVar5 = (undefined1 *)__kmalloc(2,0xcc0);
    *puVar5 = 0x34;
    puVar5[1] = bVar3 | cVar2 << 7;
    iVar4 = i2c_transfer_buffer_flags(*(undefined8 *)(param_1 + 0x370),puVar5,2,0);
    if (iVar4 < 0) {
      printk(&DAT_00118375,"haptic_nv",0x81,"haptic_nv_i2c_writes",0x34);
    }
    kfree(puVar5);
    cVar2 = *(char *)(param_1 + 0x53f);
    bVar3 = *(byte *)(param_1 + 0x541);
    puVar5 = (undefined1 *)__kmalloc(2,0xcc0);
    *puVar5 = 0x37;
    puVar5[1] = bVar3 | cVar2 << 7;
    iVar4 = i2c_transfer_buffer_flags(*(undefined8 *)(param_1 + 0x370),puVar5,2,0);
    if (iVar4 < 0) {
      printk(&DAT_00118375,"haptic_nv",0x81,"haptic_nv_i2c_writes",0x37);
    }
    kfree(puVar5);
    puVar6 = &DAT_00118daf;
    pcVar8 = "aw862xx_haptic_trig_param_config";
    uVar7 = 0x408;
  }
  else {
    if (param_2 != '\0') {
      return;
    }
    if (uVar1 == 2) {
      haptic_nv_i2c_write_bits(param_1,0x44,0xfffffff7,0);
      printk(&DAT_00119697,"haptic_nv",0x3a8,"aw862xx_haptic_select_pin");
    }
    haptic_nv_i2c_write_bits
              (param_1,0x39,0xffffff1f,
               ((uint)*(byte *)(param_1 + 0x533) << 1 | (uint)*(byte *)(param_1 + 0x534) << 2 |
               (uint)*(byte *)(param_1 + 0x532)) << 5);
    cVar2 = *(char *)(param_1 + 0x535);
    bVar3 = *(byte *)(param_1 + 0x537);
    puVar5 = (undefined1 *)__kmalloc(2,0xcc0);
    *puVar5 = 0x33;
    puVar5[1] = bVar3 | cVar2 << 7;
    iVar4 = i2c_transfer_buffer_flags(*(undefined8 *)(param_1 + 0x370),puVar5,2,0);
    if (iVar4 < 0) {
      printk(&DAT_00118375,"haptic_nv",0x81,"haptic_nv_i2c_writes",0x33);
    }
    kfree(puVar5);
    cVar2 = *(char *)(param_1 + 0x536);
    bVar3 = *(byte *)(param_1 + 0x538);
    puVar5 = (undefined1 *)__kmalloc(2,0xcc0);
    *puVar5 = 0x36;
    puVar5[1] = bVar3 | cVar2 << 7;
    iVar4 = i2c_transfer_buffer_flags(*(undefined8 *)(param_1 + 0x370),puVar5,2,0);
    if (iVar4 < 0) {
      printk(&DAT_00118375,"haptic_nv",0x81,"haptic_nv_i2c_writes",0x36);
    }
    kfree(puVar5);
    puVar6 = &DAT_0011a0f4;
    pcVar8 = "aw862xx_haptic_trig_param_config";
    uVar7 = 0x3f7;
  }
  printk(puVar6,"haptic_nv",uVar7,pcVar8);
  return;
}

