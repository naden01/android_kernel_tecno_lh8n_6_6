// SPDX-License-Identifier: GPL-2.0
/*
 * Copyright (c) 2019 MediaTek Inc.
 *
 * Standard DTS-driven MediaTek SW JEITA state machine for LH8n,
 * using lh8n.dts temp_t0..t4_thres and jeita_temp_*_cv properties.
 */

#include <linux/kernel.h>
#include <linux/power_supply.h>
#include <tcpm.h>

#include "mtk_charger.h"
#include "mtk_battery.h"

void do_sw_jeita_state_machine(struct mtk_charger *info)
{
	struct sw_jeita_data *sw_jeita = &info->sw_jeita;
	union power_supply_propval call_mode = { 0 };
	int temp = info->battery_temp;

	sw_jeita->pre_sm = sw_jeita->sm;
	sw_jeita->charging = true;

	/* JEITA battery temp state machine (uses lh8n.dts t0..t4 thresholds) */
	if (temp >= info->data.temp_t4_thres) {
		chr_err("[SW_JEITA] Battery Over high Temperature(%d >= %d)\n",
			temp, info->data.temp_t4_thres);
		sw_jeita->sm = TEMP_ABOVE_T4;
		sw_jeita->charging = false;
	} else if (temp > info->data.temp_t3_thres) {
		if (sw_jeita->sm == TEMP_ABOVE_T4 &&
		    temp >= info->data.temp_t4_thres_minus_x_degree) {
			chr_err("[SW_JEITA] Battery Temperature between %d and %d, not allow charging yet\n",
				info->data.temp_t4_thres_minus_x_degree,
				info->data.temp_t4_thres);
			sw_jeita->charging = false;
		} else {
			sw_jeita->sm = TEMP_T3_TO_T4;
		}
	} else if (temp >= info->data.temp_t2_thres) {
		if ((sw_jeita->sm == TEMP_T3_TO_T4 &&
		     temp >= info->data.temp_t3_thres_minus_x_degree) ||
		    (sw_jeita->sm == TEMP_T1_TO_T2 &&
		     temp <= info->data.temp_t2_thres_plus_x_degree)) {
			/* stay in previous state for hysteresis */
		} else {
			sw_jeita->sm = TEMP_T2_TO_T3;
		}
	} else if (temp >= info->data.temp_t1_thres) {
		if ((sw_jeita->sm == TEMP_T0_TO_T1 ||
		     sw_jeita->sm == TEMP_BELOW_T0) &&
		    temp <= info->data.temp_t1_thres_plus_x_degree) {
			sw_jeita->charging = false;
		} else {
			sw_jeita->sm = TEMP_T1_TO_T2;
		}
	} else if (temp >= info->data.temp_t0_thres) {
		if (sw_jeita->sm == TEMP_BELOW_T0 &&
		    temp <= info->data.temp_t0_thres_plus_x_degree) {
			sw_jeita->charging = false;
		} else {
			sw_jeita->sm = TEMP_T0_TO_T1;
		}
	} else {
		chr_err("[SW_JEITA] Battery below low Temperature(%d < %d)\n",
			temp, info->data.temp_t0_thres);
		sw_jeita->sm = TEMP_BELOW_T0;
		sw_jeita->charging = false;
	}

	/* Set CV and CC limit from lh8n.dts JEITA parameters */
	switch (sw_jeita->sm) {
	case TEMP_ABOVE_T4:
		sw_jeita->cv = info->data.jeita_temp_t3_to_t4_cv;
		sw_jeita->cc = 0;
		sw_jeita->charging = false;
		break;
	case TEMP_T3_TO_T4:
		sw_jeita->cv = info->data.jeita_temp_t3_to_t4_cv;
		sw_jeita->cc = 1000000;
		break;
	case TEMP_T2_TO_T3:
		sw_jeita->cv = info->data.jeita_temp_t2_to_t3_cv;
		sw_jeita->cc = (temp >= 42) ? 2000000 : 3200000;
		break;
	case TEMP_T1_TO_T2:
		sw_jeita->cv = info->data.jeita_temp_t1_to_t2_cv;
		sw_jeita->cc = 1000000;
		break;
	case TEMP_T0_TO_T1:
		sw_jeita->cv = info->data.jeita_temp_t0_to_t1_cv;
		sw_jeita->cc = 500000;
		break;
	case TEMP_BELOW_T0:
	default:
		sw_jeita->cv = info->data.jeita_temp_below_t0_cv;
		sw_jeita->cc = 0;
		sw_jeita->charging = false;
		break;
	}

	if (info->ta_capability == APDO_TA) {
		if (info->bat_psy)
			power_supply_get_property(info->bat_psy,
				POWER_SUPPLY_PROP_CONSTANT_CHARGE_CURRENT_MAX,
				&call_mode);

		if (info->alg[2] &&
		    !chg_alg_is_algo_running(info->alg[2]) &&
		    sw_jeita->charging &&
		    sw_jeita->sm == TEMP_T2_TO_T3 &&
		    temp < 42 &&
		    get_uisoc(info) <= 80 &&
		    !info->disable_charger &&
		    call_mode.intval == 0) {
			chg_alg_start_algo(info->alg[2]);
		}

		charger_dev_set_constant_voltage(info->chg1_dev, sw_jeita->cv);
	}

	chr_err("[SW_JEITA] tmp:%d sm:%d->%d cv:%d cc:%d en:%d pd_type:%d\n",
		temp, sw_jeita->pre_sm, sw_jeita->sm,
		sw_jeita->cv, sw_jeita->cc, sw_jeita->charging,
		info->ta_capability);
}
