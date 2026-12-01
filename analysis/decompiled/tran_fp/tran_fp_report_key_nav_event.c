// tran_fp_report_key_nav_event  entry=00108e70

undefined8 tran_fp_report_key_nav_event(undefined8 param_1,uint *param_2)

{
  undefined *puVar1;
  undefined8 *in_x18;
  undefined8 uVar2;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  printk(&DAT_001132d6,"tran_fp_report_key_nav_event",0x53c);
  switch(*param_2) {
  case 0:
    puVar1 = &DAT_00115330;
    uVar2 = 0x541;
    goto LAB_00108fec;
  case 1:
    printk(&DAT_00116e0c,"tran_fp_report_key_nav_event",0x546);
    uVar2 = 0x66;
    break;
  case 2:
    printk(&DAT_00116a8c,"tran_fp_report_key_nav_event",0x54b);
    uVar2 = 0x74;
    break;
  case 3:
    printk(&DAT_00117bd1,"tran_fp_report_key_nav_event",0x550);
    uVar2 = 0x8b;
    break;
  case 4:
    printk(&DAT_0011277d,"tran_fp_report_key_nav_event",0x555);
    uVar2 = 0x9e;
    break;
  case 5:
    printk(&DAT_0011745e,"tran_fp_report_key_nav_event",0x55a);
    uVar2 = 0xd4;
    break;
  case 6:
    puVar1 = &DAT_00113bb9;
    uVar2 = 0x55e;
    goto LAB_00108fec;
  case 7:
    puVar1 = &DAT_00116e2f;
    uVar2 = 0x562;
LAB_00108fec:
    printk(puVar1,"tran_fp_report_key_nav_event",uVar2);
LAB_00108ff0:
    uVar2 = 0xf0;
    break;
  case 8:
    printk(&DAT_00113210,"tran_fp_report_key_nav_event",0x567);
    uVar2 = 0x67;
    break;
  case 9:
    printk(&DAT_001178a4,"tran_fp_report_key_nav_event",0x56c);
    uVar2 = 0x6c;
    break;
  case 10:
    printk(&DAT_001188f4,"tran_fp_report_key_nav_event",0x571);
    uVar2 = 0x69;
    break;
  case 0xb:
    printk(&DAT_00113938,"tran_fp_report_key_nav_event",0x576);
    uVar2 = 0x6a;
    break;
  case 0xc:
    printk(&DAT_00111d7e,"tran_fp_report_key_nav_event",0x57b);
    uVar2 = 0x72;
    break;
  case 0xd:
    printk(&DAT_001123b8,"tran_fp_report_key_nav_event",0x580);
    uVar2 = 0xd8;
    break;
  case 0xe:
    printk(&DAT_00116e59,"tran_fp_report_key_nav_event",0x585);
    uVar2 = 0xd9;
    break;
  case 0xf:
    printk(&DAT_00116e7e,"tran_fp_report_key_nav_event",0x58a);
    uVar2 = 0x73;
    break;
  case 0x10:
    printk(&DAT_00117bf4,"tran_fp_report_key_nav_event",0x58f);
    uVar2 = 0xfe;
    break;
  case 0x11:
    printk(&DAT_00112d98,"tran_fp_report_key_nav_event",0x594);
    uVar2 = 0x1c;
    break;
  case 0x12:
    printk(&DAT_00111da8,"tran_fp_report_key_nav_event",0x599);
    uVar2 = 0x8f;
    break;
  case 0x13:
    printk(&DAT_00115b98,"tran_fp_report_key_nav_event",0x59e);
    uVar2 = 0x68;
    break;
  case 0x14:
    printk(&DAT_001127a0,"tran_fp_report_key_nav_event",0x5a3);
    uVar2 = 0x6d;
    break;
  default:
    printk(&DAT_00117184,"tran_fp_report_key_nav_event",0x5a6);
    goto LAB_00108ff0;
  }
  printk(&DAT_00112dbc,"tran_fp_report_key_nav_event",0x5aa,uVar2,*param_2,param_2[1]);
  if ((*param_2 & 0xfffffffe) != 6) {
    input_event(param_1,1,uVar2,param_2[1] != 0);
    input_event(param_1,0,0,0);
  }
  printk(&DAT_00118d83,"tran_fp_report_key_nav_event",0x5af);
  return 0;
}

