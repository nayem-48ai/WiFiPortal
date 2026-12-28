#pragma once

// ============================================================================
// Tnayem48 WIFI ZONE — ESP32 Captive Portal & Main Router Hotspot Firmware v2.5
// 50-Concurrent-User Hardened Edition + Full Editable UI + SoftAP Control + CSV
// Customized for: Tarikul Islam (MD Torikul Islam Naim / Tnayem48)
// Contact: tnayem48@gmail.com | +8801719470590 | https://t.me/Tnayem48
// Portfolio: https://torikul.zone.id/
// Location: Pania, Bagmara, Rajshahi, Bangladesh
// ============================================================================

#define HS_FW_NAME              "Tnayem48 WIFI ZONE"
#define HS_FW_VERSION           "2.5.0"
#define HS_DEVELOPER_NAME       "Tarikul Islam (Tnayem48)"
#define HS_DEVICE_ID_PREFIX     "TNX-"

// --- Capacity Limits (50+ Concurrent Users Safe) ---
#define HS_MAX_DEVICES          100
#define HS_MAX_VOUCHERS         200
#define HS_MAX_PACKAGES         16
#define HS_MAX_ORDERS           50
#define HS_MAX_WL               60
#define HS_MAX_BL               60
#define HS_MAX_AUTHLOG          30
#define HS_MAX_TRIALS           100

// --- DHCP IP Pool & Lease Defaults ---
#define HS_DHCP_POOL_START      50
#define HS_DHCP_POOL_END        249
#define HS_DHCP_LEASE_UNAUTH    60      // seconds (fast portal popup/re-check)
#define HS_DHCP_LEASE_AUTH      150     // seconds (120-180s for fast revoke/expiry)

// --- Branding & Portal Defaults (All editable live from /admin -> Portal Editor) ---
#define HS_PORTAL_TITLE_DEFAULT     "Tnayem48 WIFI ZONE"
#define HS_AP_SSID_DEFAULT          "Tnayem48 WIFI ZONE"
#define HS_AP_PASS_DEFAULT          ""      // Open AP for captive portal popup
#define HS_AP_CHANNEL               6
#define HS_AP_MAX_CONN              8
#define HS_DEFAULT_AP_ENABLED       true
#define HS_DEFAULT_AP_HIDDEN        false
#define HS_AP_FAILSAFE_MS           60000UL // Auto-enable temp SoftAP if STA offline 60s

#define HS_LOGO_MONO_DEFAULT        "T"
#define HS_ONLINE_LBL_BN_DEFAULT    "হটস্পট প্রস্তুত"
#define HS_ONLINE_LBL_EN_DEFAULT    "Hotspot Ready"

#define HS_HERO_TAG_DEFAULT         "HIGH-SPEED WI-FI ZONE"
#define HS_HERO_TITLE_BN_DEFAULT    "বিকাশ বা নগদ পেমেন্ট করলেই সাথে সাথে ইন্টারনেট চালু"
#define HS_HERO_TITLE_EN_DEFAULT    "Instant High-Speed Wi-Fi with bKash & Nagad"
#define HS_HERO_SUB_BN_DEFAULT      "দ্রুতগতির ব্রডব্যান্ড সংযোগ, সহজ ভাউচার অ্যাক্টিভেশন ও ২৪/৭ সাপোর্ট।"
#define HS_HERO_SUB_EN_DEFAULT      "Reliable broadband speed, instant voucher activation & 24/7 support."
#define HS_HERO_PRICE_DEFAULT       "৳150"
#define HS_HERO_PRICE_LBL_BN        "আনলিমিটেড"
#define HS_HERO_PRICE_LBL_EN        "UNLIMITED"
#define HS_HERO_PRICE_DUR_BN        "মেয়াদ: ৩০ দিন"
#define HS_HERO_PRICE_DUR_EN        "30 Days"
#define HS_TICKER_BN_DEFAULT        "স্বাগতম! নিরবচ্ছিন্ন ইন্টারনেটের জন্য ভাউচার কোড ব্যবহার করুন অথবা অনলাইনে প্যাকেজ কিনুন। সাপোর্ট: 01719470590"
#define HS_TICKER_EN_DEFAULT        "Welcome! Redeem a voucher code or purchase a package online for instant internet access. Support: 01719470590"

