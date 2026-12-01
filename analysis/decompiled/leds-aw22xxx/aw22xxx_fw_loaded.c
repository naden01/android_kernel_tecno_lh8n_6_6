// aw22xxx_fw_loaded  entry=001024c8

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void aw22xxx_fw_loaded(ulong *param_1,undefined8 *param_2)

{
  byte *pbVar1;
  byte bVar2;
  ushort uVar3;
  char cVar4;
  int iVar5;
  uint *puVar6;
  undefined *puVar7;
  undefined1 *puVar8;
  uint uVar9;
  undefined1 uVar10;
  uint uVar11;
  ulong uVar12;
  undefined8 *in_x18;
  undefined8 unaff_x30;
  char local_94 [4];
  byte local_90 [4];
  byte local_8c [4];
  undefined8 local_88;
  undefined8 uStack_80;
  undefined8 local_78;
  undefined8 uStack_70;
  long local_68;
  
  *in_x18 = unaff_x30;
  local_68 = ___stack_chk_guard;
  local_78 = 0;
  uStack_70 = 0;
  local_88 = 0;
  uStack_80 = 0;
  local_94[0] = '\0';
  printk(&DAT_00105385,"aw22xxx_fw_loaded");
  if (param_1 == (ulong *)0x0) {
    printk(&DAT_00105ab0,"aw22xxx_fw_loaded","aw22xxx_fw.bin");
    release_firmware(0);
    goto LAB_00102dfc;
  }
  printk(&DAT_00105d03,"aw22xxx_fw_loaded","aw22xxx_fw.bin",*param_1);
  if (*param_1 < 3) {
    uVar9 = 0;
  }
  else {
    uVar9 = 0;
    iVar5 = 3;
    uVar12 = 2;
    do {
      pbVar1 = (byte *)((long)param_1[1] + uVar12);
      uVar12 = (ulong)iVar5;
      iVar5 = iVar5 + 1;
      uVar9 = uVar9 + *pbVar1 & 0xffff;
    } while (uVar12 < *param_1);
  }
  uVar11 = (uint)*(ushort *)param_1[1];
  if (uVar9 != ((uVar11 & 0xff00) << 8 | uVar11 << 0x18) >> 0x10) {
    printk(&DAT_00105ecf,"aw22xxx_fw_loaded");
    release_firmware(param_1);
    goto LAB_00102dfc;
  }
  printk(&DAT_00105caa,"aw22xxx_fw_loaded");
  puVar6 = (uint *)__kmalloc(*param_1 + 0x10,0xdc0);
  if (puVar6 == (uint *)0x0) {
    release_firmware(param_1);
    puVar7 = &DAT_00105e59;
  }
  else {
    printk(&DAT_001056dc,"aw22xxx_fw_loaded",*(undefined1 *)(param_1[1] + 2));
    local_88 = *(undefined8 *)(param_1[1] + 3);
    uStack_80 = *(undefined8 *)(param_1[1] + 0xb);
    printk(&DAT_00106024,"aw22xxx_fw_loaded",&local_88);
    local_88 = *(undefined8 *)(param_1[1] + 0x13);
    printk(&DAT_00105465,"aw22xxx_fw_loaded",&local_88);
    uVar9 = (*(uint *)(param_1[1] + 0x1b) & 0xff00ff00) >> 8 |
            (*(uint *)(param_1[1] + 0x1b) & 0xff00ff) << 8;
    puVar6[1] = uVar9 >> 0x10 | uVar9 << 0x10;
    printk(&DAT_0010589f,"aw22xxx_fw_loaded");
    puVar6[2] = ((*(ushort *)(param_1[1] + 0x22) & 0xff00) << 8 |
                (uint)*(ushort *)(param_1[1] + 0x22) << 0x18) >> 0x10;
    printk(&DAT_001055a1,"aw22xxx_fw_loaded");
    puVar6[3] = (uint)*(byte *)(param_1[1] + 0x24);
    printk(&DAT_001056f7,"aw22xxx_fw_loaded");
    bVar2 = *(byte *)(param_1[1] + 0x27);
    uVar3 = CONCAT11(*(undefined1 *)(param_1[1] + 0x26),bVar2);
    *puVar6 = (uint)uVar3;
    printk(&DAT_001058ba,"aw22xxx_fw_loaded",(ulong)uVar3);
    memcpy(puVar6 + 4,(void *)(param_1[1] + 0x28),(ulong)uVar3);
    release_firmware(param_1);
    aw22xxx_i2c_write(param_2,1,0x55);
    msleep(2);
    local_8c[0] = 0;
    aw22xxx_i2c_read(param_2,2,local_8c);
    aw22xxx_i2c_write(param_2,2,local_8c[0] | 1);
    msleep(2);
    local_8c[0] = 0;
    aw22xxx_i2c_read(param_2,4,local_8c);
    aw22xxx_i2c_write(param_2,4,local_8c[0] | 1);
    aw22xxx_i2c_write(param_2,0x22,uVar3 + 0xffff >> 8);
    aw22xxx_i2c_write(param_2,0x21,bVar2 - 1);
    aw22xxx_i2c_write(param_2,0x24,7);
    msleep(5);
    aw22xxx_i2c_read(param_2,0x24,local_94);
    if (local_94[0] == '\x05') {
      aw22xxx_i2c_read(param_2,0x25,local_94);
      cVar4 = local_94[0];
      aw22xxx_i2c_read(param_2,0x26,local_94);
      uVar9 = (uint)CONCAT11(local_94[0],cVar4);
      if (uVar9 == puVar6[2]) {
        printk(&DAT_001058d1,"aw22xxx_fw_loaded",uVar9);
        if (*(char *)((long)param_2 + 0x2fa) == '\0') {
          kfree(puVar6);
          aw22xxx_i2c_write(param_2,0x24,0);
          aw22xxx_led_init(param_2);
          *(undefined1 *)((long)param_2 + 0x2fb) = 2;
          goto LAB_00102dfc;
        }
        uVar9 = puVar6[1];
        puVar7 = &DAT_00105c50;
      }
      else {
        printk(&DAT_00105f71,"aw22xxx_fw_loaded",puVar6[2],uVar9);
        uVar9 = puVar6[1];
        puVar7 = &DAT_00105339;
      }
      printk(puVar7,"aw22xxx_fw_loaded",uVar9);
    }
    else {
      printk(&DAT_00105969,"aw22xxx_fw_loaded");
      printk(&DAT_00105de8,"aw22xxx_fw_loaded");
    }
    aw22xxx_i2c_write(param_2,0x24,0);
    local_90[0] = 0;
    aw22xxx_i2c_write(param_2,0xff,0);
    aw22xxx_i2c_write(param_2,1,0x55);
    msleep(2);
    local_8c[0] = 0;
    aw22xxx_i2c_read(param_2,2,local_8c);
    aw22xxx_i2c_write(param_2,2,local_8c[0] | 1);
    msleep(2);
    local_8c[0] = 0;
    aw22xxx_i2c_read(param_2,4,local_8c);
    aw22xxx_i2c_write(param_2,4,local_8c[0] | 1);
    aw22xxx_i2c_write(param_2,0x80,0xec);
    aw22xxx_i2c_write(param_2,0x35,0x29);
    aw22xxx_i2c_write(param_2,0x38,puVar6[3]);
    aw22xxx_i2c_write(param_2,0x22,0);
    aw22xxx_i2c_write(param_2,0x21,0);
    aw22xxx_i2c_write(param_2,0x20,3);
    aw22xxx_i2c_write(param_2,0x30,3);
    aw22xxx_i2c_write(param_2,0x23,0);
    msleep(0x28);
    aw22xxx_i2c_write(param_2,0x30,0);
    aw22xxx_i2c_write(param_2,0x22,0x40);
    aw22xxx_i2c_write(param_2,0x21,0);
    aw22xxx_i2c_write(param_2,0x30,2);
    aw22xxx_i2c_write(param_2,0x23,0);
    msleep(6);
    aw22xxx_i2c_write(param_2,0x30,0);
    aw22xxx_i2c_write(param_2,0x22,0x42);
    aw22xxx_i2c_write(param_2,0x21,0);
    aw22xxx_i2c_write(param_2,0x30,2);
    aw22xxx_i2c_write(param_2,0x23,0);
    msleep(6);
    aw22xxx_i2c_write(param_2,0x30,0);
    aw22xxx_i2c_write(param_2,0x22,0x44);
    aw22xxx_i2c_write(param_2,0x21,0);
    aw22xxx_i2c_write(param_2,0x30,2);
    aw22xxx_i2c_write(param_2,0x23,0);
    msleep(6);
    aw22xxx_i2c_write(param_2,0x30,0);
    aw22xxx_i2c_write(param_2,0x20,0);
    aw22xxx_i2c_write(param_2,0x20,3);
    if (*puVar6 != 0) {
      uVar9 = 0;
      do {
        aw22xxx_i2c_write(param_2,0x22,uVar9 >> 8);
        aw22xxx_i2c_write(param_2,0x21,uVar9);
        aw22xxx_i2c_write(param_2,0x11,1);
        aw22xxx_i2c_write(param_2,0x30,4);
        uVar11 = *puVar6 - uVar9;
        if (0x7f < uVar11) {
          uVar11 = 0x80;
        }
        puVar8 = (undefined1 *)__kmalloc(uVar11 + 1,0xcc0);
        if (puVar8 == (undefined1 *)0x0) {
          printk(&DAT_00105d20,"aw22xxx_i2c_writes");
        }
        else {
          *puVar8 = 0x23;
          memcpy(puVar8 + 1,(void *)((long)puVar6 + (ulong)uVar9 + 0x10),(ulong)uVar11);
          iVar5 = i2c_transfer_buffer_flags(*param_2,puVar8,uVar11 + 1,0);
          if (iVar5 < 0) {
            printk(&DAT_001057f7,"aw22xxx_i2c_writes");
          }
          kfree(puVar8);
        }
        aw22xxx_i2c_write(param_2,0x11,0);
        aw22xxx_i2c_write(param_2,0x30,0);
        uVar9 = uVar11 + uVar9;
      } while (uVar9 < *puVar6);
    }
    aw22xxx_i2c_write(param_2,0x20,0);
    aw22xxx_i2c_write(param_2,1,0x55);
    msleep(2);
    local_8c[0] = 0;
    aw22xxx_i2c_read(param_2,2,local_8c);
    aw22xxx_i2c_write(param_2,2,local_8c[0] | 1);
    msleep(2);
    local_8c[0] = 0;
    aw22xxx_i2c_read(param_2,4,local_8c);
    aw22xxx_i2c_write(param_2,4,local_8c[0] | 1);
    aw22xxx_i2c_write(param_2,0x22,*puVar6 + 0xffff >> 8);
    aw22xxx_i2c_write(param_2,0x21,(byte)*puVar6 - 1);
    aw22xxx_i2c_write(param_2,0x24,7);
    msleep(5);
    aw22xxx_i2c_read(param_2,0x24,local_90);
    uVar9 = (uint)local_90[0];
    if (local_90[0] == 5) {
      aw22xxx_i2c_read(param_2,0x25,local_90);
      bVar2 = local_90[0];
      aw22xxx_i2c_read(param_2,0x26,local_90);
      uVar9 = (uint)CONCAT11(local_90[0],bVar2);
      if (uVar9 == puVar6[2]) {
        puVar7 = &DAT_001058d1;
        goto LAB_00102d88;
      }
      printk(&DAT_0010570e,"aw22xxx_container_update");
      printk(&DAT_0010565e,"aw22xxx_container_update");
      uVar10 = 3;
    }
    else {
      puVar7 = &DAT_00105969;
LAB_00102d88:
      printk(puVar7,"aw22xxx_container_update",uVar9);
      aw22xxx_i2c_write(param_2,0x24,0);
      uVar10 = 2;
    }
    *(undefined1 *)((long)param_2 + 0x2fb) = uVar10;
    kfree(puVar6);
    *(undefined1 *)((long)param_2 + 0x2fa) = 0;
    aw22xxx_led_init(param_2);
    puVar7 = &DAT_00105361;
  }
  printk(puVar7,"aw22xxx_fw_loaded");
LAB_00102dfc:
  if (___stack_chk_guard != local_68) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}

