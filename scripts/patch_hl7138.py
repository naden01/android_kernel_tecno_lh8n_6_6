#!/usr/bin/env python3
"""Adapt the 6.12 hl7138 reference to the 6.6 Gold charger_class API.

The reference uses six charger_ops fields that do not exist in the 6.6
charger_class (soft_reset, set_dp_dm, get_dp_dm, i2c_trans, init_adc,
reset_ucp) and an enum dpdm_ctrl_status that is not defined anywhere in the
available trees. None of those are needed for the charge-pump core path; the
core ops (enable, set_*ocp/cv, get_adc, init_chip) all exist in 6.6.

Usage: patch_hl7138.py <file> [<file> ...]
Idempotent.
"""
import sys
from pathlib import Path

REPL = [
    ('#include <charger_class.h>', '#include "charger_class.h"'),
    ('''static int hl7138_set_dp_dm(struct charger_device *chg_dev,
			    enum dpdm_ctrl_status dp, enum dpdm_ctrl_status dm,
			    bool en)
{
	struct hl7138_chip *chip = charger_dev_get_drvdata(chg_dev);
	u8 val = ((u8)dp << 4) | ((u8)dm & 0x0f);

	return hl7138_i2c_write8(chip, HL7138_REG_DPDM_CFG0, val);
}

static int hl7138_get_dp_dm(struct charger_device *chg_dev, bool en)
{
	struct hl7138_chip *chip = charger_dev_get_drvdata(chg_dev);
	u8 val = 0;

	hl7138_i2c_read8(chip, HL7138_REG_DPDM_CFG0, &val);
	return val;
}

static int hl7138_i2c_trans(struct charger_device *chg_dev, bool en)
{
	struct hl7138_chip *chip = charger_dev_get_drvdata(chg_dev);

	return hl7138_update_bits(chip, HL7138_REG_CTRL3, BIT(6), en ? BIT(6) : 0);
}

static int hl7138_adc_init(struct charger_device *chg_dev, bool en)
{
	struct hl7138_chip *chip = charger_dev_get_drvdata(chg_dev);

	chip->force_adc_en = en;
	return hl7138_update_bits(chip, HL7138_REG_ADC_CTRL0,
				  HL7138_ADC_EN_MASK, en ? HL7138_ADC_EN_MASK : 0);
}

static int hl7138_reset_ucp(struct charger_device *chg_dev)
{
	struct hl7138_chip *chip = charger_dev_get_drvdata(chg_dev);

	return hl7138_clr_bits(chip, HL7138_REG_CTRL1, BIT(0));
}

''', ''),
    ('''\t.soft_reset = hl7138_rfc_reset,
\t.set_dp_dm = hl7138_set_dp_dm,
\t.get_dp_dm = hl7138_get_dp_dm,
\t.i2c_trans = hl7138_i2c_trans,
\t.init_adc = hl7138_adc_init,
\t.reset_ucp = hl7138_reset_ucp,
''', ''),
]

for arg in sys.argv[1:]:
    p = Path(arg)
    if not p.exists():
        print(f'skip (missing): {p}')
        continue
    t = p.read_text()
    orig = t
    for old, new in REPL:
        t = t.replace(old, new)
    if t != orig:
        p.write_text(t)
        print(f'patched: {p}')
    else:
        print(f'already patched: {p}')
