// gesture_init  entry=001019a8

void gesture_init(long param_1)

{
  int iVar1;
  long lVar2;
  char *pcVar3;
  undefined8 uVar4;
  undefined8 *in_x18;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  printk("[tran_touch]++++++++++%s: In(%d)++++++++++\n","gesture_init",0x1bb);
  __mutex_init(&gesture_data_mutex,"&gesture_data_mutex",&gesture_init___key);
  memset(&gesture_data,0,0x15d);
  *(code **)(*(long *)(param_1 + 0x278) + 0x10) = GestureIdTranslate_cfi_jt;
  **(undefined8 **)(param_1 + 0x278) = SetDozeStatus_cfi_jt;
  *(code **)(*(long *)(param_1 + 0x278) + 8) = gesture_switch_status_cfi_jt;
  lVar2 = proc_create("gesture_function",0x1b6,0,&gesture_node_ops);
  if (lVar2 == 0) {
    pcVar3 = "\x013[tran_touch-ERROR]%s %d:[GESTURE]Couldn\'t create proc entry[GESTURE_NODE]!\n";
    uVar4 = 0x1ca;
  }
  else {
    lVar2 = proc_create("gesture_state",0x1b6,0,&gesture_state_ops);
    if (lVar2 == 0) {
      pcVar3 = "\x013[tran_touch-ERROR]%s %d:[GESTURE]Couldn\'t create proc entry[gesture_state]!\n"
      ;
      uVar4 = 0x1d0;
    }
    else {
      iVar1 = sysfs_create_group(*(long *)(param_1 + 0xd0) + 0x10,&gesture_attribute_group);
      if (iVar1 != 0) {
        printk(&DAT_0010802a,"gesture_init",0x1d7);
        sysfs_remove_group(*(long *)(param_1 + 0xd0) + 0x10,&gesture_attribute_group);
        return;
      }
      printk("[tran_touch-INFO]%s %d:sysfs_create_group() gesture succeeded!!\n","gesture_init",
             0x1db);
      pcVar3 = "[tran_touch]----------%s: Exit(%d)----------\n";
      uVar4 = 0x1de;
    }
  }
  printk(pcVar3,"gesture_init",uVar4);
  return;
}

