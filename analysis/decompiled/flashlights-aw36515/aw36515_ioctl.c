// aw36515_ioctl  entry=00100e90

/* WARNING: Type propagation algorithm not settling */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined8 aw36515_ioctl(uint param_1,uint *param_2)

{
  uint uVar1;
  int iVar2;
  code *pcVar3;
  uint uVar4;
  int iVar5;
  undefined1 *puVar6;
  undefined8 uVar7;
  long lVar8;
  uint uVar9;
  byte bVar10;
  byte bVar11;
  undefined8 *in_x18;
  long lVar12;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  uVar4 = *param_2;
  if (1 < uVar4) {
    printk(&DAT_00102686,"aw36515_ioctl");
    return 0xffffffea;
  }
  if (-0x7ffbac06 < (int)param_1) {
    switch(param_1) {
    case 0xc00453d7:
      if (_debug_mask != 0) {
        printk(&DAT_001023fe,"aw36515_ioctl",uVar4,param_2[1]);
      }
      aw36515_decouple_mode = param_2[1] & 2;
      aw36515_keepstate_decouple_mode = param_2[1] & 3;
      return 0;
    case 0xc00453d8:
    case 0xc00453d9:
    case 0xc00453da:
    case 0xc00453db:
    case 0xc00453dc:
    case 0xc00453dd:
    case 0xc00453de:
    case 0xc00453df:
    case 0xc00453e0:
    case 0xc00453e2:
    case 0xc00453e3:
    case 0xc00453e4:
    case 0xc00453e5:
    case 0xc00453e7:
    case 0xc00453e8:
    case 0xc00453e9:
    case 0xc00453ea:
    case 0xc00453ec:
    case 0xc00453ed:
    case 0xc00453ee:
    case 0xc00453ef:
      goto code_r0x0010162c;
    case 0xc00453e1:
      if (_debug_mask != 0) {
        printk(&DAT_001024e7,"aw36515_ioctl",uVar4);
      }
      uVar4 = 0x1e;
      break;
    case 0xc00453e6:
      if (_debug_mask != 0) {
        printk(&DAT_00102636,"aw36515_ioctl",uVar4);
      }
      uVar4 = 6;
      break;
    case 0xc00453eb:
      uVar9 = param_2[1] & ((int)param_2[1] >> 0x1f ^ 0xffffffffU);
      uVar1 = uVar9;
      if (0 < (int)uVar9) {
        uVar1 = 1;
      }
      if (0x1c < (int)uVar9) {
        uVar9 = 0x1d;
      }
      if (uVar4 != 0) {
        uVar1 = uVar9;
      }
      param_2[1] = uVar1;
      if (_debug_mask != 0) {
        printk(&DAT_0010281c,"aw36515_ioctl",uVar4);
        uVar1 = param_2[1];
      }
      if (uVar4 == 0) {
        if (1 < (int)uVar1) {
          printk(&DAT_00102439,"aw36515_ioctl");
          return 0xffffffff;
        }
        if (1 < uVar1) goto LAB_00101800;
        puVar6 = &aw36515_current_sub;
      }
      else {
        if (0x1d < uVar1) {
LAB_00101800:
                    /* WARNING: Does not return */
          pcVar3 = (code *)SoftwareBreakpoint(0x5512,0x101804);
          (*pcVar3)();
        }
        puVar6 = &aw36515_current;
      }
      param_2[1] = *(uint *)(puVar6 + (ulong)uVar1 * 4);
      return 0;
    case 0xc00453f0:
      if (_debug_mask != 0) {
        printk(&DAT_00102521,"aw36515_ioctl",uVar4);
      }
      uVar4 = 400;
      break;
    default:
      if (param_1 == 0x800453fb) {
        if (_debug_mask != 0) {
          printk(&DAT_001026f6,"aw36515_ioctl",uVar4);
        }
        lVar8 = aw36515_i2c_client;
        lVar12 = *(long *)(aw36515_i2c_client + 0xb8) + 0x10;
        mutex_lock(lVar12);
        uVar7 = 0xb;
LAB_0010126c:
        uVar4 = i2c_smbus_read_byte_data(lVar8,uVar7);
        mutex_unlock(lVar12);
        param_2[1] = uVar4;
        return 0;
      }
      if (param_1 != 0x15) goto code_r0x0010162c;
      if (_debug_mask != 0) {
        printk(&DAT_001026bc,"aw36515_ioctl",uVar4,param_2[1]);
      }
      iVar5 = aw36515_keepstate_decouple_mode;
      lVar12 = aw36515_i2c_client;
      uVar9 = param_2[1];
      if ((int)uVar9 < 0x1f5) {
        if ((int)uVar9 < 10) {
          uVar9 = 0;
        }
        else {
          iVar5 = uVar9 * 100 + -0x62;
          uVar9 = (uint)((ulong)((long)iVar5 * 0x5397829d) >> 0x26) - (iVar5 >> 0x1f) & 0x7f;
        }
        if (uVar4 == 0) {
          aw36515_level_ch1 = 0xffffffff;
          lVar8 = *(long *)(aw36515_i2c_client + 0xb8) + 0x10;
          mutex_lock(lVar8);
          iVar5 = i2c_smbus_write_byte_data(lVar12,5,uVar9);
          mutex_unlock(lVar8);
          if (-1 < iVar5) goto LAB_00101568;
          uVar7 = 5;
        }
        else {
          if (aw36515_keepstate_decouple_mode == 1) {
            lVar8 = *(long *)(aw36515_i2c_client + 0xb8) + 0x10;
            mutex_lock(lVar8);
            uVar4 = i2c_smbus_read_byte_data(lVar12,5);
            mutex_unlock(lVar8);
            lVar8 = aw36515_i2c_client;
            lVar12 = *(long *)(aw36515_i2c_client + 0xb8) + 0x10;
            mutex_lock(lVar12);
            iVar5 = i2c_smbus_write_byte_data(lVar8,5,uVar4 & 0x7f);
            mutex_unlock(lVar12);
            if (iVar5 < 0) {
              printk(&DAT_0010297e,"aw36515_write_reg",5);
            }
          }
          lVar8 = aw36515_i2c_client;
          aw36515_level_ch2 = 0xffffffff;
          lVar12 = *(long *)(aw36515_i2c_client + 0xb8) + 0x10;
          mutex_lock(lVar12);
          iVar5 = i2c_smbus_write_byte_data(lVar8,6,uVar9);
          mutex_unlock(lVar12);
          if (-1 < iVar5) goto LAB_00101568;
          uVar7 = 6;
        }
      }
      else {
        iVar2 = uVar9 * 100 + -0x187;
        uVar9 = (uint)((ulong)((long)iVar2 * 0x29d96b91) >> 0x27) - (iVar2 >> 0x1f) & 0x7f;
        if (uVar4 == 0) {
          aw36515_level_ch1 = 1;
          lVar8 = *(long *)(aw36515_i2c_client + 0xb8) + 0x10;
          mutex_lock(lVar8);
          iVar5 = i2c_smbus_write_byte_data(lVar12,3,uVar9);
          mutex_unlock(lVar8);
          if (iVar5 < 0) {
            printk(&DAT_0010297e,"aw36515_write_reg",3);
          }
          lVar8 = aw36515_i2c_client;
          lVar12 = *(long *)(aw36515_i2c_client + 0xb8) + 0x10;
          mutex_lock(lVar12);
          iVar5 = i2c_smbus_write_byte_data(lVar8,4,0);
          mutex_unlock(lVar12);
        }
        else {
          lVar8 = *(long *)(aw36515_i2c_client + 0xb8) + 0x10;
          mutex_lock(lVar8);
          if (iVar5 == 1) {
            uVar4 = i2c_smbus_read_byte_data();
            mutex_unlock(lVar8);
            lVar8 = aw36515_i2c_client;
            lVar12 = *(long *)(aw36515_i2c_client + 0xb8) + 0x10;
            mutex_lock(lVar12);
            iVar5 = i2c_smbus_write_byte_data(lVar8,3,uVar4 & 0x7f);
            mutex_unlock(lVar12);
          }
          else {
            iVar5 = i2c_smbus_write_byte_data(lVar12,3,0);
            mutex_unlock(lVar8);
          }
          if (iVar5 < 0) {
            printk(&DAT_0010297e,"aw36515_write_reg",3);
          }
          lVar8 = aw36515_i2c_client;
          aw36515_level_ch2 = 7;
          lVar12 = *(long *)(aw36515_i2c_client + 0xb8) + 0x10;
          mutex_lock(lVar12);
          iVar5 = i2c_smbus_write_byte_data(lVar8,4,uVar9);
          mutex_unlock(lVar12);
        }
        if (-1 < iVar5) goto LAB_00101568;
        uVar7 = 4;
      }
      printk(&DAT_0010297e,"aw36515_write_reg",uVar7);
LAB_00101568:
      __const_udelay(0xc49c08);
      return 0;
    }
    param_2[1] = uVar4;
    return 0;
  }
  if ((int)param_1 < -0x7ffbac8d) {
    if (param_1 == 0x80045364) {
      if (_debug_mask != 0) {
        printk(&DAT_00102ad1,"aw36515_ioctl",uVar4,param_2[1]);
      }
      *(uint *)((long)&aw36515_timeout_ms + (ulong)uVar4 * 4) = param_2[1];
      return 0;
    }
    if (param_1 == 0x8004536e) {
      if (_debug_mask != 0) {
        printk(&DAT_001025c0,"aw36515_ioctl",uVar4,param_2[1]);
      }
      aw36515_set_level(uVar4,param_2[1]);
      return 0;
    }
code_r0x0010162c:
    printk(&DAT_00102374,"aw36515_ioctl",uVar4,param_1 & 0xff,param_2[1]);
    return 0xffffffe7;
  }
  if (param_1 != 0x80045373) {
    if (param_1 == 0x800453fa) {
      if (_debug_mask != 0) {
        printk(&DAT_00102da5,"aw36515_ioctl",uVar4);
      }
      lVar8 = aw36515_i2c_client;
      lVar12 = *(long *)(aw36515_i2c_client + 0xb8) + 0x10;
      mutex_lock(lVar12);
      uVar7 = 10;
      goto LAB_0010126c;
    }
    goto code_r0x0010162c;
  }
  if (_debug_mask != 0) {
    printk(&DAT_001024af,"aw36515_ioctl",uVar4,param_2[1]);
  }
  if (aw36515_decouple_mode != 0) {
    *(undefined4 *)((long)&aw36515_timeout_ms + (ulong)(uVar4 == 0) * 4) = 0;
  }
  lVar12 = aw36515_i2c_client;
  if (param_2[1] == 1) {
    uVar9 = *(uint *)((long)&aw36515_timeout_ms + (ulong)uVar4 * 4);
    if (uVar9 != 0) {
      puVar6 = &aw36515_timer_ch1;
      if (uVar4 != 0) {
        puVar6 = &aw36515_timer_ch2;
      }
      hrtimer_start_range_ns
                (puVar6,(ulong)((uVar9 % 1000) * 1000000) + ((ulong)uVar9 / 1000) * 1000000000,0,1);
    }
    aw36515_enable(uVar4);
    return 0;
  }
  if (uVar4 == 1) {
    bVar10 = 0xf1;
    if ((aw36515_reg_enable & 1) != 0) {
      bVar10 = 0xfd;
    }
    lVar8 = *(long *)(aw36515_i2c_client + 0xb8);
    bVar11 = 9;
  }
  else {
    if (uVar4 != 0) {
      printk(&DAT_00102a78,"aw36515_disable");
      goto joined_r0x00101370;
    }
    bVar10 = 0xf2;
    if ((aw36515_reg_enable & 2) != 0) {
      bVar10 = 0xfe;
    }
    lVar8 = *(long *)(aw36515_i2c_client + 0xb8);
    bVar11 = 10;
  }
  aw36515_reg_enable = bVar10 & aw36515_reg_enable;
  bVar11 = aw36515_reg_enable & bVar11;
  mutex_lock(lVar8 + 0x10);
  iVar5 = i2c_smbus_write_byte_data(lVar12,1,bVar11);
  mutex_unlock(lVar8 + 0x10);
  if (iVar5 < 0) {
    printk(&DAT_0010297e,"aw36515_write_reg",1);
  }
  aw36515_decouple_mode = 0;
  aw36515_level_ch1 = 0xffffffff;
  aw36515_keepstate_decouple_mode = 0;
joined_r0x00101370:
  if (uVar4 == 0) {
    puVar6 = &aw36515_timer_ch1;
  }
  else {
    puVar6 = &aw36515_timer_ch2;
  }
  hrtimer_cancel(puVar6);
  return 0;
}

