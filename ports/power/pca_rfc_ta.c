// SPDX-License-Identifier: GPL-2.0
/*
 * pca_rfc_ta - Richtek/Transsion PCA RFC Adapter Driver for PE5.0 (6.6 port)
 */
#include <linux/module.h>
#include <linux/platform_device.h>
#include <linux/of.h>
#include <linux/power_supply.h>
#include <tcpm.h>
#include "adapter_class.h"
#include "prop_ta_class.h"

struct pca_rfc_desc {
	bool support_cc;
	bool support_s65w;
	u32 vta_step;
	u32 ita_step;
	u32 ita_gap_per_vstep;
	bool pwr_lmt;
	bool support_meas_cap;
	bool support_status;
	u32 ita_gap_cv_mode;
	bool i2c_no_support_dma;
};

struct pca_rfc_info {
	struct device *dev;
	struct pca_rfc_desc *desc;
	struct adapter_device *adapter;
	struct prop_ta_classdev *rfc;
	struct tcpc_device *tcpc;
	struct notifier_block pd_nb;
	const char *adapter_name;
	int pd_hr_cnt;
};

static bool pca_get_rfc_switch_status(void)
{
	struct power_supply *psy;
	union power_supply_propval val = { .intval = 0 };
	int ret;

	psy = power_supply_get_by_name("usb_switch");
	if (IS_ERR_OR_NULL(psy))
		return false;

	ret = power_supply_get_property(psy, POWER_SUPPLY_PROP_ONLINE, &val);
	power_supply_put(psy);
	return ret == 0 && val.intval != 0;
}

static int pca_rfc_authenticate_ta(struct adapter_device *adapter,
				   struct adapter_auth_data *data)
{
	struct pca_rfc_info *info = adapter_dev_get_drvdata(adapter);
	u8 mfinfo[9] = { 0 };
	u8 fwcode[5] = { 0 };
	u32 vta_min = 0, vta_max = 0, ita_max = 0, pdp = 0, max_pwr_dur = 0;
	int ret;

	if (!info || !data)
		return -EINVAL;

	if (!pca_get_rfc_switch_status())
		return -EINVAL;

	if (info->pd_hr_cnt >= 5)
		return -EINVAL;

	if (!info->rfc) {
		info->rfc = prop_ta_device_get_by_name("rfc_ta");
		if (!info->rfc)
			return -ENODEV;
	}

	if (!info->desc->i2c_no_support_dma) {
		ret = prop_ta_device_get_mfinfo(info->rfc, mfinfo, 8);
		if (ret == 0 && memcmp(mfinfo, "ABCDIP33", 8) == 0) {
			ret = prop_ta_device_set_voltage_current(info->rfc, 5500, 2200);
			if (ret < 0)
				return -ENETUNREACH;
		} else {
			ret = prop_ta_device_authentication(info->rfc);
			if (ret < 0)
				return -ENETUNREACH;
		}
	} else {
		ret = prop_ta_device_set_voltage_current(info->rfc, 5500, 2200);
		if (ret < 0)
			return -ENETUNREACH;
	}

	ret = prop_ta_device_get_fwcode(info->rfc, fwcode, 4);
	if (ret < 0)
		return ret;
	ret = prop_ta_device_get_min_voltage(info->rfc, &vta_min);
	if (ret < 0)
		return ret;
	ret = prop_ta_device_get_max_voltage(info->rfc, &vta_max);
	if (ret < 0)
		return ret;
	ret = prop_ta_device_get_max_current(info->rfc, &ita_max);
	if (ret < 0)
		return ret;
	ret = prop_ta_device_get_power_limit(info->rfc, &pdp);
	if (ret < 0)
		return ret;
	ret = prop_ta_device_get_max_power_duration(info->rfc, &max_pwr_dur);
	if (ret < 0)
		return ret;

	if (info->desc->support_s65w && vta_max <= 12000)
		return -ENETUNREACH;

	if (vta_min > data->vcap_min || vta_max < data->vcap_max ||
	    ita_max < data->icap_min)
		return -EINVAL;

	data->vta_min = vta_min;
	data->vta_max = vta_max;
	data->ita_max = ita_max;
	data->pwr_lmt = info->desc->pwr_lmt;
	data->pdp = (u8)pdp;
	data->support_meas_cap = info->desc->support_meas_cap;
	data->support_status = info->desc->support_status;
	data->support_cc = info->desc->support_cc;
	data->vta_step = info->desc->vta_step;
	data->ita_step = info->desc->ita_step;
	data->ita_gap_per_vstep = info->desc->ita_gap_per_vstep;

