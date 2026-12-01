// cdfinger_report_key_legacy  entry=0010c404

undefined8 cdfinger_report_key_legacy(long param_1,char param_2)

{
  undefined8 *in_x18;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  input_event(*(undefined8 *)(param_1 + 0x138),1,0xfe,param_2 != '\0');
  input_event(*(undefined8 *)(param_1 + 0x138),0,0,0);
  return 0;
}