#define HS_V_TITLE_BN_DEFAULT       "ভাউচার কোড দিন"
#define HS_V_TITLE_EN_DEFAULT       "Enter Voucher Code"
#define HS_V_SUB_BN_DEFAULT         "আপনার ভাউচার কোড লিখে ইন্টারনেট সংযোগ চালু করুন"
#define HS_V_SUB_EN_DEFAULT         "Redeem your voucher code to start browsing"
#define HS_V_PH_BN_DEFAULT          "ভাউচার কোড লিখুন"
#define HS_V_PH_EN_DEFAULT          "Enter voucher code"
#define HS_V_BTN_BN_DEFAULT         "সংযোগ"
#define HS_V_BTN_EN_DEFAULT         "Connect"

#define HS_P_HEAD_BN_DEFAULT        "ইন্টারনেট প্যাকেজসমূহ"
#define HS_P_HEAD_EN_DEFAULT        "Internet Packages"
#define HS_P_HINT_BN_DEFAULT        "পছন্দের প্ল্যান বেছে নিন"
#define HS_P_HINT_EN_DEFAULT        "Select a plan below"
#define HS_P_BUY_BN_DEFAULT         "প্যাকেজ কিনুন"
#define HS_P_BUY_EN_DEFAULT         "Buy Plan"

#define HS_T_TITLE_BN_DEFAULT       "মিনিট ফ্রি ওয়াইফাই"
#define HS_T_TITLE_EN_DEFAULT       "Min Free Wi-Fi"
#define HS_T_SUB_BN_DEFAULT         "প্রতিদিন {n} বার বিনামূল্যে ব্যবহার করুন"
#define HS_T_SUB_EN_DEFAULT         "Free trial available {n}× per day"

#define HS_FOOTER_TEXT_DEFAULT      "Tnayem48 WIFI ZONE · Pania, Bagmara, Rajshahi"
#define HS_ACCENT_COLOR_DEFAULT     "#0d9488"
#define HS_REDIRECT_URL_DEFAULT     "https://torikul.zone.id/"
#define HS_LED_CONNECTED_DEFAULT    "off"   // off | blink5s | solid
#define HS_ADMIN_PATH_DEFAULT       "/admin"
#define HS_ORDER_COOLDOWN_SEC       300UL   // 5 minutes anti-spam cooldown
#define HS_MAX_ORDER_RATE           30

// SoftAP IP (192.168.4.1/24)
#define HS_AP_IP_A 192
#define HS_AP_IP_B 168
#define HS_AP_IP_C 4
#define HS_AP_IP_D 1

// --- Upstream Main Router Defaults (2.4 GHz only) ---
#define HS_STA_SSID_DEFAULT     ""
#define HS_STA_PASS_DEFAULT     ""
#define HS_STA_IP_STR_DEFAULT   "192.168.1.50"
#define HS_STA_GW_STR_DEFAULT   "192.168.1.1"
#define HS_STA_SUBNET_DEFAULT   "255.255.255.0"
#define HS_STA_DNS_STR_DEFAULT  "8.8.8.8"

// --- Payment, Support & Contact Defaults (Tarikul Islam) ---
#define HS_SUPPORT_PHONE_DEFAULT    "01719470590"
#define HS_BKASH_DEFAULT            "01719470590"
#define HS_NAGAD_DEFAULT            "01719470590"
#define HS_ROCKET_DEFAULT           "01719470590"
#define HS_TELEGRAM_USER_DEFAULT    "Tnayem48"
#define HS_INSTAGRAM_USER_DEFAULT   "tnayem48"
#define HS_EMAIL_DEFAULT            "tnayem48@gmail.com"
#define HS_PORTFOLIO_URL_DEFAULT    "https://torikul.zone.id/"