	dev_info(info->dev, "RFC auth ok: fw=%s V=[%u..%u] Imax=%u pdp=%uW dur=%us\n",
		 fwcode, vta_min, vta_max, ita_max, pdp, max_pwr_dur);
	return MTK_ADAPTER_OK;
}

static int pca_rfc_set_cap(struct adapter_device *adapter,
			   enum adapter_cap_type type, int mV, int mA)
{
	struct pca_rfc_info *info = adapter_dev_get_drvdata(adapter);
	int ret;

	if (!info || !info->rfc)
		return -ENODEV;
	ret = prop_ta_device_set_voltage_current(info->rfc, mV, mA);
	return ret < 0 ? ret : MTK_ADAPTER_OK;
}

static int pca_rfc_get_measure_cap(struct adapter_device *adapter,
				   int *mV, int *mA)
{
	struct pca_rfc_info *info = adapter_dev_get_drvdata(adapter);
	u32 v = 0, i = 0;
	int ret;

	if (!info || !info->rfc)
		return -ENODEV;
	ret = prop_ta_device_get_output_voltage_current(info->rfc, &v, &i);
	if (ret < 0)
		return ret;
	*mV = (int)v;
	*mA = (int)i;
	return MTK_ADAPTER_OK;
}

static int pca_rfc_get_status(struct adapter_device *adapter,
			      struct adapter_status *sta)
{
	struct pca_rfc_info *info = adapter_dev_get_drvdata(adapter);
	u32 status = 0, temp = 0;
	int ret;

	if (!info || !info->rfc || !sta)
		return -EINVAL;

	ret = prop_ta_device_get_status(info->rfc, &status);
	if (ret < 0)
		return ret;
	ret = prop_ta_device_get_temp1(info->rfc, &temp);
	if (ret < 0)
		return ret;

	sta->temperature = (int)temp;
	sta->ocp = !!(status & BIT(20));
	sta->otp = !!(status & (BIT(17) | BIT(18)));
	sta->ovp = !!(status & BIT(16));
	return MTK_ADAPTER_OK;
}

static int pca_rfc_is_cc(struct adapter_device *adapter, bool *cc)
{
	struct pca_rfc_info *info = adapter_dev_get_drvdata(adapter);
	u32 status = 0;
	int ret;

	if (!info || !info->rfc || !cc)
		return -EINVAL;
	ret = prop_ta_device_get_status(info->rfc, &status);
	if (ret < 0)
		return ret;
	*cc = !!(status & BIT(0));
	return MTK_ADAPTER_OK;
}

static int pca_rfc_set_wdt(struct adapter_device *adapter, u32 ms)
{
	struct pca_rfc_info *info = adapter_dev_get_drvdata(adapter);

	if (!info || !info->rfc)
		return -ENODEV;
	return prop_ta_device_set_wdt(info->rfc, ms);
}

static int pca_rfc_enable_wdt(struct adapter_device *adapter, bool en)
{
	struct pca_rfc_info *info = adapter_dev_get_drvdata(adapter);

	if (!info || !info->rfc)
		return -ENODEV;
	return prop_ta_device_enable_wdt(info->rfc, en);
}

static int pca_rfc_send_hardreset(struct adapter_device *adapter)
{
	struct pca_rfc_info *info = adapter_dev_get_drvdata(adapter);

	if (!info || !info->rfc)
		return -ENODEV;
	prop_ta_device_enable_wdt(info->rfc, false);
	return prop_ta_device_set_voltage_current(info->rfc, 5300, 3000);
}

static struct adapter_ops rfc_adapter_ops = {
	.authentication = pca_rfc_authenticate_ta,
	.set_cap = pca_rfc_set_cap,
	.get_output = pca_rfc_get_measure_cap,
	.get_status = pca_rfc_get_status,
	.is_cc = pca_rfc_is_cc,
	.set_wdt = pca_rfc_set_wdt,
	.enable_wdt = pca_rfc_enable_wdt,
	.send_hardreset = pca_rfc_send_hardreset,
};

static int pca_rfc_tcp_notifier_call(struct notifier_block *nb,
				     unsigned long event, void *data)
{
	struct pca_rfc_info *info = container_of(nb, struct pca_rfc_info, pd_nb);
	struct tcp_notify *noti = data;

	if (event == TCP_NOTIFY_PD_STATE && noti) {
		if (noti->pd_state.connected == PD_CONNECT_HARD_RESET)
			info->pd_hr_cnt++;
		else if (noti->pd_state.connected == PD_CONNECT_NONE)
			info->pd_hr_cnt = 0;
	}
	return NOTIFY_OK;
}

