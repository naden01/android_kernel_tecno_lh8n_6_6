// sunwave_chip_info_show  entry=0010b668

long sunwave_chip_info_show(undefined8 param_1,undefined8 param_2,char *param_3)

{
  int iVar1;
  undefined8 *in_x18;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  iVar1 = sprintf(param_3,
                  "chip   : %s %s\nid     : 0x0 lib:%s\nvendor : fw:%s\nmore   : fingerprint\n",
                  &DAT_00110b98,&DAT_00110a98,&DAT_00110b18,&DAT_00110b78);
  return (long)iVar1;
}