// --- Initial Admin Password ---
// Leave "" to force setting password on first login at /admin (stored as salted SHA-256)
#define HS_INITIAL_ADMIN_PASS   ""

// --- Free Trial & Mode Defaults ---
#define HS_DEFAULT_TRIAL_ENABLED true
#define HS_DEFAULT_TRIAL_MIN     10
#define HS_DEFAULT_TRIAL_DAILY   1
#define HS_DEFAULT_DHCP_TAKEOVER true
#define HS_DEFAULT_STRICT_BLOCK  true
#define HS_DEFAULT_ANTI_VPN      true
#define HS_DEFAULT_AUTO_BL       false
#define HS_DEFAULT_SHOW_SPEED    true
#define HS_DEFAULT_NAPT_ENABLED  true

// --- Expanded DoH / DoT / Private DNS / VPN Domain Blocklist ---
#define HS_DEFAULT_BLOCKED_VPN_DOMAINS \
  "dns.google,one.one.one.one,dns.quad9.net,dns.adguard.com,dns.adguard-dns.com," \
  "dns.nextdns.io,mask.icloud.com,mask-h2.icloud.com,use-application-dns.net," \
  "doh.opendns.com,mozilla.cloudflare-dns.com,dns.cloudflare.com,cloudflare-dns.com," \
  "nordvpn.com,expressvpn.com,protonvpn.com,surfshark.com,mullvad.net,windscribe.com"

#define HS_DEFAULT_ALLOW_DOMAINS "*.bka.sh,*.nagad.com.bd,*.firebaseio.com"

// --- Telegram Bot Alert Defaults (optional, configurable in /admin) ---
#define HS_TG_TOKEN_DEFAULT     ""
#define HS_TG_CHAT_ID_DEFAULT   ""
#define HS_TG_NOTIFY_DEVICE     true
#define HS_TG_NOTIFY_ORDER      true

// --- Optional Router Webhook Hook (MikroTik / OpenWrt / Custom HTTP API) ---
#define HS_WEBHOOK_ENABLED_DEFAULT false
#define HS_WEBHOOK_URL_DEFAULT     ""
#define HS_WEBHOOK_SECRET_DEFAULT  ""

// --- Persistence Flush Interval (Flash wear protection) ---
#define HS_FLUSH_INTERVAL_MS    45000UL

// --- Valid NTP Epoch Floor (2025-01-01 00:00:00 UTC) ---
#define HS_MIN_VALID_NTP_EPOCH  1735689600UL

// --- Timezone (Bangladesh Standard Time: UTC+6) ---
#define HS_GMT_OFFSET_SEC       (6 * 3600)
#define HS_DST_OFFSET_SEC       0

// --- Hardware Pin Auto-Mapping ---
#if defined(CONFIG_IDF_TARGET_ESP32C3)
  #define HS_LED_PIN  8
  #define HS_BOOT_PIN 9
#elif defined(CONFIG_IDF_TARGET_ESP32S2)
  #define HS_LED_PIN  15
  #define HS_BOOT_PIN 0
#elif defined(CONFIG_IDF_TARGET_ESP32C6)
  #define HS_LED_PIN  15
  #define HS_BOOT_PIN 9
#else
  // Classic ESP32 (HW-394 / WROOM-32D / DevKit V1) & ESP32-S3
  #define HS_LED_PIN  2
  #define HS_BOOT_PIN 0
#endif

// --- Permanent Seed Whitelist (IoT / CCTV / VIP MACs) ---
struct SeedWhitelistEntry {
  const char* name;
  const char* mac;
};

static const SeedWhitelistEntry HS_SEED_WHITELIST[] = {
  // {"My Phone", "AA:BB:CC:DD:EE:FF"}
};
static const size_t HS_SEED_WHITELIST_COUNT = sizeof(HS_SEED_WHITELIST) / sizeof(HS_SEED_WHITELIST[0]);
