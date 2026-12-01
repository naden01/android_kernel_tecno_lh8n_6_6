// tp_final_fw_version_store  entry=00105428

undefined8
tp_final_fw_version_store(undefined8 param_1,undefined8 param_2,char *param_3,undefined8 param_4)

{
  undefined8 *in_x18;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  printk("[tran_touch-INFO]%s %d:tp_final_fw_version_store\n","tp_final_fw_version_store",0x5f);
  strncpy(&final_ctp_firmware_version,param_3,0xf);
  return param_4;
}

