// store_tran_led_cmd  entry=00102fd4

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

ulong store_tran_led_cmd(long param_1,undefined8 param_2,char *param_3,ulong param_4)

{
  int iVar1;
  undefined8 uVar2;
  char *pcVar3;
  char *pcVar4;
  ulong uVar5;
  undefined2 uVar6;
  undefined8 *in_x18;
  long lVar7;
  undefined8 unaff_x30;
  undefined8 local_60;
  undefined8 local_58;
  undefined8 local_50;
  undefined8 local_48;
  undefined8 uStack_40;
  long local_38;
  
  *in_x18 = unaff_x30;
  local_38 = ___stack_chk_guard;
  lVar7 = *(long *)(param_1 + 0x98);
  local_48 = 0;
  uStack_40 = 0;
  local_58 = 0;
  local_50 = 0;
  local_60 = 0;
  if (param_4 == 0) goto LAB_00103064;
  local_58 = 0;
  local_60 = 0;
  if (0x27 < param_4) {
    param_4 = 0xffffffffffffffea;
    goto LAB_00103064;
  }
  iVar1 = sscanf(param_3,"%x %x %x %x %x %x",(uint *)&local_60,(uint *)((ulong)&local_60 | 4),
                 (uint *)&local_58,(uint *)((long)&local_58 + 4),(uint *)&local_50,
                 (uint *)((long)&local_50 + 4));
  if (iVar1 != 6) goto LAB_00103064;
  _dev_err(*(undefined8 *)(lVar7 + 8),"%s 0x%02x 0x%02x 0x%02x 0x%02x 0x%02x 0x%02x\n",
           "store_tran_led_cmd",local_60 & 0xffffffff,local_60._4_4_,local_58 & 0xffffffff,
           local_58._4_4_,local_50 & 0xffffffff,local_50._4_4_);
  uVar5 = local_58;
  if ((uint)local_60 != 0) {
    uVar2 = *(undefined8 *)(lVar7 + 8);
    pcVar3 = "%s(no para) %d\n";
    pcVar4 = "store_tran_led_cmd";
    uVar5 = 0x749;
    goto LAB_00103478;
  }
  switch(local_60._4_4_) {
  case 0:
    _dev_err(*(undefined8 *)(lVar7 + 8),"%s: soft_show_en = 1\n","store_tran_led_cmd");
    *(undefined4 *)(lVar7 + 0x32c) = 1;
    if ((*(int *)(lVar7 + 0x32c) != 0) && (*(int *)(lVar7 + 0x330) == 0)) {
      _dev_err(*(undefined8 *)(lVar7 + 8),"%s:start\n","aw22xxx_led_lamp_init_show");
      *(undefined2 *)(lVar7 + 0x306) = 0x108;
      queue_work_on(0x20,_system_wq,lVar7 + 0x248);
    }
    goto LAB_00103064;
  case 1:
    if (*(int *)(lVar7 + 0x32c) != 0) {
      *(undefined4 *)(lVar7 + 0x330) = 0;
      *(undefined2 *)(lVar7 + 0x306) = 0x10a;
      queue_work_on(0x20,_system_wq,lVar7 + 0x248);
      msleep(0x14);
      _dev_err(*(undefined8 *)(lVar7 + 8),"%s: done\n","aw22xxx_led_close");
    }
    *(undefined4 *)(lVar7 + 0x32c) = 0;
    goto LAB_00103064;
  case 2:
    if ((uint)local_58 == 2) {
      if (*(int *)(lVar7 + 0x32c) == 0) goto LAB_00103064;
      if (*(int *)(lVar7 + 0x330) == 0) {
        msleep(0x14);
      }
      _dev_err(*(undefined8 *)(lVar7 + 8),"%s: effect = %d start\n","aw22xxx_led_show",0x10);
      uVar6 = 0x110;
    }
    else if ((uint)local_58 == 1) {
      if (*(int *)(lVar7 + 0x32c) == 0) goto LAB_00103064;
      if (*(int *)(lVar7 + 0x330) == 0) {
        msleep(0x14);
      }
      _dev_err(*(undefined8 *)(lVar7 + 8),"%s: effect = %d start\n","aw22xxx_led_show",0x11);
      uVar6 = 0x111;
    }
    else {
      if ((uint)local_58 != 0) {
        _dev_err(*(undefined8 *)(lVar7 + 8),"%s: status is not found\n",
                 "aw22xxx_led_effects_charging");
        goto LAB_00103064;
      }
      if (*(int *)(lVar7 + 0x32c) == 0) goto LAB_00103064;
      if (*(int *)(lVar7 + 0x330) == 0) {
        msleep(0x14);
      }
      _dev_err(*(undefined8 *)(lVar7 + 8),"%s: effect = %d start\n","aw22xxx_led_show",1);
      uVar6 = 0x101;
    }
    break;
  case 3:
    if ((uint)local_58 == 1) {
      if (*(int *)(lVar7 + 0x32c) == 0) goto LAB_00103064;
      if (*(int *)(lVar7 + 0x330) == 0) {
        msleep(0x14);
      }
      _dev_err(*(undefined8 *)(lVar7 + 8),"%s: effect = %d start\n","aw22xxx_led_show",7);
      uVar6 = 0x107;
    }
    else {
      if ((uint)local_58 != 0) {
        _dev_err(*(undefined8 *)(lVar7 + 8),"%s: status is not found\n",
                 "aw22xxx_led_effects_poweron");
        goto LAB_00103064;
      }
      if (*(int *)(lVar7 + 0x32c) == 0) goto LAB_00103064;
      if (*(int *)(lVar7 + 0x330) == 0) {
        msleep(0x14);
      }
      _dev_err(*(undefined8 *)(lVar7 + 8),"%s: effect = %d start\n","aw22xxx_led_show",6);
      uVar6 = 0x106;
    }
    break;
  case 4:
    if (*(int *)(lVar7 + 0x32c) == 0) goto LAB_00103064;
    if (*(int *)(lVar7 + 0x330) == 0) {
      msleep(0x14);
    }
    _dev_err(*(undefined8 *)(lVar7 + 8),"%s: effect = %d start\n","aw22xxx_led_show",4);
    uVar6 = 0x104;
    break;
  case 5:
    if ((uint)local_58 == 1) {
      switch(local_58._4_4_) {
      case 0:
        if (*(int *)(lVar7 + 0x32c) == 0) goto LAB_00103064;
        if (*(int *)(lVar7 + 0x330) == 0) {
          msleep(0x14);
        }
        _dev_err(*(undefined8 *)(lVar7 + 8),"%s: effect = %d start\n","aw22xxx_led_show",3);
        uVar6 = 0x103;
        break;
      case 1:
        if (*(int *)(lVar7 + 0x32c) == 0) goto LAB_00103064;
        if (*(int *)(lVar7 + 0x330) == 0) {
          msleep(0x14);
        }
        _dev_err(*(undefined8 *)(lVar7 + 8),"%s: effect = %d start\n","aw22xxx_led_show",0x17);
        uVar6 = 0x117;
        break;
      case 2:
        if (*(int *)(lVar7 + 0x32c) == 0) goto LAB_00103064;
        if (*(int *)(lVar7 + 0x330) == 0) {
          msleep(0x14);
        }
        _dev_err(*(undefined8 *)(lVar7 + 8),"%s: effect = %d start\n","aw22xxx_led_show",0x18);
        uVar6 = 0x118;
        break;
      case 3:
        if (*(int *)(lVar7 + 0x32c) == 0) goto LAB_00103064;
        if (*(int *)(lVar7 + 0x330) == 0) {
          msleep(0x14);
        }
        _dev_err(*(undefined8 *)(lVar7 + 8),"%s: effect = %d start\n","aw22xxx_led_show",0x19);
        uVar6 = 0x119;
        break;
      case 4:
        if (*(int *)(lVar7 + 0x32c) == 0) goto LAB_00103064;
        if (*(int *)(lVar7 + 0x330) == 0) {
          msleep(0x14);
        }
        _dev_err(*(undefined8 *)(lVar7 + 8),"%s: effect = %d start\n","aw22xxx_led_show",0x1a);
        uVar6 = 0x11a;
        break;
      default:
        uVar2 = *(undefined8 *)(lVar7 + 8);
        pcVar3 = "%s: color is not found\n";
        goto LAB_00103cb4;
      }
    }
    else {
      if ((uint)local_58 != 0) {
        uVar2 = *(undefined8 *)(lVar7 + 8);
        pcVar3 = "%s: status is not found\n";
LAB_00103cb4:
        _dev_err(uVar2,pcVar3,"aw22xxx_led_effects_notify");
        goto LAB_00103064;
      }
      if (*(int *)(lVar7 + 0x32c) == 0) goto LAB_00103064;
      if (*(int *)(lVar7 + 0x330) == 0) {
        msleep(0x14);
      }
      _dev_err(*(undefined8 *)(lVar7 + 8),"%s: effect = %d start\n","aw22xxx_led_show",2);
      uVar6 = 0x102;
    }
    break;
  default:
    uVar2 = *(undefined8 *)(lVar7 + 8);
    pcVar3 = "%s(no para) %d\n";
    pcVar4 = "store_tran_led_cmd";
    uVar5 = 0x744;
    goto LAB_00103478;
  case 9:
    if (*(int *)(lVar7 + 0x32c) == 0) goto LAB_00103064;
    if (*(int *)(lVar7 + 0x330) == 0) {
      msleep(0x14);
    }
    _dev_err(*(undefined8 *)(lVar7 + 8),"%s: effect = %d start\n","aw22xxx_led_show",0xf);
    uVar6 = 0x10f;
    break;
  case 0x20:
    switch(local_58 & 0xffffffff) {
    case 0:
      if (*(int *)(lVar7 + 0x32c) == 0) goto LAB_00103064;
      if (*(int *)(lVar7 + 0x330) == 0) {
        msleep(0x14);
      }
      _dev_err(*(undefined8 *)(lVar7 + 8),"%s: effect = %d start\n","aw22xxx_led_show",0x13);
      uVar6 = 0x113;
      break;
    case 1:
      if (*(int *)(lVar7 + 0x32c) == 0) goto LAB_00103064;
      if (*(int *)(lVar7 + 0x330) == 0) {
        msleep(0x14);
      }
      _dev_err(*(undefined8 *)(lVar7 + 8),"%s: effect = %d start\n","aw22xxx_led_show",0x12);
      uVar6 = 0x112;
      break;
    case 2:
      if (*(int *)(lVar7 + 0x32c) == 0) goto LAB_00103064;
      if (*(int *)(lVar7 + 0x330) == 0) {
        msleep(0x14);
      }
      _dev_err(*(undefined8 *)(lVar7 + 8),"%s: effect = %d start\n","aw22xxx_led_show",0x1c);
      uVar6 = 0x11c;
      break;
    case 3:
      if (*(int *)(lVar7 + 0x32c) == 0) goto LAB_00103064;
      if (*(int *)(lVar7 + 0x330) == 0) {
        msleep(0x14);
      }
      _dev_err(*(undefined8 *)(lVar7 + 8),"%s: effect = %d start\n","aw22xxx_led_show",0x1d);
      uVar6 = 0x11d;
      break;
    default:
      _dev_err(*(undefined8 *)(lVar7 + 8),"%s: status is not found\n",
               "aw22xxx_led_effects_music_mode");
      goto LAB_00103064;
    }
    break;
  case 0x21:
    uVar2 = *(undefined8 *)(lVar7 + 8);
    if ((uint)local_58 < 0x40) {
      _dev_err(uVar2,"%s gain:%d\n","aw22xxx_audio_led_effects",local_58 & 0xffffffff);
      mutex_lock(lVar7 + 0x2c0);
      aw22xxx_i2c_write(lVar7,0xff,0);
      aw22xxx_i2c_write(lVar7,0xc,1);
      aw22xxx_i2c_write(lVar7,5,0xe1);
      aw22xxx_i2c_write(lVar7,6,0x3f);
      aw22xxx_i2c_write(lVar7,4,7);
      aw22xxx_i2c_write(lVar7,5,0xe2);
      aw22xxx_i2c_write(lVar7,6,0);
      aw22xxx_i2c_write(lVar7,4,7);
      aw22xxx_i2c_write(lVar7,5,0xe0);
      aw22xxx_i2c_write(lVar7,6,uVar5 & 0xffffffff);
      aw22xxx_i2c_write(lVar7,4,7);
      mutex_unlock(lVar7 + 0x2c0);
      goto LAB_00103064;
    }
    pcVar3 = "%s The gain is out of range(0x00~0x3f):gain:%d\n";
    pcVar4 = "aw22xxx_audio_led_effects";
    uVar5 = local_58 & 0xffffffff;
LAB_00103478:
    _dev_err(uVar2,pcVar3,pcVar4,uVar5);
    goto LAB_00103064;
  case 0x30:
    if ((uint)local_58 == 1) {
      if (*(int *)(lVar7 + 0x32c) == 0) goto LAB_00103064;
      if (*(int *)(lVar7 + 0x330) == 0) {
        msleep(0x14);
      }
      _dev_err(*(undefined8 *)(lVar7 + 8),"%s: effect = %d start\n","aw22xxx_led_show",0x1b);
      uVar6 = 0x11b;
    }
    else {
      if ((uint)local_58 != 0) {
        _dev_err(*(undefined8 *)(lVar7 + 8),"%s: status is not found\n",
                 "aw22xxx_led_effects_game_space");
        goto LAB_00103064;
      }
      if (*(int *)(lVar7 + 0x32c) == 0) goto LAB_00103064;
      if (*(int *)(lVar7 + 0x330) == 0) {
        msleep(0x14);
      }
      _dev_err(*(undefined8 *)(lVar7 + 8),"%s: effect = %d start\n","aw22xxx_led_show",5);
      uVar6 = 0x105;
    }
    break;
  case 0x31:
    if ((uint)local_58 == 2) {
      if (*(int *)(lVar7 + 0x32c) == 0) goto LAB_00103064;
      if (*(int *)(lVar7 + 0x330) == 0) {
        msleep(0x14);
      }
      _dev_err(*(undefined8 *)(lVar7 + 8),"%s: effect = %d start\n","aw22xxx_led_show",0x16);
      uVar6 = 0x116;
    }
    else if ((uint)local_58 == 1) {
      if (*(int *)(lVar7 + 0x32c) == 0) goto LAB_00103064;
      if (*(int *)(lVar7 + 0x330) == 0) {
        msleep(0x14);
      }
      _dev_err(*(undefined8 *)(lVar7 + 8),"%s: effect = %d start\n","aw22xxx_led_show",0x15);
      uVar6 = 0x115;
    }
    else {
      if ((uint)local_58 != 0) {
        _dev_err(*(undefined8 *)(lVar7 + 8),"%s: status is not found\n",
                 "aw22xxx_led_effects_game_PUBG");
        goto LAB_00103064;
      }
      if (*(int *)(lVar7 + 0x32c) == 0) goto LAB_00103064;
      if (*(int *)(lVar7 + 0x330) == 0) {
        msleep(0x14);
      }
      _dev_err(*(undefined8 *)(lVar7 + 8),"%s: effect = %d start\n","aw22xxx_led_show",0x14);
      uVar6 = 0x114;
    }
    break;
  case 0x32:
    switch(local_58 & 0xffffffff) {
    case 0:
      if (*(int *)(lVar7 + 0x32c) == 0) goto LAB_00103064;
      if (*(int *)(lVar7 + 0x330) == 0) {
        msleep(0x14);
      }
      _dev_err(*(undefined8 *)(lVar7 + 8),"%s: effect = %d start\n","aw22xxx_led_show",0x1e);
      uVar6 = 0x11e;
      break;
    case 1:
      if (*(int *)(lVar7 + 0x32c) == 0) goto LAB_00103064;
      if (*(int *)(lVar7 + 0x330) == 0) {
        msleep(0x14);
      }
      _dev_err(*(undefined8 *)(lVar7 + 8),"%s: effect = %d start\n","aw22xxx_led_show",0x1f);
      uVar6 = 0x11f;
      break;
    case 2:
      if (*(int *)(lVar7 + 0x32c) == 0) goto LAB_00103064;
      if (*(int *)(lVar7 + 0x330) == 0) {
        msleep(0x14);
      }
      _dev_err(*(undefined8 *)(lVar7 + 8),"%s: effect = %d start\n","aw22xxx_led_show",0x20);
      uVar6 = 0x120;
      break;
    case 3:
      if (*(int *)(lVar7 + 0x32c) == 0) goto LAB_00103064;
      if (*(int *)(lVar7 + 0x330) == 0) {
        msleep(0x14);
      }
      _dev_err(*(undefined8 *)(lVar7 + 8),"%s: effect = %d start\n","aw22xxx_led_show",0x21);
      uVar6 = 0x121;
      break;
    case 4:
      if (*(int *)(lVar7 + 0x32c) == 0) goto LAB_00103064;
      if (*(int *)(lVar7 + 0x330) == 0) {
        msleep(0x14);
      }
      _dev_err(*(undefined8 *)(lVar7 + 8),"%s: effect = %d start\n","aw22xxx_led_show",0x22);
      uVar6 = 0x122;
      break;
    case 5:
      if (*(int *)(lVar7 + 0x32c) == 0) goto LAB_00103064;
      if (*(int *)(lVar7 + 0x330) == 0) {
        msleep(0x14);
      }
      _dev_err(*(undefined8 *)(lVar7 + 8),"%s: effect = %d start\n","aw22xxx_led_show",0x23);
      uVar6 = 0x123;
      break;
    case 6:
      if (*(int *)(lVar7 + 0x32c) == 0) goto LAB_00103064;
      if (*(int *)(lVar7 + 0x330) == 0) {
        msleep(0x14);
      }
      _dev_err(*(undefined8 *)(lVar7 + 8),"%s: effect = %d start\n","aw22xxx_led_show",0x24);
      uVar6 = 0x124;
      break;
    default:
      _dev_err(*(undefined8 *)(lVar7 + 8),"%s: status is not found\n",
               "aw22xxx_led_effects_game_MLBB");
      goto LAB_00103064;
    }
  }
  *(undefined2 *)(lVar7 + 0x306) = uVar6;
  queue_work_on(0x20,_system_wq,lVar7 + 0x248);
  _dev_err(*(undefined8 *)(lVar7 + 8),"%s: done\n","aw22xxx_led_show");
LAB_00103064:
  if (___stack_chk_guard != local_38) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return param_4;
}

