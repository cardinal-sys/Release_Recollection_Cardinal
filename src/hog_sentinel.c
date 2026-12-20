/*
 * 〈HOG Sentinel〉— キー・カーソルを BLE で送る係 (ZMK の hog_work_q) の固まりを見張る。
 *
 * hog_work_q からの bt_gatt_notify は空きバッファを無期限に待つ。watchdog モジュールは
 * sysworkq と lowprio しか見ていないので、ここが詰まっても再起動しない。
 * 同じ task_wdt にチャンネルを 1 本足し、餌やりが止まったら記録して再起動する。
 */
#include <string.h>

#include <zephyr/init.h>
#include <zephyr/kernel.h>
#include <zephyr/logging/log.h>
#include <zephyr/task_wdt/task_wdt.h>

#include <cormoran/zmk/watchdog.h>

LOG_MODULE_DECLARE(zmk, CONFIG_ZMK_LOG_LEVEL);

/* zmk/app/src/hog.c の非 static なキュー */
extern struct k_work_q hog_work_q;

#define HOG_TIMEOUT_MS CONFIG_ZMK_WATCHDOG_FREEZE_TIMEOUT_MS

static int hog_channel = -1;
static struct k_work_delayable hog_feed_work;
static struct k_work_delayable hog_arm_work;

static void hog_fired(int channel_id, void *user_data) {
    struct zmk_watchdog_incident_record rec = {0};
    rec.type = ZMK_WATCHDOG_INCIDENT_FREEZE;
    rec.uptime_s = (uint32_t)(k_uptime_get() / 1000);
    rec.detail.freeze.channel_id = (uint8_t)channel_id;
    strncpy(rec.detail.freeze.queue_name, "hog_workq", sizeof(rec.detail.freeze.queue_name) - 1);

    zmk_watchdog_pending_set(&rec);
    zmk_watchdog_reboot();
}

static void hog_feed(struct k_work *work) {
    task_wdt_feed(hog_channel);
    k_work_reschedule_for_queue(&hog_work_q, &hog_feed_work, K_MSEC(HOG_TIMEOUT_MS / 2));
}

/* task_wdt_init() は watchdog モジュールが起動直後に済ませるので、少し遅らせて登録する */
static void hog_arm(struct k_work *work) {
    hog_channel = task_wdt_add(HOG_TIMEOUT_MS, hog_fired, NULL);
    if (hog_channel < 0) {
        LOG_ERR("HOG Sentinel: task_wdt_add failed: %d", hog_channel);
        return;
    }
    k_work_reschedule_for_queue(&hog_work_q, &hog_feed_work, K_NO_WAIT);
}

static int hog_sentinel_init(void) {
    k_work_init_delayable(&hog_feed_work, hog_feed);
    k_work_init_delayable(&hog_arm_work, hog_arm);
    k_work_schedule(&hog_arm_work, K_SECONDS(5));
    return 0;
}

SYS_INIT(hog_sentinel_init, APPLICATION, CONFIG_APPLICATION_INIT_PRIORITY);
