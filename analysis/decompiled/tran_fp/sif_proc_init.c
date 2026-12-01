// sif_proc_init  entry=0010f0b0

undefined8 sif_proc_init(long param_1)

{
  if (param_1 != 0) {
    *(undefined8 *)(param_1 + 0x3f8) = 0;
  }
  return 0;
}

