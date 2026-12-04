# DT overlay RE summary: lh8n_overlay_000_0000000000000000.dts

81 fragments decompiled from the stock `dtbo.img`.

## 6.6 port delta (December 4, 2026)

The inventory below describes the original 81 stock fragments. The maintained
`device-modules/arch/arm64/boot/dts/mediatek/lh8n_overlay.dts` now has **82**:
`fragment@0` through `fragment@80`, plus the port's `fragment@81`.

- The source adds `/plugin/` so new local label references receive relocation
  fixups alongside the existing literal fixup nodes.
- `fragment@20` and `fragment@21` label `fs15xx_pa@34` and `fs15xx_pa@35` as
  `fs15xx_pa_34` and `fs15xx_pa_35`, with `#sound-dai-cells = <0>` on each.
- `fragment@81` targets base phandle `0x1e4` (the current `sound` node) and sets
  `mediatek,speaker-codec/sound-dai` to both codec labels. Recheck this target if
  replacing the reconstructed base DTB. Local compile/application checks
  confirmed that both references resolve to the intended merged codec nodes.
- Fingerprint uses the SPI `fingerprint@0` node's `tran_fp_*` pinctrl names and
  `vmch-supply`; the separate `/odm/fingerprint` node is not the SPI pinctrl owner.
- The board keeps XO-EXT `xo-id = <0x06>`: the MT6359P driver's zero-based
  table maps `[6]` to `EXTBUF7`/`XO_EXT_VOTE` and has no index `[7]`.