static void pca_rfc_parse_dt(struct pca_rfc_info *info, struct device_node *np)
{
	struct pca_rfc_desc *desc = info->desc;

	desc->vta_step = 20;
	desc->ita_step = 30;
	desc->ita_gap_per_vstep = 20;
	desc->ita_gap_cv_mode = 200;
	info->adapter_name = "rfc_adapter";

	if (!np)
		return;

	of_property_read_string(np, "adapter_name", &info->adapter_name);
	desc->support_cc = of_property_read_bool(np, "support_cc");
	desc->support_s65w = of_property_read_bool(np, "support_s65w");
	desc->pwr_lmt = of_property_read_bool(np, "pwr_lmt");
	desc->support_meas_cap = of_property_read_bool(np, "support_meas_cap");
	desc->support_status = of_property_read_bool(np, "support_status");
	desc->i2c_no_support_dma = of_property_read_bool(np, "i2c_no_support_dma");
	of_property_read_u32(np, "vta_step", &desc->vta_step);
	of_property_read_u32(np, "ita_step", &desc->ita_step);
	of_property_read_u32(np, "ita_gap_per_vstep", &desc->ita_gap_per_vstep);
	of_property_read_u32(np, "ita_gap_cv_mode", &desc->ita_gap_cv_mode);
}

static int pca_rfc_probe(struct platform_device *pdev)
{
	struct pca_rfc_info *info;
	int ret;

	info = devm_kzalloc(&pdev->dev, sizeof(*info), GFP_KERNEL);
	if (!info)
		return -ENOMEM;

	info->desc = devm_kzalloc(&pdev->dev, sizeof(*info->desc), GFP_KERNEL);
	if (!info->desc)
		return -ENOMEM;

	info->dev = &pdev->dev;
	platform_set_drvdata(pdev, info);

	info->rfc = prop_ta_device_get_by_name("rfc_ta");
	if (!info->rfc)
		return -EPROBE_DEFER;

	pca_rfc_parse_dt(info, pdev->dev.of_node);

	info->tcpc = tcpc_dev_get_by_name("type_c_port0");
	if (!info->tcpc)
		return -EPROBE_DEFER;

	info->pd_nb.notifier_call = pca_rfc_tcp_notifier_call;
	ret = register_tcp_dev_notifier(info->tcpc, &info->pd_nb,
					TCP_NOTIFY_TYPE_USB);
	if (ret < 0)
		dev_warn(info->dev, "register tcp notifier fail(%d)\n", ret);

	info->adapter = adapter_device_register(info->adapter_name, &pdev->dev,
						info, &rfc_adapter_ops, NULL);
	if (IS_ERR_OR_NULL(info->adapter)) {
		unregister_tcp_dev_notifier(info->tcpc, &info->pd_nb,
					    TCP_NOTIFY_TYPE_USB);
		return IS_ERR(info->adapter) ? PTR_ERR(info->adapter) : -EINVAL;
	}
	adapter_dev_set_drvdata(info->adapter, info);

	dev_info(info->dev, "pca_rfc_ta registered adapter '%s'\n",
		 info->adapter_name);
	return 0;
}

static int pca_rfc_remove(struct platform_device *pdev)
{
	struct pca_rfc_info *info = platform_get_drvdata(pdev);

	if (info) {
		if (info->tcpc)
			unregister_tcp_dev_notifier(info->tcpc, &info->pd_nb,
						    TCP_NOTIFY_TYPE_USB);
		if (!IS_ERR_OR_NULL(info->adapter))
			adapter_device_unregister(info->adapter);
	}
	return 0;
}

static const struct of_device_id pca_rfc_of_match[] = {
	{ .compatible = "richtek,pca_rfc_ta" },
	{ .compatible = "transsion,pca_rfc_ta" },
	{ }
};
MODULE_DEVICE_TABLE(of, pca_rfc_of_match);

static struct platform_driver pca_rfc_driver = {
	.driver = {
		.name = "pca_rfc_ta",
		.of_match_table = pca_rfc_of_match,
	},
	.probe = pca_rfc_probe,
	.remove = pca_rfc_remove,
};

module_platform_driver(pca_rfc_driver);

MODULE_DESCRIPTION("Richtek/Transsion PCA RFC Adapter Driver");
MODULE_LICENSE("GPL");
