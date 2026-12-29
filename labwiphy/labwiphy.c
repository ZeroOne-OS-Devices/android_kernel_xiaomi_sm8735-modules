// SPDX-License-Identifier: GPL-2.0
/* Emulator only, never packed: a wiphy whose P2P and NAN interfaces are net devices, as qcacld makes them. Up, then removed. */
#include <linux/module.h>
#include <linux/kthread.h>
#include <linux/etherdevice.h>
#include <linux/rtnetlink.h>
#include <net/cfg80211.h>

static struct wiphy *w;
static struct completion done;
static struct wireless_dev wd[3];
static struct net_device *nd[3];
static const enum nl80211_iftype type[3] = { NL80211_IFTYPE_STATION, NL80211_IFTYPE_P2P_DEVICE, NL80211_IFTYPE_NAN };
static struct ieee80211_channel ch[] = { { .band = NL80211_BAND_2GHZ, .center_freq = 2412, .hw_value = 1, .max_power = 20 } };
static struct ieee80211_rate rate[] = { { .bitrate = 10 }, { .bitrate = 20 }, { .bitrate = 55 }, { .bitrate = 110 } };
static struct ieee80211_supported_band band = { .band = NL80211_BAND_2GHZ, .channels = ch, .n_channels = 1, .bitrates = rate, .n_bitrates = 4 };

static int o1(struct wiphy *y, struct wireless_dev *d) { return 0; }
static void o2(struct wiphy *y, struct wireless_dev *d) { }
static int o3(struct wiphy *y, struct wireless_dev *d, struct cfg80211_nan_conf *c) { return 0; }
static int o4(struct wiphy *y, struct wireless_dev *d, struct cfg80211_nan_func *f) { return 0; }
static void o5(struct wiphy *y, struct wireless_dev *d, u64 c) { }
static struct cfg80211_ops ops = { .start_p2p_device = o1, .stop_p2p_device = o2, .start_nan = o3, .stop_nan = o2, .add_nan_func = o4, .del_nan_func = o5 };
static netdev_tx_t tx(struct sk_buff *s, struct net_device *d) { dev_kfree_skb(s); return NETDEV_TX_OK; }
static const struct net_device_ops nops = { .ndo_start_xmit = tx };

static int go(void *x)
{
	wiphy_unregister(w);
	complete(&done);
	return 0;
}

static int __init labwiphy_init(void)
{
	int i, r;

	init_completion(&done);
	w = wiphy_new(&ops, 0);
	if (!w)
		return -ENOMEM;
	w->interface_modes = BIT(NL80211_IFTYPE_STATION) | BIT(NL80211_IFTYPE_P2P_DEVICE) | BIT(NL80211_IFTYPE_NAN);
	w->nan_supported_bands = BIT(NL80211_BAND_2GHZ);
	w->bands[NL80211_BAND_2GHZ] = &band;
	r = wiphy_register(w);
	pr_info("LABWIPHY register %d\n", r);
	if (r)
		return r;
	for (i = 0; i < 3; i++) {
		nd[i] = alloc_etherdev(0);
		wd[i].wiphy = w; wd[i].iftype = type[i]; wd[i].netdev = nd[i];
		nd[i]->ieee80211_ptr = &wd[i]; nd[i]->netdev_ops = &nops;
		eth_hw_addr_random(nd[i]);
		r = register_netdev(nd[i]);
		rtnl_lock();
		r = r ?: dev_open(nd[i], NULL);
		rtnl_unlock();
		pr_info("LABWIPHY interface type %d up %d\n", type[i], r);
	}
	for (i = 0; i < 3; i++)
		unregister_netdev(nd[i]);
	kthread_run(go, NULL, "labwiphy");
	pr_info("LABWIPHY unregister %s\n", wait_for_completion_timeout(&done, 15 * HZ) ? "finished" : "HANGS");
	return 0;
}
module_init(labwiphy_init);
MODULE_DESCRIPTION("ZeroOne lab: wiphy with netdev P2P and NAN");
MODULE_LICENSE("GPL");
