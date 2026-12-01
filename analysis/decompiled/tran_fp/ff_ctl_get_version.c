// ff_ctl_get_version  entry=0010e498

undefined1 * ff_ctl_get_version(void)

{
  size_t sVar1;
  undefined8 *in_x18;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  ff_ctl_get_version_version = 0;
  sVar1 = strlen(&ff_ctl_get_version_version);
  *(undefined4 *)(&ff_ctl_get_version_version + sVar1) = 0x312e3276;
  *(undefined4 *)(&DAT_00110c5b + sVar1) = 0x312e31;
  sVar1 = strlen(&ff_ctl_get_version_version);
  *(undefined8 *)(&ff_ctl_get_version_version + sVar1) = s__20240910_00113346._0_8_;
  *(undefined2 *)(&DAT_00110c60 + sVar1) = 0x30;
  printk(&DAT_00115895,"ff_ctl_get_version",0x159,&ff_ctl_get_version_version);
  return &ff_ctl_get_version_version;
}