See [port details](PORT_DETAILS.md#peripheral-audit-fixes-december-4-2026) for the
corresponding driver changes and [status](STATUS.md) for CI and runtime limits.

## fragment@0


## fragment@1


## fragment@2


## fragment@3


## fragment@4

- nodes: `pd-data`

## fragment@5

- nodes: `lcd_bias_enp1_gpio`, `pins_cmd_dat`, `lcd_bias_enp0_gpio`, `lcd_bias_enn1_gpio`, `lcd_bias_enn0_gpio`, `lcm_rst_out1_gpio`, `lcm_rst_out0_gpio`, `lcm_dsi_te`, `6382_rst_out1_gpio`, `6382_rst_out0_gpio`, `lcmcamextldodefault`, `lcm_cam_extldo_en_high`, `lcm_cam_extldo_en_low`
- key properties: `phandle`

## fragment@6

- compatibles: `mediatek,pwm-leds`
- nodes: `backlight`
- key properties: `pwm-names`

## fragment@7

- compatibles: `regulator-fixed`
- nodes: `LDO4EN`
- key properties: `gpio`, `phandle`, `regulator-max-microvolt`, `regulator-min-microvolt`, `regulator-name`

## fragment@8

- compatibles: `tran,et5904`
- nodes: `et5904@28`, `regulators`, `ET5904LDO16`, `ET5904LDO26`, `ET5904LDO36`, `ET5904LDO46`
- key properties: `phandle`, `reg`, `regulator-max-microvolt`, `regulator-min-microvolt`, `regulator-name`

## fragment@9

- compatibles: `st,st21nfc`
- nodes: `st21nfc@08`, `irq_nfc`
- key properties: `interrupt-parent`, `interrupts`, `irq-gpio`, `irq-gpios`, `phandle`, `reg`, `reset-gpio`, `reset-gpios`, `status`

## fragment@10


## fragment@11


## fragment@12

- compatibles: `ft8726,fhdp,dsi,vdo,tm,tm,lh8n`, `ili7807s,fhdp,dsi,vdo,txd,boe,lh8n`
- nodes: `panel1@0`, `port`, `endpoint`, `panel2@0`, `ports`
- key properties: `bias-gpios`, `phandle`, `pinctrl-names`, `reg`, `reset-gpios`, `vdd-supply`

## fragment@13

- compatibles: `mediatek,disp,bdg_enabled`

## fragment@14


## fragment@15

- nodes: `kpdgpiodefault`, `pins_cmd_dat`
- key properties: `phandle`

## fragment@16


## fragment@17

- compatibles: `focaltech,fts`
- nodes: `touch@0`
- key properties: `focaltech,irq-gpio`, `focaltech,reset-gpio`, `phandle`, `reg`, `spi-max-frequency`, `status`, `touch,irq-gpio`, `touch,reset-gpio`

## fragment@18

- nodes: `eint0default`, `ctp_eint@0`, `pins_cmd_dat`, `eintoutput0`, `eintoutput1`, `rstoutput0`, `rstoutput1`
- key properties: `phandle`

## fragment@19


## fragment@20

- compatibles: `foursemi,fs15xx`
- nodes: `fs15xx_pa@34`
- key properties: `reg`, `status`

## fragment@21

- compatibles: `foursemi,fs15xx`
- nodes: `fs15xx_pa@35`
- key properties: `reg`, `status`

## fragment@22

- compatibles: `mediatek,flashlights_aw36515`, `mediatek,cam_vdd_ext`, `mediatek,red`, `mediatek,green`, `mediatek,blue`, `mediatek,jogball-backlight`, `mediatek,keyboard-backlight`, `mediatek,button-backlight`, `mediatek,lcd-backlight`, `mediatek,vibrator`, `tran_audio,audio`, `tran_led_audio,audio_led`, `tran_fp`
- nodes: `flashlights_aw36515`, `cam_vdd_ext`, `led@0`, `led@1`, `led@2`, `led@3`, `led@4`, `led@5`, `led@6`, `vibrator@0`, `tran_audio`, `tran_led_audio`, `fingerprint`
- key properties: `interrupt-parent`, `interrupts`, `phandle`, `pinctrl-names`, `status`

## fragment@23

- compatibles: `tran_fp`
- nodes: `fingerprint@0`
- key properties: `interrupt-parent`, `interrupts`, `irq-gpio`, `irq-gpio-std`, `pinctrl-names`, `reg`, `reset-gpio`, `reset-gpio-std`, `spi-max-frequency`, `status`, `vmch-supply`

## fragment@24

- nodes: `fingerprint_default`, `gpio22_eint`, `pins_cmd_dat`, `gpio22_eint_pull_down`, `rst_out_one`, `rst_out_zero`, `spimode_default`
- key properties: `phandle`

## fragment@25

- nodes: `gps_default`, `gps_l1_lna@0`, `pins_cmd_dat`, `gps_l1_lna@1`, `gps_l1_lna@2`
- key properties: `phandle`

## fragment@26


## fragment@27

- compatibles: `awinic,haptic_nv`
- nodes: `awinic_haptic@58`
- key properties: `irq-gpio`, `reg`, `reset-gpio`, `status`

## fragment@28

- compatibles: `mediatek,I2C_LCD_BIAS`
- nodes: `ocp2130@3e`
- key properties: `reg`, `status`

## fragment@29

- compatibles: `mediatek,spi_slave`
- nodes: `spislv@0`
- key properties: `reg`, `spi-max-frequency`

## fragment@30

- nodes: `spislv_mode_default`, `pins_cmd_dat`
- key properties: `phandle`

## fragment@31

- compatibles: `awinic,aw22xxx_led`
- nodes: `aw22xxx_led@6a`, `aw22xxx,led`
- key properties: `aw22xxx,name`, `irq-gpio`, `reg`, `reset-gpio`, `status`

## fragment@32


## fragment@33

- nodes: `cam0@0`, `pins_cmd_dat`, `cam0@1`, `cam1@0`, `cam1@1`, `cam2@0`, `cam2@1`, `cam2@2`, `cam2@3`, `cam3@0`, `cam3@1`, `cam3@2`, `cam3@3`, `camera_pins_cam0_mclk_off`, `camera_pins_cam0_mclk_2ma`, `camera_pins_cam0_mclk_4ma`, `camera_pins_cam0_mclk_6ma`, `camera_pins_cam0_mclk_8ma`, `camera_pins_cam1_mclk_off`, `camera_pins_cam1_mclk_2ma`, `camera_pins_cam1_mclk_4ma`, `camera_pins_cam1_mclk_6ma`, `ca
- key properties: `phandle`

## fragment@34


## fragment@35

- compatibles: `mediatek,camera_eeprom`
- nodes: `camera_eeprom0@50`
- key properties: `phandle`, `reg`, `status`

## fragment@36

- compatibles: `mediatek,camera_eeprom`
- nodes: `camera_eeprom1@51`
- key properties: `phandle`, `reg`, `status`

## fragment@37

- compatibles: `tran,et5904`
- nodes: `et5904@28`, `regulators`, `ET5904LDO18`, `ET5904LDO28`, `ET5904LDO38`, `ET5904LDO48`
- key properties: `VIND-supply`, `phandle`, `reg`, `regulator-max-microvolt`, `regulator-min-microvolt`, `regulator-name`

## fragment@38

- compatibles: `regulator-fixed`
- nodes: `vs2pmu`, `LDO4EN`
- key properties: `gpio`, `phandle`, `regulator-max-microvolt`, `regulator-min-microvolt`, `regulator-name`

## fragment@39

- nodes: `aw36515default`, `aw36515hwen_high`, `pins_cmd_dat`, `aw36515hwen_low`
- key properties: `phandle`

## fragment@40


## fragment@41


## fragment@42

- compatibles: `tran,chg_fun`, `tran,chg_aging`, `transsion, water_detect`, `mediatek,pd_adapter`, `tran,otg_fun`, `tran,auto_test`
- nodes: `tran_battery`, `tran_battery_aging`, `water_detect`, `pd_adapter`, `tran_otg`, `tran_auto_test`
- key properties: `adapter_name`, `phandle`, `status`

## fragment@43


## fragment@44


## fragment@45


## fragment@46


## fragment@47

- compatibles: `mediatek,charger`

## fragment@48

- compatibles: `mediatek,lk_charger`

## fragment@49


## fragment@50

- compatibles: `mediatek,charger,pe5`

## fragment@51

- compatibles: `richtek,hl7139`
- nodes: `hl7138_master@55`, `standalone`, `master`, `hl7138_slave@54`, `slave`
- key properties: `chg_name`, `hl7138,intr-gpios`, `reg`, `reg_i_masked`, `rm_name`, `status`

## fragment@52

- compatibles: `richtek,hl7138`
- nodes: `hl7138_slave@66`, `standalone`, `slave`
- key properties: `chg_name`, `hl7138,intr-gpios`, `reg`, `reg_i_masked`, `rm_name`, `status`

## fragment@53

- compatibles: `tran,usb_switch`, `richtek,pca_rfc_ta`
- nodes: `usb_switch`, `pca_rfc_ta`
- key properties: `adapter_name`, `phandle`, `pinctrl-names`, `status`

## fragment@54

- nodes: `dualdefault1`, `dv2_high1`, `pins_cmd_dat`, `dv2_low1`, `dualdefault2`, `dv2_high2`, `dv2_low2`
- key properties: `phandle`

## fragment@55

- compatibles: `richtek,rfc_ta`
- nodes: `rfc_ta@1b`
- key properties: `reg`, `status`

## fragment@56


## fragment@57

- compatibles: `mediatek,adc_channel`
- nodes: `adc_channel@`
- key properties: `status`

## fragment@58


## fragment@59


## fragment@60


## fragment@61


## fragment@62


## fragment@63

- compatibles: `mediatek,nfc`, `mediatek,strobe_main`
- nodes: `nfc@08`, `strobe_main@63`
- key properties: `phandle`, `reg`, `status`

## fragment@64

- compatibles: `mediatek,camera_main`, `mediatek,camera_main_af`
- nodes: `camera_main@10`, `camera_main_af@0c`
- key properties: `phandle`, `reg`, `status`

## fragment@65


## fragment@66

- compatibles: `mediatek,i2c_lcd_bias`
- nodes: `i2c_lcd_bias@73`
- key properties: `phandle`, `reg`, `status`

## fragment@67


## fragment@68


## fragment@69

- compatibles: `mediatek,camera_sub`
- nodes: `camera_sub@20`
- key properties: `phandle`, `reg`, `status`

## fragment@70


## fragment@71


## fragment@72


## fragment@73


## fragment@74


## fragment@75


## fragment@76

- compatibles: `mediatek,md1_sim1_hot_plug_eint-eint`

## fragment@77


## fragment@78


## fragment@79


## fragment@80

- nodes: `__overlay__`, `panel1@0`, `port`, `endpoint`, `panel2@0`, `ports`, `flashlights_aw36515`, `fingerprint`, `fingerprint@0`, `et5904@28`, `usb_switch`
- key properties: `VIND-supply`, `cam0_vcama-supply`, `cam0_vcamd-supply`, `cam1_vcama-supply`, `cam1_vcamd-supply`, `cam2_vcama-supply`, `camaf_m1_pmic-supply`, `camaf_m2_pmic-supply`, `camaf_m3_pmic-supply`, `vdd-supply`
