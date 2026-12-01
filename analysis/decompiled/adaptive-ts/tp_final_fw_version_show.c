// tp_final_fw_version_show  entry=001053c0

long tp_final_fw_version_show(undefined8 param_1,undefined8 param_2,char *param_3)

{
  int iVar1;
  undefined8 *in_x18;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  printk("[tran_touch-INFO]%s %d:tp_final_fw_version = %s\n","tp_final_fw_version_show",0x59,
         &final_ctp_firmware_version);
  iVar1 = sprintf(param_3,"%s\n",&final_ctp_firmware_version);
  return (long)iVar1;
}

