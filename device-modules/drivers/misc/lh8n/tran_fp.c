// SPDX-License-Identifier: GPL-2.0
/*
 * tran_fp - Transsion Fingerprint Driver (6.6 port)
 */
#include <linux/module.h>
#include <linux/platform_device.h>
#include <linux/of.h>
#include <linux/kobject.h>
#include <linux/sysfs.h>

static struct kobject *tran_fp_kobj;
static char fp_vendor_name[64] = "goodix_tee";

static ssize_t vendor_name_show(struct kobject *kobj,
				struct kobj_attribute *attr, char *buf)
{
	return sysfs_emit(buf, "%s\n", fp_vendor_name);
}

static ssize_t vendor_name_store(struct kobject *kobj,
				 struct kobj_attribute *attr,
				 const char *buf, size_t count)
{
	size_t len = min(count, sizeof(fp_vendor_name) - 1);

	memcpy(fp_vendor_name, buf, len);
	fp_vendor_name[len] = '\0';
	strim(fp_vendor_name);
	return count;
}

static struct kobj_attribute vendor_name_attr = __ATTR_RW(vendor_name);

static struct attribute *tran_fp_attrs[] = {
	&vendor_name_attr.attr,
	NULL,
};

static const struct attribute_group tran_fp_attr_group = {
	.attrs = tran_fp_attrs,
};

static int tran_fp_probe(struct platform_device *pdev)
{
	dev_info(&pdev->dev, "tran_fp probed\n");
	return 0;
}

static int tran_fp_remove(struct platform_device *pdev)
{
	return 0;
}

static const struct of_device_id tran_fp_of_match[] = {
	{ .compatible = "tran_fp" },
	{ .compatible = "mediatek,tran_fp" },
	{ }
};
MODULE_DEVICE_TABLE(of, tran_fp_of_match);

static struct platform_driver tran_fp_driver = {
	.driver = {
		.name = "tran_fp",
		.of_match_table = tran_fp_of_match,
	},
	.probe = tran_fp_probe,
	.remove = tran_fp_remove,
};

static int __init tran_fp_init(void)
{
	int ret;

	tran_fp_kobj = kobject_create_and_add("tran_fp", kernel_kobj);
	if (tran_fp_kobj) {
		ret = sysfs_create_group(tran_fp_kobj, &tran_fp_attr_group);
		if (ret)
			pr_warn("tran_fp: sysfs_create_group failed: %d\n", ret);
	}
	return platform_driver_register(&tran_fp_driver);
}

static void __exit tran_fp_exit(void)
{
	platform_driver_unregister(&tran_fp_driver);
	if (tran_fp_kobj) {
		sysfs_remove_group(tran_fp_kobj, &tran_fp_attr_group);
		kobject_put(tran_fp_kobj);
		tran_fp_kobj = NULL;
	}
}

module_init(tran_fp_init);
module_exit(tran_fp_exit);

MODULE_DESCRIPTION("Transsion Fingerprint Driver");
MODULE_LICENSE("GPL");
