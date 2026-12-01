// aw22xxx_fw_work_routine  entry=00102148

void aw22xxx_fw_work_routine(long param_1)

{
  undefined8 *in_x18;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  printk(&DAT_00105385,"aw22xxx_fw_work_routine");
  printk(&DAT_00105385,"aw22xxx_fw_update");
  *(undefined1 *)(param_1 + 0xe3) = 1;
  request_firmware_nowait
            (&__this_module,1,"aw22xxx_fw.bin",*(undefined8 *)(param_1 + -0x210),0xcc0,
             param_1 + -0x218,aw22xxx_fw_loaded_cfi_jt);
  return;
}

