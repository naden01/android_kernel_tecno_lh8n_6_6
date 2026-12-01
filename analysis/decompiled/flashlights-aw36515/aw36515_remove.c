// aw36515_remove  entry=00100a70

undefined8 aw36515_remove(long param_1)

{
  undefined8 *in_x18;
  int *piVar1;
  long lVar2;
  long lVar3;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  piVar1 = *(int **)(param_1 + 0xa0);
  i2c_del_driver(&aw36515_i2c_driver);
  if ((piVar1 == (int *)0x0) || (*piVar1 == 0)) {
    flashlight_dev_unregister("flashlights-aw36515");
  }
  else if (0 < *piVar1) {
    lVar2 = 0;
    lVar3 = 0;
    do {
      flashlight_dev_unregister_by_device_id(*(long *)(piVar1 + 2) + lVar2);
      lVar3 = lVar3 + 1;
      lVar2 = lVar2 + 0x34;
    } while (lVar3 < *piVar1);
  }
  flush_work(&aw36515_work_ch1);
  flush_work(&aw36515_work_ch2);
  return 0;
}

