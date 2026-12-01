// tiktap_compat_ioctl  entry=00114540

long tiktap_compat_ioctl(void)

{
  int iVar1;
  undefined8 *in_x18;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  iVar1 = tiktap_unlocked_ioctl();
  return (long)iVar1;
}

