// aw862xx_set_wav_seq  entry=001081cc

void aw862xx_set_wav_seq(long param_1,char param_2,char param_3)

{
  int iVar1;
  char *pcVar2;
  undefined8 *in_x18;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  pcVar2 = (char *)__kmalloc(2,0xcc0);
  *pcVar2 = param_2 + '\n';
  pcVar2[1] = param_3;
  iVar1 = i2c_transfer_buffer_flags(*(undefined8 *)(param_1 + 0x370),pcVar2,2,0);
  if (iVar1 < 0) {
    printk(&DAT_00118375,"haptic_nv",0x81,"haptic_nv_i2c_writes",param_2 + '\n');
  }
  kfree(pcVar2);
  return;
}

