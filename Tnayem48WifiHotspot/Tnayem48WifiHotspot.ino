// ============================================================================
// Tnayem48 WIFI ZONE — ESP32 Captive Portal & Main Router Hotspot Firmware v2.5
// 50-Concurrent-User Hardened Edition
// Customized for: Tarikul Islam (MD Torikul Islam Naim / Tnayem48)
// Contact: tnayem48@gmail.com | +8801719470590 | https://t.me/Tnayem48
// Portfolio: https://torikul.zone.id/
// Board: ESP32 Dev Module | 4MB Flash | DIO | 80MHz | Huge APP (3MB No OTA/1MB SPIFFS)
// Core: esp32:esp32 v2.0.14+ (2.0.17 verified) | ArduinoJson v7.x
// ============================================================================

#include <Arduino.h>
#include <WiFi.h>
#include <WiFiUdp.h>
#include <WebServer.h>
#include <LittleFS.h>
#include <ArduinoJson.h>
#include <WiFiClientSecure.h>
#include <HTTPClient.h>
#include <esp_wifi.h>
#include <esp_system.h>
#include <mbedtls/sha256.h>
#include <time.h>
#include "lwip/opt.h"
#include "lwip/etharp.h"
#include "lwip/netif.h"
#if IP_NAPT
  #include "lwip/lwip_napt.h"
#endif

#include "config.h"
#include "portal_ui.h"
#include "admin_ui.h"

// ---------------- Global Objects ----------------
WebServer server(80);
WiFiUDP dnsUdp;
WiFiUDP dhcpUdp;

static QueueHandle_t httpQueue = nullptr;     // Background Telegram + Router Webhook queue
static QueueHandle_t dnsReqQueue = nullptr;   // Main loop -> DNS worker task
static QueueHandle_t dnsRespQueue = nullptr;  // DNS worker task -> Main loop (thread-safe UDP send)
static QueueHandle_t tgActionQueue = nullptr; // httpWorkerTask -> Main loop (race-free order action)
static int64_t tgUpdateOffset = 0;
static unsigned long lastTgPollMs = 0;
static unsigned long lastLedBlinkCycleMs = 0;

static bool naptActive = false;
static bool ntpSynced = false;
static uint32_t lastKnownEpoch = 1700000000UL;
static uint32_t bootBaseEpoch = 1700000000UL;
static unsigned long bootMillis = 0;
static unsigned long lastStaAttempt = 0;
static unsigned long staBackoffMs = 5000;
static unsigned long lastFlushMs = 0;
static unsigned long lastSweepMs = 0;
static bool staConnectedPrev = false;
static bool wifiScanRunning = false;
static bool apFailsafeActive = false;
static unsigned long staDisconnectedSinceMs = 0;
static File csvUploadFile;
static bool csvUploadOk = false;

static String deviceIdStr = "";
static String activeAdminToken = "";
static int loginFailCount = 0;
static unsigned long loginLockUntilMs = 0;
static unsigned long lastLedMs = 0;
static bool ledState = false;
static unsigned long bootPressStart = 0;
static bool bootPressed = false;
static uint64_t totalRxBytes = 0;
static uint64_t totalTxBytes = 0;
static uint32_t totalRevenue = 0;

// Dirty flags for flash-friendly LittleFS persistence
static bool sessionsDirty = false;
static bool trialsDirty = false;
static bool authLogDirty = false;

// ---------------- Data Structs ----------------
struct Config {
  String title = HS_PORTAL_TITLE_DEFAULT;
  String apSsid = HS_AP_SSID_DEFAULT;
  bool apEnabled = HS_DEFAULT_AP_ENABLED;
  bool apHidden = HS_DEFAULT_AP_HIDDEN;
  String logoMono = HS_LOGO_MONO_DEFAULT;
  String onlineBn = HS_ONLINE_LBL_BN_DEFAULT;
  String onlineEn = HS_ONLINE_LBL_EN_DEFAULT;
  String heroTag = HS_HERO_TAG_DEFAULT;
  String heroTitleBn = HS_HERO_TITLE_BN_DEFAULT;
  String heroTitleEn = HS_HERO_TITLE_EN_DEFAULT;
  String heroSubBn = HS_HERO_SUB_BN_DEFAULT;
  String heroSubEn = HS_HERO_SUB_EN_DEFAULT;
  String heroPrice = HS_HERO_PRICE_DEFAULT;
  String heroLblBn = HS_HERO_PRICE_LBL_BN;
  String heroLblEn = HS_HERO_PRICE_LBL_EN;
  String heroDurBn = HS_HERO_PRICE_DUR_BN;
  String heroDurEn = HS_HERO_PRICE_DUR_EN;
  String tickerBn = HS_TICKER_BN_DEFAULT;
  String tickerEn = HS_TICKER_EN_DEFAULT;
  String vTitleBn = HS_V_TITLE_BN_DEFAULT;
  String vTitleEn = HS_V_TITLE_EN_DEFAULT;
  String vSubBn = HS_V_SUB_BN_DEFAULT;
  String vSubEn = HS_V_SUB_EN_DEFAULT;
  String vPhBn = HS_V_PH_BN_DEFAULT;
  String vPhEn = HS_V_PH_EN_DEFAULT;
  String vBtnBn = HS_V_BTN_BN_DEFAULT;
  String vBtnEn = HS_V_BTN_EN_DEFAULT;
  String pHeadBn = HS_P_HEAD_BN_DEFAULT;
  String pHeadEn = HS_P_HEAD_EN_DEFAULT;
  String pHintBn = HS_P_HINT_BN_DEFAULT;
  String pHintEn = HS_P_HINT_EN_DEFAULT;
  String pBuyBn = HS_P_BUY_BN_DEFAULT;
  String pBuyEn = HS_P_BUY_EN_DEFAULT;
  String tTitleBn = HS_T_TITLE_BN_DEFAULT;
  String tTitleEn = HS_T_TITLE_EN_DEFAULT;
  String tSubBn = HS_T_SUB_BN_DEFAULT;
  String tSubEn = HS_T_SUB_EN_DEFAULT;
  String footerText = HS_FOOTER_TEXT_DEFAULT;
  String accent = HS_ACCENT_COLOR_DEFAULT;
  String redirectUrl = HS_REDIRECT_URL_DEFAULT;
  String ledConnectedMode = HS_LED_CONNECTED_DEFAULT;
  String adminPath = HS_ADMIN_PATH_DEFAULT;

  String staSsid = HS_STA_SSID_DEFAULT;
  String staPass = HS_STA_PASS_DEFAULT;
  String staIp = HS_STA_IP_STR_DEFAULT;
  String staGw = HS_STA_GW_STR_DEFAULT;
  String staMask = HS_STA_SUBNET_DEFAULT;
  String staDns = HS_STA_DNS_STR_DEFAULT;
  int leaseUnauth = HS_DHCP_LEASE_UNAUTH;
  int leaseAuth = HS_DHCP_LEASE_AUTH;

  // Salted SHA-256 Admin Credentials (no plaintext password saved)
  String adminSalt = "";
  String adminPassHash = "";

  String phone = HS_SUPPORT_PHONE_DEFAULT;
  String email = HS_EMAIL_DEFAULT;
  String web = HS_PORTFOLIO_URL_DEFAULT;
  String bkash = HS_BKASH_DEFAULT;
  String nagad = HS_NAGAD_DEFAULT;
  String rocket = HS_ROCKET_DEFAULT;
  String tgUser = HS_TELEGRAM_USER_DEFAULT;
  String tgToken = HS_TG_TOKEN_DEFAULT;
  String tgChat = HS_TG_CHAT_ID_DEFAULT;
  bool tgNotifyDev = HS_TG_NOTIFY_DEVICE;
  bool tgNotifyOrd = HS_TG_NOTIFY_ORDER;

  bool webhookEnabled = HS_WEBHOOK_ENABLED_DEFAULT;
  String webhookUrl = HS_WEBHOOK_URL_DEFAULT;
  String webhookSecret = HS_WEBHOOK_SECRET_DEFAULT;

  bool dhcpTakeover = HS_DEFAULT_DHCP_TAKEOVER;
  bool strictBlock = HS_DEFAULT_STRICT_BLOCK;
  bool naptEnabled = HS_DEFAULT_NAPT_ENABLED;
  bool antiVpn = HS_DEFAULT_ANTI_VPN;
  bool autoBl = HS_DEFAULT_AUTO_BL;
  bool showSpeed = HS_DEFAULT_SHOW_SPEED;
  bool trialEnabled = HS_DEFAULT_TRIAL_ENABLED;
  int trialMin = HS_DEFAULT_TRIAL_MIN;
  int trialDaily = HS_DEFAULT_TRIAL_DAILY;
  String allowDns = "";
  String allowDomains = HS_DEFAULT_ALLOW_DOMAINS;
  String blockedVpnDomains = HS_DEFAULT_BLOCKED_VPN_DOMAINS;
} cfg;

struct DeviceEntry {
  String mac;
  String ip;
  String name;
  String src;
  String voucher;
  uint32_t authExpireEpoch;
  uint32_t lastSeenSec;
  bool allowed;
  bool notified;
  bool epochPendingSync;
  bool expired;
  String expiredReason;
  String expiredCode;
};

struct Voucher {
  String code;
  int days;
  int hours;
  int mins;
  String speed;
  int price;
  bool used;
  String usedByMac;
  uint32_t expireEpoch;
  bool epochPendingSync;
};

struct PackageItem {
  String id;
  String name;
  int days;
  int hours;
  int mins;
  int price;
  String speed;
  int devices;
  bool visible;
};

struct OrderItem {
  String id;
  String pkgId;
  String pkgName;
  int price;
  String method;
  String phone;
  String trx;
  String mac;
  String status;
  String voucher;
  int64_t tgMsgId;
};

struct MacEntry {
  String mac;
  String name;
};

struct AuthLogEntry {
  String code;
  String mac;
  String mode;
};

struct TrialEntry {
  String mac;
  String dayKey;
  int count;
};

struct OrderRateEntry {
  String mac;
  String ip;
  String phone;
  uint32_t lastOrderSec;
};

// Async HTTP job (Telegram or Router Webhook)
struct HttpJob {
  uint8_t kind; // 0 = TG plain, 1 = Webhook, 2 = TG order inline, 3 = TG editMessageText, 4 = TG answerCallbackQuery
  char* payload;
};

struct TgActionJob {
  char callbackId[48];
  char orderId[20];
  int64_t msgId;
  bool approve;
};

// Async DNS Forwarding packets
struct DnsJob {
  uint32_t clientIp;
  uint16_t clientPort;
  uint16_t qLen;
  uint32_t upDnsIp;
  uint8_t pkt[512];
};

// Mini in-memory DNS Cache (32 entries, TTL-bounded)
struct DnsCacheEntry {
  bool valid;
  char host[64];
  uint8_t ip[4];
  uint32_t expireSec;
};

static const int DNS_CACHE_SIZE = 32;
static DnsCacheEntry dnsCache[DNS_CACHE_SIZE];
static int dnsCacheNext = 0;

static DeviceEntry devices[HS_MAX_DEVICES];
static int deviceCount = 0;
static Voucher vouchers[HS_MAX_VOUCHERS];
static int voucherCount = 0;
static PackageItem packages[HS_MAX_PACKAGES];
static int packageCount = 0;
static OrderItem orders[HS_MAX_ORDERS];
static int orderCount = 0;
static MacEntry whitelist[HS_MAX_WL];
static int wlCount = 0;
static MacEntry blacklist[HS_MAX_BL];
static int blCount = 0;
static AuthLogEntry authLog[HS_MAX_AUTHLOG];
static int authLogCount = 0;
static TrialEntry trials[HS_MAX_TRIALS];
static int trialCount = 0;
static OrderRateEntry orderRates[HS_MAX_ORDER_RATE];
static int orderRateNext = 0;

// ---------------- Time & Epoch Helpers ----------------
static void saveVouchers(); // forward decl

static uint32_t nowEpoch() {
  time_t t = time(nullptr);
  if (t > HS_MIN_VALID_NTP_EPOCH) {
    uint32_t realEp = (uint32_t)t;
    if (!ntpSynced) {
      // v2.2 FIX: ONLY adjust entries created offline (epochPendingSync or pre-2025 provisional epoch)
      uint32_t estNow = bootBaseEpoch + (millis() / 1000UL);
      int64_t delta = (int64_t)realEp - (int64_t)estNow;
      bool vChanged = false;
      for (int i = 0; i < deviceCount; i++) {
        if (devices[i].authExpireEpoch > 0 &&
            (devices[i].epochPendingSync || devices[i].authExpireEpoch < HS_MIN_VALID_NTP_EPOCH)) {
          int64_t adj = (int64_t)devices[i].authExpireEpoch + delta;
          devices[i].authExpireEpoch = (adj > 0) ? (uint32_t)adj : 0;
          devices[i].epochPendingSync = false;
          sessionsDirty = true;
        } else {
          devices[i].epochPendingSync = false;
        }
      }
      for (int i = 0; i < voucherCount; i++) {
        if (vouchers[i].used && vouchers[i].expireEpoch > 0 &&
            (vouchers[i].epochPendingSync || vouchers[i].expireEpoch < HS_MIN_VALID_NTP_EPOCH)) {
          int64_t adj = (int64_t)vouchers[i].expireEpoch + delta;
          vouchers[i].expireEpoch = (adj > 0) ? (uint32_t)adj : 0;
          vouchers[i].epochPendingSync = false;
          vChanged = true;
        } else {
          vouchers[i].epochPendingSync = false;
        }
      }
      ntpSynced = true;
      if (vChanged) saveVouchers();
    }
    if (realEp > lastKnownEpoch) lastKnownEpoch = realEp;
    return realEp;
  }
  uint32_t est = bootBaseEpoch + (millis() / 1000UL);
  if (est > lastKnownEpoch) lastKnownEpoch = est;
  return est;
}

static String todayDateStr() {
  time_t t = (time_t)nowEpoch();
  if (t > 1700000000) {
    struct tm tmBuf;
    localtime_r(&t, &tmBuf);
    char buf[20];
    snprintf(buf, sizeof(buf), "%02d-%02d-%04d", tmBuf.tm_mday, tmBuf.tm_mon + 1, tmBuf.tm_year + 1900);
    return String(buf);
  }
  return "Syncing NTP";
}

// ---------------- Crypto (Salted SHA-256) ----------------
static String sha256Hex(const String& input) {
  uint8_t hash[32];
  mbedtls_sha256_context ctx;
  mbedtls_sha256_init(&ctx);
  mbedtls_sha256_starts_ret(&ctx, 0);
  mbedtls_sha256_update_ret(&ctx, (const unsigned char*)input.c_str(), input.length());
  mbedtls_sha256_finish_ret(&ctx, hash);
  mbedtls_sha256_free(&ctx);
  char hex[65];
  for (int i = 0; i < 32; i++) snprintf(hex + i * 2, 3, "%02x", hash[i]);
  hex[64] = '\0';
  return String(hex);
}

static String randHex(int bytesLen = 8) {
  String s;
  s.reserve(bytesLen * 2);
  for (int i = 0; i < bytesLen; i++) {
    char b[3];
    snprintf(b, sizeof(b), "%02x", (unsigned)(esp_random() & 0xFF));
    s += b;
  }
  return s;
}

static bool hasAdminPassword() {
  return cfg.adminPassHash.length() == 64 && cfg.adminSalt.length() >= 8;
}

static void setAdminPassword(const String& plain) {
  cfg.adminSalt = randHex(8);
  cfg.adminPassHash = sha256Hex(cfg.adminSalt + ":" + plain);
}

static bool verifyAdminPassword(const String& plain) {
  if (!hasAdminPassword()) return false;
  return sha256Hex(cfg.adminSalt + ":" + plain) == cfg.adminPassHash;
}

// ---------------- String & MAC Helpers ----------------
static String normMac(const String& m) {
  String out = m; out.trim(); out.toUpperCase(); return out;
}

static String macToStr(const uint8_t* mac) {
  char buf[18];
  snprintf(buf, sizeof(buf), "%02X:%02X:%02X:%02X:%02X:%02X",
           mac[0], mac[1], mac[2], mac[3], mac[4], mac[5]);
  return String(buf);
}

static String randCode(const String& prefix, int len = 6) {
  const char chars[] = "ABCDEFGHJKLMNPQRSTUVWXYZ23456789";
  String s = prefix;
  for (int i = 0; i < len; i++) s += chars[esp_random() % (sizeof(chars) - 1)];
  return s;
}

static String randToken() {
  char buf[33];
  snprintf(buf, sizeof(buf), "%08X%08X%08X%08X", esp_random(), esp_random(), esp_random(), esp_random());
  return String(buf);
}

static bool isWhitelisted(const String& mac) {
  String m = normMac(mac);
  for (int i = 0; i < wlCount; i++) if (whitelist[i].mac == m) return true;
  return false;
}

static String getWlName(const String& mac) {
  String m = normMac(mac);
  for (int i = 0; i < wlCount; i++) if (whitelist[i].mac == m) return whitelist[i].name;
  return "";
}

static bool isBlacklisted(const String& mac) {
  String m = normMac(mac);
  for (int i = 0; i < blCount; i++) if (blacklist[i].mac == m) return true;
  return false;
}

static void addAuthLog(const String& code, const String& mac, const String& mode) {
  if (authLogCount < HS_MAX_AUTHLOG) {
    for (int i = authLogCount; i > 0; i--) authLog[i] = authLog[i - 1];
    authLogCount++;
  } else {
    for (int i = HS_MAX_AUTHLOG - 1; i > 0; i--) authLog[i] = authLog[i - 1];
  }
  authLog[0] = {code, mac, mode};
  authLogDirty = true;
}

// ---------------- Background HTTP Worker (Telegram + Router Webhook) ----------------
static void queueHttpJob(uint8_t kind, const String& jsonPayload) {
  if (!httpQueue) return;
  char* msg = (char*)malloc(jsonPayload.length() + 1);
  if (!msg) return;
  memcpy(msg, jsonPayload.c_str(), jsonPayload.length() + 1);
  HttpJob job = {kind, msg};
  if (xQueueSend(httpQueue, &job, 0) != pdTRUE) free(msg);
}

static void queueTelegram(const String& text) {
  if (cfg.tgToken.length() < 10 || cfg.tgChat.length() < 3) return;
  queueHttpJob(0, text);
}

static void queueWebhook(const String& event, const String& mac, const String& ip, const String& voucher = "", uint32_t remSec = 0) {
  if (!cfg.webhookEnabled || cfg.webhookUrl.length() < 8) return;
  JsonDocument doc;
  doc["event"] = event;
  doc["mac"] = mac;
  doc["ip"] = ip;
  doc["voucher"] = voucher;
  doc["remSec"] = remSec;
  doc["deviceId"] = deviceIdStr;
  doc["ts"] = nowEpoch();
  String body;
  serializeJson(doc, body);
  queueHttpJob(1, body);
}

static void queueTgOrderAlert(const String& orderId, const String& text) {
  if (cfg.tgToken.length() < 10 || cfg.tgChat.length() < 3) return;
  JsonDocument doc;
  doc["oid"] = orderId;
  doc["text"] = text;
  String body; serializeJson(doc, body);
  queueHttpJob(2, body);
}

static void queueTgEditMessage(int64_t msgId, const String& text) {
  if (msgId <= 0 || cfg.tgToken.length() < 10 || cfg.tgChat.length() < 3) return;
  JsonDocument doc;
  doc["mid"] = msgId;
  doc["text"] = text;
  String body; serializeJson(doc, body);
  queueHttpJob(3, body);
}

static void queueTgAnswerCallback(const char* callbackId, const String& text) {
  if (!callbackId || !callbackId[0] || cfg.tgToken.length() < 10) return;
  JsonDocument doc;
  doc["cid"] = callbackId;
  doc["text"] = text;
  String body; serializeJson(doc, body);
  queueHttpJob(4, body);
}

static void saveOrders(); // forward decl

static void setOrderTgMsgId(const String& oid, int64_t msgId) {
  if (msgId <= 0) return;
  for (int i = 0; i < orderCount; i++) {
    if (orders[i].id == oid) {
      orders[i].tgMsgId = msgId;
      saveOrders();
      return;
    }
  }
}

static void tgPostJson(const String& method, const String& body, String* outResp = nullptr) {
  WiFiClientSecure client;
  client.setInsecure();
  HTTPClient http;
  String url = "https://api.telegram.org/bot" + cfg.tgToken + "/" + method;
  if (http.begin(client, url)) {
    http.addHeader("Content-Type", "application/json");
    http.setTimeout(5000);
    int code = http.POST(body);
    if (outResp && code == 200) *outResp = http.getString();
    http.end();
  }
}

static void pollTelegramCallbacks() {
  if (WiFi.status() != WL_CONNECTED || cfg.tgToken.length() < 10 || cfg.tgChat.length() < 3 || !tgActionQueue) return;
  WiFiClientSecure client;
  client.setInsecure();
  HTTPClient http;
  String url = "https://api.telegram.org/bot" + cfg.tgToken + "/getUpdates?timeout=0&limit=5&allowed_updates=%5B%22callback_query%22%5D";
  if (tgUpdateOffset > 0) url += "&offset=" + String((long long)tgUpdateOffset);
  if (!http.begin(client, url)) return;
  http.setTimeout(4500);
  int code = http.GET();
  if (code == 200) {
    String resp = http.getString();
    JsonDocument doc;
    if (!deserializeJson(doc, resp) && doc["ok"].as<bool>()) {
      for (JsonObject upd : doc["result"].as<JsonArray>()) {
        int64_t uid = upd["update_id"] | (int64_t)0;
        if (uid >= tgUpdateOffset) tgUpdateOffset = uid + 1;
        JsonObject cb = upd["callback_query"];
        if (cb.isNull()) continue;
        String fromChat = cb["message"]["chat"]["id"].as<String>();
        // Security: accept clicks ONLY from configured admin chat_id
        if (fromChat != cfg.tgChat) continue;
        String data = cb["data"].as<String>();
        bool isOk = data.startsWith("ord_ok:");
        bool isNo = data.startsWith("ord_no:");
        if (!isOk && !isNo) continue;
        TgActionJob aj;
        memset(&aj, 0, sizeof(aj));
        strlcpy(aj.callbackId, cb["id"].as<String>().c_str(), sizeof(aj.callbackId));
        strlcpy(aj.orderId, data.substring(7).c_str(), sizeof(aj.orderId));
        aj.msgId = cb["message"]["message_id"] | (int64_t)0;
        aj.approve = isOk;
        xQueueSend(tgActionQueue, &aj, 0);
      }
    }
  }
  http.end();
}

static void httpWorkerTask(void* param) {
  HttpJob job;
  for (;;) {
    if (xQueueReceive(httpQueue, &job, pdMS_TO_TICKS(500)) == pdTRUE) {
      if (job.payload && WiFi.status() == WL_CONNECTED) {
        if (job.kind == 0 && cfg.tgToken.length() > 10 && cfg.tgChat.length() > 2) {
          JsonDocument doc; doc["chat_id"] = cfg.tgChat; doc["text"] = job.payload;
          String body; serializeJson(doc, body);
          tgPostJson("sendMessage", body);
        } else if (job.kind == 1 && cfg.webhookEnabled && cfg.webhookUrl.length() > 7) {
          HTTPClient http;
          if (cfg.webhookUrl.startsWith("https://")) {
            WiFiClientSecure client; client.setInsecure();
            if (http.begin(client, cfg.webhookUrl)) {
              http.addHeader("Content-Type", "application/json");
              if (cfg.webhookSecret.length()) http.addHeader("X-Webhook-Secret", cfg.webhookSecret);
              http.setTimeout(4000); http.POST(job.payload); http.end();
            }
          } else {
            WiFiClient client;
            if (http.begin(client, cfg.webhookUrl)) {
              http.addHeader("Content-Type", "application/json");
              if (cfg.webhookSecret.length()) http.addHeader("X-Webhook-Secret", cfg.webhookSecret);
              http.setTimeout(4000); http.POST(job.payload); http.end();
            }
          }
        } else if (job.kind == 2 && cfg.tgToken.length() > 10 && cfg.tgChat.length() > 2) {
          JsonDocument in;
          if (!deserializeJson(in, job.payload)) {
            String oid = in["oid"].as<String>();
            JsonDocument out;
            out["chat_id"] = cfg.tgChat;
            out["text"] = in["text"].as<String>();
            JsonArray kb = out["reply_markup"]["inline_keyboard"].to<JsonArray>();
            JsonArray row = kb.add<JsonArray>();
            JsonObject b1 = row.add<JsonObject>(); b1["text"] = "Confirm"; b1["callback_data"] = "ord_ok:" + oid;
            JsonObject b2 = row.add<JsonObject>(); b2["text"] = "Reject";  b2["callback_data"] = "ord_no:" + oid;
            String body, resp; serializeJson(out, body);
            tgPostJson("sendMessage", body, &resp);
            if (resp.length() > 0) {
              JsonDocument rdoc;
              if (!deserializeJson(rdoc, resp) && rdoc["ok"].as<bool>()) {
                int64_t mid = rdoc["result"]["message_id"] | (int64_t)0;
                if (mid > 0) setOrderTgMsgId(oid, mid);
              }
            }
          }
        } else if (job.kind == 3 && cfg.tgToken.length() > 10 && cfg.tgChat.length() > 2) {
          JsonDocument in;
          if (!deserializeJson(in, job.payload)) {
            JsonDocument out;
            out["chat_id"] = cfg.tgChat;
            out["message_id"] = in["mid"].as<int64_t>();
            out["text"] = in["text"].as<String>();
            String body; serializeJson(out, body);
            tgPostJson("editMessageText", body);
          }
        } else if (job.kind == 4 && cfg.tgToken.length() > 10) {
          JsonDocument in;
          if (!deserializeJson(in, job.payload)) {
            JsonDocument out;
            out["callback_query_id"] = in["cid"].as<String>();
            out["text"] = in["text"].as<String>();
            String body; serializeJson(out, body);
            tgPostJson("answerCallbackQuery", body);
          }
        }
      }
      if (job.payload) free(job.payload);
    } else {
      unsigned long now = millis();
      if (now - lastTgPollMs >= 5000UL) {
        lastTgPollMs = now;
        pollTelegramCallbacks();
      }
    }
  }
}

// ---------------- Non-Blocking FreeRTOS DNS Worker Task & Cache ----------------
static bool dnsCacheLookup(const String& host, uint8_t outIp[4]) {
  uint32_t now = millis() / 1000UL;
  for (int i = 0; i < DNS_CACHE_SIZE; i++) {
    if (dnsCache[i].valid && dnsCache[i].expireSec > now && host.equals(dnsCache[i].host)) {
      memcpy(outIp, dnsCache[i].ip, 4);
      return true;
    }
  }
  return false;
}

static void dnsCacheStore(const String& host, const uint8_t ip[4], uint32_t ttlSec = 60) {
  if (host.length() == 0 || host.length() >= 63) return;
  DnsCacheEntry& e = dnsCache[dnsCacheNext];
  dnsCacheNext = (dnsCacheNext + 1) % DNS_CACHE_SIZE;
  e.valid = true;
  strlcpy(e.host, host.c_str(), sizeof(e.host));
  memcpy(e.ip, ip, 4);
  e.expireSec = (millis() / 1000UL) + ttlSec;
}

static void dnsWorkerTask(void* param) {
  DnsJob req;
  for (;;) {
    if (xQueueReceive(dnsReqQueue, &req, portMAX_DELAY) == pdTRUE) {
      if (WiFi.status() != WL_CONNECTED) continue;
      IPAddress upDns(req.upDnsIp);
      WiFiUDP fwd;
      if (fwd.begin(0)) {
        fwd.beginPacket(upDns, 53);
        fwd.write(req.pkt, req.qLen);
        fwd.endPacket();
        unsigned long t0 = millis();
        while (millis() - t0 < 220) {
          int rlen = fwd.parsePacket();
          if (rlen > 0 && rlen <= 512) {
            DnsJob resp;
            resp.clientIp = req.clientIp;
            resp.clientPort = req.clientPort;
            resp.upDnsIp = req.upDnsIp;
            resp.qLen = fwd.read(resp.pkt, sizeof(resp.pkt));
            if (resp.qLen >= 12) {
              xQueueSend(dnsRespQueue, &resp, 0);
            }
            break;
          }
          vTaskDelay(pdMS_TO_TICKS(5));
        }
        fwd.stop();
      }
    }
  }
}

// ---------------- Persistence (LittleFS) ----------------
static void saveConfig() {
  JsonDocument doc;
  doc["title"] = cfg.title;
  doc["apSsid"] = cfg.apSsid;
  doc["apEnabled"] = cfg.apEnabled;
  doc["apHidden"] = cfg.apHidden;
  doc["logoMono"] = cfg.logoMono;
  doc["onlineBn"] = cfg.onlineBn; doc["onlineEn"] = cfg.onlineEn;
  doc["heroTag"] = cfg.heroTag;
  doc["heroTitleBn"] = cfg.heroTitleBn; doc["heroTitleEn"] = cfg.heroTitleEn;
  doc["heroSubBn"] = cfg.heroSubBn; doc["heroSubEn"] = cfg.heroSubEn;
  doc["heroPrice"] = cfg.heroPrice;
  doc["heroLblBn"] = cfg.heroLblBn; doc["heroLblEn"] = cfg.heroLblEn;
  doc["heroDurBn"] = cfg.heroDurBn; doc["heroDurEn"] = cfg.heroDurEn;
  doc["tickerBn"] = cfg.tickerBn; doc["tickerEn"] = cfg.tickerEn;
  doc["vTitleBn"] = cfg.vTitleBn; doc["vTitleEn"] = cfg.vTitleEn;
  doc["vSubBn"] = cfg.vSubBn; doc["vSubEn"] = cfg.vSubEn;
  doc["vPhBn"] = cfg.vPhBn; doc["vPhEn"] = cfg.vPhEn;
  doc["vBtnBn"] = cfg.vBtnBn; doc["vBtnEn"] = cfg.vBtnEn;
  doc["pHeadBn"] = cfg.pHeadBn; doc["pHeadEn"] = cfg.pHeadEn;
  doc["pHintBn"] = cfg.pHintBn; doc["pHintEn"] = cfg.pHintEn;
  doc["pBuyBn"] = cfg.pBuyBn; doc["pBuyEn"] = cfg.pBuyEn;
  doc["tTitleBn"] = cfg.tTitleBn; doc["tTitleEn"] = cfg.tTitleEn;
  doc["tSubBn"] = cfg.tSubBn; doc["tSubEn"] = cfg.tSubEn;
  doc["footerText"] = cfg.footerText; doc["accent"] = cfg.accent;
  doc["redirectUrl"] = cfg.redirectUrl; doc["ledConnectedMode"] = cfg.ledConnectedMode; doc["adminPath"] = cfg.adminPath; doc["adminPath"] = cfg.adminPath;

  doc["staSsid"] = cfg.staSsid; doc["staPass"] = cfg.staPass;
  doc["staIp"] = cfg.staIp; doc["staGw"] = cfg.staGw;
  doc["staMask"] = cfg.staMask; doc["staDns"] = cfg.staDns;
  doc["leaseUnauth"] = cfg.leaseUnauth; doc["leaseAuth"] = cfg.leaseAuth;

  // Store ONLY salted SHA-256 hash — never plaintext adminPass
  doc["adminSalt"] = cfg.adminSalt;
  doc["adminPassHash"] = cfg.adminPassHash;

  doc["phone"] = cfg.phone; doc["email"] = cfg.email; doc["web"] = cfg.web;
  doc["bkash"] = cfg.bkash; doc["nagad"] = cfg.nagad; doc["rocket"] = cfg.rocket;
  doc["tgUser"] = cfg.tgUser; doc["tgToken"] = cfg.tgToken; doc["tgChat"] = cfg.tgChat;
  doc["tgNotifyDev"] = cfg.tgNotifyDev; doc["tgNotifyOrd"] = cfg.tgNotifyOrd;

  doc["webhookEnabled"] = cfg.webhookEnabled;
  doc["webhookUrl"] = cfg.webhookUrl;
  doc["webhookSecret"] = cfg.webhookSecret;

  doc["dhcpTakeover"] = cfg.dhcpTakeover; doc["strictBlock"] = cfg.strictBlock;
  doc["naptEnabled"] = cfg.naptEnabled; doc["antiVpn"] = cfg.antiVpn;
  doc["autoBl"] = cfg.autoBl; doc["showSpeed"] = cfg.showSpeed;
  doc["trialEnabled"] = cfg.trialEnabled; doc["trialMin"] = cfg.trialMin; doc["trialDaily"] = cfg.trialDaily;
  doc["allowDns"] = cfg.allowDns; doc["allowDomains"] = cfg.allowDomains;
  doc["blockedVpnDomains"] = cfg.blockedVpnDomains;
  doc["revenue"] = totalRevenue;

  File f = LittleFS.open("/config.json", "w");
  if (f) { serializeJson(doc, f); f.close(); }
}

static void loadConfig() {
  File f = LittleFS.open("/config.json", "r");
  if (!f) {
    if (strlen(HS_INITIAL_ADMIN_PASS) >= 6) setAdminPassword(HS_INITIAL_ADMIN_PASS);
    saveConfig();
    return;
  }
  JsonDocument doc;
  bool migrated = false;
  if (!deserializeJson(doc, f)) {
    cfg.title = doc["title"] | HS_PORTAL_TITLE_DEFAULT;
    cfg.apSsid = doc["apSsid"] | HS_AP_SSID_DEFAULT;
    cfg.apEnabled = doc["apEnabled"] | HS_DEFAULT_AP_ENABLED;
    cfg.apHidden = doc["apHidden"] | HS_DEFAULT_AP_HIDDEN;
    cfg.logoMono = doc["logoMono"] | HS_LOGO_MONO_DEFAULT;
    cfg.onlineBn = doc["onlineBn"] | HS_ONLINE_LBL_BN_DEFAULT;
    cfg.onlineEn = doc["onlineEn"] | HS_ONLINE_LBL_EN_DEFAULT;
    cfg.heroTag = doc["heroTag"] | HS_HERO_TAG_DEFAULT;
    cfg.heroTitleBn = doc["heroTitleBn"] | HS_HERO_TITLE_BN_DEFAULT;
    cfg.heroTitleEn = doc["heroTitleEn"] | HS_HERO_TITLE_EN_DEFAULT;
    cfg.heroSubBn = doc["heroSubBn"] | HS_HERO_SUB_BN_DEFAULT;
    cfg.heroSubEn = doc["heroSubEn"] | HS_HERO_SUB_EN_DEFAULT;
    cfg.heroPrice = doc["heroPrice"] | HS_HERO_PRICE_DEFAULT;
    cfg.heroLblBn = doc["heroLblBn"] | HS_HERO_PRICE_LBL_BN;
    cfg.heroLblEn = doc["heroLblEn"] | HS_HERO_PRICE_LBL_EN;
    cfg.heroDurBn = doc["heroDurBn"] | HS_HERO_PRICE_DUR_BN;
    cfg.heroDurEn = doc["heroDurEn"] | HS_HERO_PRICE_DUR_EN;
    cfg.tickerBn = doc["tickerBn"] | HS_TICKER_BN_DEFAULT;
    cfg.tickerEn = doc["tickerEn"] | HS_TICKER_EN_DEFAULT;
    cfg.vTitleBn = doc["vTitleBn"] | HS_V_TITLE_BN_DEFAULT;
    cfg.vTitleEn = doc["vTitleEn"] | HS_V_TITLE_EN_DEFAULT;
    cfg.vSubBn = doc["vSubBn"] | HS_V_SUB_BN_DEFAULT;
    cfg.vSubEn = doc["vSubEn"] | HS_V_SUB_EN_DEFAULT;
    cfg.vPhBn = doc["vPhBn"] | HS_V_PH_BN_DEFAULT;
    cfg.vPhEn = doc["vPhEn"] | HS_V_PH_EN_DEFAULT;
    cfg.vBtnBn = doc["vBtnBn"] | HS_V_BTN_BN_DEFAULT;
    cfg.vBtnEn = doc["vBtnEn"] | HS_V_BTN_EN_DEFAULT;
    cfg.pHeadBn = doc["pHeadBn"] | HS_P_HEAD_BN_DEFAULT;
    cfg.pHeadEn = doc["pHeadEn"] | HS_P_HEAD_EN_DEFAULT;
    cfg.pHintBn = doc["pHintBn"] | HS_P_HINT_BN_DEFAULT;
    cfg.pHintEn = doc["pHintEn"] | HS_P_HINT_EN_DEFAULT;
    cfg.pBuyBn = doc["pBuyBn"] | HS_P_BUY_BN_DEFAULT;
    cfg.pBuyEn = doc["pBuyEn"] | HS_P_BUY_EN_DEFAULT;
    cfg.tTitleBn = doc["tTitleBn"] | HS_T_TITLE_BN_DEFAULT;
    cfg.tTitleEn = doc["tTitleEn"] | HS_T_TITLE_EN_DEFAULT;
    cfg.tSubBn = doc["tSubBn"] | HS_T_SUB_BN_DEFAULT;
    cfg.tSubEn = doc["tSubEn"] | HS_T_SUB_EN_DEFAULT;
    cfg.footerText = doc["footerText"] | HS_FOOTER_TEXT_DEFAULT;
    cfg.accent = doc["accent"] | HS_ACCENT_COLOR_DEFAULT;
    cfg.redirectUrl = doc["redirectUrl"] | HS_REDIRECT_URL_DEFAULT;
    cfg.ledConnectedMode = doc["ledConnectedMode"] | HS_LED_CONNECTED_DEFAULT;
    String ap = doc["adminPath"] | HS_ADMIN_PATH_DEFAULT;
    ap.trim();
    if (!ap.startsWith("/")) ap = "/" + ap;
    if (ap.length() < 2 || ap == "/" || ap.startsWith("/api")) ap = HS_ADMIN_PATH_DEFAULT;
    cfg.adminPath = ap;

    cfg.staSsid = doc["staSsid"] | HS_STA_SSID_DEFAULT;
    cfg.staPass = doc["staPass"] | HS_STA_PASS_DEFAULT;
    cfg.staIp = doc["staIp"] | HS_STA_IP_STR_DEFAULT;
    cfg.staGw = doc["staGw"] | HS_STA_GW_STR_DEFAULT;
    cfg.staMask = doc["staMask"] | HS_STA_SUBNET_DEFAULT;
    cfg.staDns = doc["staDns"] | HS_STA_DNS_STR_DEFAULT;
    cfg.leaseUnauth = constrain((int)(doc["leaseUnauth"] | HS_DHCP_LEASE_UNAUTH), 30, 600);
    cfg.leaseAuth = constrain((int)(doc["leaseAuth"] | HS_DHCP_LEASE_AUTH), 60, 3600);

    cfg.adminSalt = doc["adminSalt"] | "";
    cfg.adminPassHash = doc["adminPassHash"] | "";
    // Auto-migrate legacy plaintext adminPass -> salted SHA-256
    if (!hasAdminPassword() && doc["adminPass"].is<const char*>()) {
      String legacy = doc["adminPass"].as<String>();
      if (legacy.length() >= 6) {
        setAdminPassword(legacy);
        migrated = true;
      }
    }

    cfg.phone = doc["phone"] | HS_SUPPORT_PHONE_DEFAULT;
    cfg.email = doc["email"] | HS_EMAIL_DEFAULT;
    cfg.web = doc["web"] | HS_PORTFOLIO_URL_DEFAULT;
    cfg.bkash = doc["bkash"] | HS_BKASH_DEFAULT;
    cfg.nagad = doc["nagad"] | HS_NAGAD_DEFAULT;
    cfg.rocket = doc["rocket"] | HS_ROCKET_DEFAULT;
    cfg.tgUser = doc["tgUser"] | HS_TELEGRAM_USER_DEFAULT;
    cfg.tgToken = doc["tgToken"] | HS_TG_TOKEN_DEFAULT;
    cfg.tgChat = doc["tgChat"] | HS_TG_CHAT_ID_DEFAULT;
    cfg.tgNotifyDev = doc["tgNotifyDev"] | HS_TG_NOTIFY_DEVICE;
    cfg.tgNotifyOrd = doc["tgNotifyOrd"] | HS_TG_NOTIFY_ORDER;

    cfg.webhookEnabled = doc["webhookEnabled"] | HS_WEBHOOK_ENABLED_DEFAULT;
    cfg.webhookUrl = doc["webhookUrl"] | HS_WEBHOOK_URL_DEFAULT;
    cfg.webhookSecret = doc["webhookSecret"] | HS_WEBHOOK_SECRET_DEFAULT;

    cfg.dhcpTakeover = doc["dhcpTakeover"] | HS_DEFAULT_DHCP_TAKEOVER;
    cfg.strictBlock = doc["strictBlock"] | HS_DEFAULT_STRICT_BLOCK;
    cfg.naptEnabled = doc["naptEnabled"] | HS_DEFAULT_NAPT_ENABLED;
    cfg.antiVpn = doc["antiVpn"] | HS_DEFAULT_ANTI_VPN;
    cfg.autoBl = doc["autoBl"] | HS_DEFAULT_AUTO_BL;
    cfg.showSpeed = doc["showSpeed"] | HS_DEFAULT_SHOW_SPEED;
    cfg.trialEnabled = doc["trialEnabled"] | HS_DEFAULT_TRIAL_ENABLED;
    cfg.trialMin = doc["trialMin"] | HS_DEFAULT_TRIAL_MIN;
    cfg.trialDaily = doc["trialDaily"] | HS_DEFAULT_TRIAL_DAILY;
    cfg.allowDns = doc["allowDns"] | "";
    cfg.allowDomains = doc["allowDomains"] | HS_DEFAULT_ALLOW_DOMAINS;
    cfg.blockedVpnDomains = doc["blockedVpnDomains"] | HS_DEFAULT_BLOCKED_VPN_DOMAINS;
    totalRevenue = doc["revenue"] | 0;
  }
  f.close();
  if (migrated) saveConfig();
}

static void saveSessions() {
  JsonDocument doc;
  uint32_t ep = nowEpoch();
  doc["lastEpoch"] = ep;
  JsonArray arr = doc["devices"].to<JsonArray>();
  for (int i = 0; i < deviceCount; i++) {
    // v2.2 FIX: Persist ONLY active/authorized, named, or whitelisted devices (no `|| i < 40` bloat)
    if (devices[i].authExpireEpoch > ep || devices[i].name.length() > 0 || isWhitelisted(devices[i].mac) || devices[i].expired) {
      JsonObject o = arr.add<JsonObject>();
      o["m"] = devices[i].mac;
      o["ip"] = devices[i].ip;
      o["n"] = devices[i].name;
      o["s"] = devices[i].src;
      o["v"] = devices[i].voucher;
      o["e"] = devices[i].authExpireEpoch;
      o["rem"] = (devices[i].authExpireEpoch > ep) ? (devices[i].authExpireEpoch - ep) : 0;
      if (devices[i].epochPendingSync) o["p"] = true;
      if (devices[i].expired) {
        o["ex"] = true;
        o["er"] = devices[i].expiredReason;
        o["ec"] = devices[i].expiredCode;
      }
    }
  }
  File f = LittleFS.open("/sessions.json", "w");
  if (f) { serializeJson(doc, f); f.close(); }
  sessionsDirty = false;
}

static void loadSessions() {
  File f = LittleFS.open("/sessions.json", "r");
  if (!f) return;
  JsonDocument doc;
  if (!deserializeJson(doc, f)) {
    uint32_t savedEpoch = doc["lastEpoch"] | 1700000000UL;
    if (savedEpoch > lastKnownEpoch) { lastKnownEpoch = savedEpoch; bootBaseEpoch = savedEpoch; }
    deviceCount = 0;
    for (JsonObject o : doc["devices"].as<JsonArray>()) {
      if (deviceCount >= HS_MAX_DEVICES) break;
      String mac = normMac(o["m"].as<String>());
      if (mac.length() < 11) continue;
      uint32_t rem = o["rem"] | 0U;
      uint32_t expEp = o["e"] | 0U;
      // Preserve remaining duration accurately across reboots even before NTP sync
      if (rem > 0) expEp = lastKnownEpoch + rem;
      bool allowed = !isBlacklisted(mac) && (isWhitelisted(mac) || expEp > lastKnownEpoch);
      devices[deviceCount++] = {
        mac, o["ip"].as<String>(), o["n"].as<String>(),
        o["s"] | "Main Router", o["v"].as<String>(),
        expEp, 0, allowed, true, o["p"] | false,
        o["ex"] | false, o["er"].as<String>(), o["ec"].as<String>()
      };
    }
  }
  f.close();
}

static void saveTrials() {
  JsonDocument doc;
  JsonArray arr = doc.to<JsonArray>();
  for (int i = 0; i < trialCount; i++) {
    JsonObject o = arr.add<JsonObject>();
    o["m"] = trials[i].mac;
    o["d"] = trials[i].dayKey;
    o["c"] = trials[i].count;
  }
  File f = LittleFS.open("/trials.json", "w");
  if (f) { serializeJson(doc, f); f.close(); }
  trialsDirty = false;
}

static void loadTrials() {
  File f = LittleFS.open("/trials.json", "r");
  if (!f) return;
  JsonDocument doc;
  if (!deserializeJson(doc, f)) {
    trialCount = 0;
    for (JsonObject o : doc.as<JsonArray>()) {
      if (trialCount >= HS_MAX_TRIALS) break;
      trials[trialCount++] = {normMac(o["m"].as<String>()), o["d"].as<String>(), o["c"] | 0};
    }
  }
  f.close();
}

static void saveAuthLog() {
  JsonDocument doc;
  JsonArray arr = doc.to<JsonArray>();
  for (int i = 0; i < authLogCount; i++) {
    JsonObject o = arr.add<JsonObject>();
    o["c"] = authLog[i].code;
    o["m"] = authLog[i].mac;
    o["md"] = authLog[i].mode;
  }
  File f = LittleFS.open("/authlog.json", "w");
  if (f) { serializeJson(doc, f); f.close(); }
  authLogDirty = false;
}

static void loadAuthLog() {
  File f = LittleFS.open("/authlog.json", "r");
  if (!f) return;
  JsonDocument doc;
  if (!deserializeJson(doc, f)) {
    authLogCount = 0;
    for (JsonObject o : doc.as<JsonArray>()) {
      if (authLogCount >= HS_MAX_AUTHLOG) break;
      authLog[authLogCount++] = {o["c"].as<String>(), o["m"].as<String>(), o["md"].as<String>()};
    }
  }
  f.close();
}

static void flushDirtyData(bool force = false) {
  if (force || sessionsDirty) if (sessionsDirty) saveSessions();
  if (force || trialsDirty) if (trialsDirty) saveTrials();
  if (force || authLogDirty) if (authLogDirty) saveAuthLog();
}

static void saveVouchers() {
  JsonDocument doc; JsonArray arr = doc.to<JsonArray>();
  for (int i = 0; i < voucherCount; i++) {
    JsonObject o = arr.add<JsonObject>();
    o["c"] = vouchers[i].code; o["d"] = vouchers[i].days; o["h"] = vouchers[i].hours;
    o["m"] = vouchers[i].mins; o["s"] = vouchers[i].speed; o["p"] = vouchers[i].price;
    o["u"] = vouchers[i].used; o["mac"] = vouchers[i].usedByMac; o["exp"] = vouchers[i].expireEpoch;
    if (vouchers[i].epochPendingSync) o["p"] = true;
  }
  File f = LittleFS.open("/vouchers.json", "w");
  if (f) { serializeJson(doc, f); f.close(); }
}

static void loadVouchers() {
  File f = LittleFS.open("/vouchers.json", "r");
  if (!f) return;
  JsonDocument doc;
  if (!deserializeJson(doc, f)) {
    voucherCount = 0;
    for (JsonObject o : doc.as<JsonArray>()) {
      if (voucherCount >= HS_MAX_VOUCHERS) break;
      vouchers[voucherCount++] = {o["c"].as<String>(), o["d"] | 0, o["h"] | 0, o["m"] | 0, o["s"] | "Unlimited", o["p"] | 0, o["u"] | false, o["mac"].as<String>(), o["exp"] | 0U, o["p"] | false};
    }
  }
  f.close();
}

static void savePackages() {
  JsonDocument doc; JsonArray arr = doc.to<JsonArray>();
  for (int i = 0; i < packageCount; i++) {
    JsonObject o = arr.add<JsonObject>();
    o["id"] = packages[i].id; o["n"] = packages[i].name; o["d"] = packages[i].days;
    o["h"] = packages[i].hours; o["m"] = packages[i].mins; o["p"] = packages[i].price;
    o["s"] = packages[i].speed; o["dev"] = packages[i].devices; o["v"] = packages[i].visible;
  }
  File f = LittleFS.open("/packages.json", "w");
  if (f) { serializeJson(doc, f); f.close(); }
}

static void loadPackages() {
  File f = LittleFS.open("/packages.json", "r");
  if (!f) {
    packageCount = 4;
    packages[0] = {"p1", "1 Hour Express", 0, 1, 0, 10, "5 Mbps", 1, true};
    packages[1] = {"p2", "24 Hour Day Pass", 1, 0, 0, 30, "8 Mbps", 1, true};
    packages[2] = {"p3", "7 Day Weekly", 7, 0, 0, 70, "10 Mbps", 2, true};
    packages[3] = {"p4", "30 Day Monthly", 30, 0, 0, 150, "15 Mbps", 2, true};
    savePackages();
    return;
  }
  JsonDocument doc;
  if (!deserializeJson(doc, f)) {
    packageCount = 0;
    for (JsonObject o : doc.as<JsonArray>()) {
      if (packageCount >= HS_MAX_PACKAGES) break;
      packages[packageCount++] = {o["id"].as<String>(), o["n"].as<String>(), o["d"] | 0, o["h"] | 0, o["m"] | 0, o["p"] | 0, o["s"] | "Unlimited", o["dev"] | 1, o["v"] | true};
    }
  }
  f.close();
}

static void saveMacList(const char* path, MacEntry* arrPtr, int count) {
  JsonDocument doc; JsonArray arr = doc.to<JsonArray>();
  for (int i = 0; i < count; i++) { JsonObject o = arr.add<JsonObject>(); o["m"] = arrPtr[i].mac; o["n"] = arrPtr[i].name; }
  File f = LittleFS.open(path, "w");
  if (f) { serializeJson(doc, f); f.close(); }
}

static void loadMacList(const char* path, MacEntry* arrPtr, int& count, int maxN) {
  File f = LittleFS.open(path, "r");
  if (!f) return;
  JsonDocument doc;
  if (!deserializeJson(doc, f)) {
    count = 0;
    for (JsonObject o : doc.as<JsonArray>()) {
      if (count >= maxN) break;
      arrPtr[count++] = {normMac(o["m"].as<String>()), o["n"].as<String>()};
    }
  }
  f.close();
}

static void saveOrders() {
  JsonDocument doc; JsonArray arr = doc.to<JsonArray>();
  for (int i = 0; i < orderCount; i++) {
    JsonObject o = arr.add<JsonObject>();
    o["id"] = orders[i].id; o["pid"] = orders[i].pkgId; o["pn"] = orders[i].pkgName;
    o["p"] = orders[i].price; o["m"] = orders[i].method; o["ph"] = orders[i].phone;
    o["trx"] = orders[i].trx; o["mac"] = orders[i].mac; o["st"] = orders[i].status; o["v"] = orders[i].voucher; o["tgm"] = orders[i].tgMsgId;
  }
  File f = LittleFS.open("/orders.json", "w");
  if (f) { serializeJson(doc, f); f.close(); }
}

static void loadOrders() {
  File f = LittleFS.open("/orders.json", "r");
  if (!f) return;
  JsonDocument doc;
  if (!deserializeJson(doc, f)) {
    orderCount = 0;
    for (JsonObject o : doc.as<JsonArray>()) {
      if (orderCount >= HS_MAX_ORDERS) break;
      orders[orderCount++] = {o["id"].as<String>(), o["pid"].as<String>(), o["pn"].as<String>(), o["p"] | 0, o["m"].as<String>(), o["ph"].as<String>(), o["trx"].as<String>(), o["mac"].as<String>(), o["st"] | "pending", o["v"].as<String>(), o["tgm"] | (int64_t)0};
    }
  }
  f.close();
}

// ---------------- Safe Device Tracking (Never Evicts Paid/Whitelisted Users!) ----------------
static int findDeviceByMac(const String& mac) {
  String m = normMac(mac);
  for (int i = 0; i < deviceCount; i++) if (devices[i].mac == m) return i;
  return -1;
}

static int findDeviceByIp(const String& ip) {
  for (int i = 0; i < deviceCount; i++) if (devices[i].ip == ip) return i;
  return -1;
}

static void clearDuplicateIp(const String& ip, const String& keepMac) {
  if (ip.length() == 0) return;
  for (int i = 0; i < deviceCount; i++) {
    if (devices[i].mac != keepMac && devices[i].ip == ip) {
      devices[i].ip = "";
      sessionsDirty = true;
    }
  }
}

static int upsertDevice(const String& mac, const String& ip, const String& src, const String& name = "") {
  String m = normMac(mac);
  int idx = findDeviceByMac(m);
  uint32_t ep = nowEpoch();
  if (idx < 0) {
    if (deviceCount < HS_MAX_DEVICES) {
      idx = deviceCount++;
    } else {
      // STRICT EVICTION: Only evict oldest unauthorized & non-whitelisted device!
      int victim = -1;
      uint32_t oldest = UINT32_MAX;
      for (int i = 0; i < HS_MAX_DEVICES; i++) {
        bool protectedDev = isWhitelisted(devices[i].mac) || (devices[i].authExpireEpoch > ep && !isBlacklisted(devices[i].mac));
        if (!protectedDev && devices[i].lastSeenSec < oldest) {
          oldest = devices[i].lastSeenSec;
          victim = i;
        }
      }
      if (victim < 0) {
        // Every slot holds an active paid or whitelisted device — NEVER overwrite!
        Serial.println("[WARN] Device table full with active/whitelisted users; rejecting new slot.");
        return -1;
      }
      idx = victim;
    }
    devices[idx] = {m, ip, name, src, "", 0, millis() / 1000UL, false, false, false, false, "", ""};
    sessionsDirty = true;
    if (cfg.tgNotifyDev && m != "00:00:00:00:00:00" && !devices[idx].notified) {
      devices[idx].notified = true;
      queueTelegram("New Device Connected\nPortal: " + cfg.title + (name.length() ? ("\nName: " + name) : "") + "\nIP: " + ip + "\nMAC: " + m + "\nSource: " + src);
    }
  } else {
    if (ip.length() && devices[idx].ip != ip) { devices[idx].ip = ip; sessionsDirty = true; }
    devices[idx].src = src;
    if (name.length() > 0 && devices[idx].name.length() == 0) { devices[idx].name = name; sessionsDirty = true; }
    devices[idx].lastSeenSec = millis() / 1000UL;
  }
  if (ip.length() > 0) clearDuplicateIp(ip, m);
  if (isBlacklisted(m)) devices[idx].allowed = false;
  else if (isWhitelisted(m)) { devices[idx].allowed = true; if (!devices[idx].name.length()) devices[idx].name = getWlName(m); }
  else devices[idx].allowed = (devices[idx].authExpireEpoch > ep);
  return idx;
}

static bool isClientAllowedByIp(const String& ip, String& outMac) {
  int idx = findDeviceByIp(ip);
  if (idx >= 0) {
    outMac = devices[idx].mac;
    if (isBlacklisted(outMac)) return false;
    if (isWhitelisted(outMac)) return true;
    return devices[idx].authExpireEpoch > nowEpoch();
  }
  outMac = "IP:" + ip;
  return false;
}

static String resolveMacFromArp(IPAddress targetIp) {
  ip4_addr_t ip4;
  ip4.addr = (uint32_t)targetIp;
  struct eth_addr* ethRet = nullptr;
  const ip4_addr_t* ipRet = nullptr;
  for (struct netif* n = netif_list; n != nullptr; n = n->next) {
    if (netif_is_up(n) && etharp_find_addr(n, &ip4, &ethRet, &ipRet) >= 0 && ethRet != nullptr) {
      return macToStr(ethRet->addr);
    }
  }
  return "";
}

static String clientMacFromServer() {
  IPAddress cip = server.client().remoteIP();
  String ip = cip.toString();
  int idx = findDeviceByIp(ip);
  if (idx >= 0) return devices[idx].mac;
  wifi_sta_list_t staList;
  tcpip_adapter_sta_list_t adapterList;
  if (esp_wifi_ap_get_sta_list(&staList) == ESP_OK && tcpip_adapter_get_sta_list(&staList, &adapterList) == ESP_OK) {
    for (int i = 0; i < adapterList.num; i++) {
      IPAddress aip(adapterList.sta[i].ip.addr);
      if (aip.toString() == ip) {
        String mac = macToStr(adapterList.sta[i].mac);
        upsertDevice(mac, ip, "Hotspot AP");
        return mac;
      }
    }
  }
  // v2.3: Attempt real MAC resolution via lwIP ARP table for Main Router clients
  String arpMac = resolveMacFromArp(cip);
  if (arpMac.length() == 17) {
    upsertDevice(arpMac, ip, "Main Router");
    return arpMac;
  }
  return "IP-" + ip;
}

static void syncSoftApClients() {
  wifi_sta_list_t staList;
  tcpip_adapter_sta_list_t adapterList;
  if (esp_wifi_ap_get_sta_list(&staList) == ESP_OK && tcpip_adapter_get_sta_list(&staList, &adapterList) == ESP_OK) {
    for (int i = 0; i < adapterList.num; i++) {
      IPAddress aip(adapterList.sta[i].ip.addr);
      if (adapterList.sta[i].ip.addr != 0) upsertDevice(macToStr(adapterList.sta[i].mac), aip.toString(), "Hotspot AP");
    }
  }
}

// ---------------- Real DHCP IP Pool Allocator (.50–.249, Collision-Free) ----------------
static uint8_t allocatePoolOctet(const String& mac, IPAddress myIp, IPAddress gwIp) {
  String prefix = String(myIp[0]) + "." + String(myIp[1]) + "." + String(myIp[2]) + ".";
  int existing = findDeviceByMac(mac);
  if (existing >= 0 && devices[existing].ip.startsWith(prefix)) {
    IPAddress prev;
    if (prev.fromString(devices[existing].ip) && prev[3] >= HS_DHCP_POOL_START && prev[3] <= HS_DHCP_POOL_END &&
        prev[3] != myIp[3] && prev[3] != gwIp[3]) {
      return prev[3];
    }
  }
  // Scan pool for an IP not held by any other device
  static uint8_t nextHint = HS_DHCP_POOL_START;
  uint32_t nowSec = millis() / 1000UL;
  for (int tries = 0; tries < (HS_DHCP_POOL_END - HS_DHCP_POOL_START + 1); tries++) {
    uint8_t cand = nextHint++;
    if (nextHint > HS_DHCP_POOL_END) nextHint = HS_DHCP_POOL_START;
    if (cand == myIp[3] || cand == gwIp[3]) continue;
    String candStr = prefix + String(cand);
    bool used = false;
    for (int i = 0; i < deviceCount; i++) {
      if (devices[i].mac != mac && devices[i].ip == candStr) {
        if (devices[i].allowed || isWhitelisted(devices[i].mac) || (nowSec - devices[i].lastSeenSec < 600)) {
          used = true;
          break;
        }
      }
    }
    if (!used) return cand;
  }
  return HS_DHCP_POOL_END; // Fallback only if all 200 pool slots active
}

// ---------------- Smart Non-Blocking DNS Server (UDP :53) ----------------
static String parseDnsName(const uint8_t* buf, int len, int offset) {
  String name = ""; int pos = offset;
  while (pos < len && buf[pos] != 0) {
    int l = buf[pos++];
    if ((l & 0xC0) || pos + l > len) break;
    if (name.length() > 0) name += '.';
    for (int i = 0; i < l; i++) name += (char)tolower(buf[pos++]);
  }
  return name;
}

static bool matchCommaList(const String& list, const String& host) {
  String h = host; h.trim(); h.toLowerCase();
  while (h.endsWith(".")) h.remove(h.length() - 1);
  int start = 0;
  while (start < (int)list.length()) {
    int comma = list.indexOf(',', start);
    String pat = (comma >= 0) ? list.substring(start, comma) : list.substring(start);
    pat.trim(); pat.toLowerCase();
    if (pat.startsWith("*.")) pat = pat.substring(2);
    while (pat.endsWith(".")) pat.remove(pat.length() - 1);
    // v2.2 FIX: Exact domain or true subdomain match only (prevents over-blocking)
    if (pat.length() > 2 && (h.equals(pat) || h.endsWith("." + pat))) return true;
    if (comma < 0) break;
    start = comma + 1;
  }
  return false;
}

static bool isCaptiveProbeDomain(const String& host) {
  return host.indexOf("connectivitycheck") >= 0 || host.indexOf("clients3.google") >= 0 ||
         host.indexOf("captive.apple.com") >= 0 || host.indexOf("msftconnecttest") >= 0 ||
         host.indexOf("msftncsi") >= 0 || host.indexOf("detectportal.firefox") >= 0 ||
         host.indexOf("neverssl") >= 0;
}

static bool isVpnDomain(const String& host) {
  return matchCommaList(cfg.blockedVpnDomains, host);
}

static bool isWalledGarden(const String& host) {
  if (isCaptiveProbeDomain(host)) return false;
  return matchCommaList(cfg.allowDomains, host);
}

static void sendDnsAResponse(IPAddress clientIp, uint16_t clientPort, const uint8_t* req, int reqLen, const uint8_t ipBytes[4], uint32_t ttl = 10) {
  uint8_t resp[512];
  if (reqLen + 16 >= (int)sizeof(resp)) return;
  memcpy(resp, req, reqLen);
  resp[2] = 0x81; resp[3] = 0x80; resp[6] = 0x00; resp[7] = 0x01;
  resp[8] = 0x00; resp[9] = 0x00; resp[10] = 0x00; resp[11] = 0x00;
  int idx = reqLen;
  resp[idx++] = 0xC0; resp[idx++] = 0x0C;
  resp[idx++] = 0x00; resp[idx++] = 0x01; resp[idx++] = 0x00; resp[idx++] = 0x01;
  resp[idx++] = (ttl >> 24) & 0xFF; resp[idx++] = (ttl >> 16) & 0xFF;
  resp[idx++] = (ttl >> 8) & 0xFF; resp[idx++] = ttl & 0xFF;
  resp[idx++] = 0x00; resp[idx++] = 0x04;
  memcpy(&resp[idx], ipBytes, 4); idx += 4;
  dnsUdp.beginPacket(clientIp, clientPort);
  dnsUdp.write(resp, idx);
  dnsUdp.endPacket();
  totalTxBytes += idx;
}

static void drainDnsReplies() {
  DnsJob resp;
  while (dnsRespQueue && xQueueReceive(dnsRespQueue, &resp, 0) == pdTRUE) {
    // Parse first A record into mini cache if present
    String host = parseDnsName(resp.pkt, resp.qLen, 12);
    if (resp.qLen > 16 && (resp.pkt[6] << 8 | resp.pkt[7]) >= 1) {
      int p = 12;
      while (p < resp.qLen && resp.pkt[p] != 0) p += resp.pkt[p] + 1;
      p += 5; // null + qtype + qclass
      if (p + 16 <= resp.qLen && resp.pkt[p + 2] == 0 && resp.pkt[p + 3] == 1 && resp.pkt[p + 11] == 4) {
        dnsCacheStore(host, &resp.pkt[p + 12], 60);
      }
    }
    dnsUdp.beginPacket(IPAddress(resp.clientIp), resp.clientPort);
    dnsUdp.write(resp.pkt, resp.qLen);
    dnsUdp.endPacket();
    totalTxBytes += resp.qLen;
  }
}

static void handleDns() {
  // Always drain completed async replies first (never blocks!)
  drainDnsReplies();

  int pktLen = dnsUdp.parsePacket();
  if (pktLen < 12) return;
  uint8_t buf[512];
  int len = dnsUdp.read(buf, sizeof(buf));
  if (len < 12) return;
  totalRxBytes += len;

  IPAddress clientIp = dnsUdp.remoteIP();
  uint16_t clientPort = dnsUdp.remotePort();
  String host = parseDnsName(buf, len, 12);
  String mac;
  bool allowed = isClientAllowedByIp(clientIp.toString(), mac);
  bool onAp = (clientIp[0] == HS_AP_IP_A && clientIp[1] == HS_AP_IP_B && clientIp[2] == HS_AP_IP_C);
  IPAddress portalIp = onAp ? WiFi.softAPIP() : (WiFi.status() == WL_CONNECTED ? WiFi.localIP() : WiFi.softAPIP());

  bool blockVpn = cfg.antiVpn && isVpnDomain(host);
  if (blockVpn && cfg.autoBl && mac.indexOf(':') > 0 && !isWhitelisted(mac) && !isBlacklisted(mac) && blCount < HS_MAX_BL) {
    blacklist[blCount++] = {mac, "Auto VPN/DoH: " + host};
    saveMacList("/blacklist.json", blacklist, blCount);
    int di = findDeviceByMac(mac);
    if (di >= 0) { devices[di].allowed = false; devices[di].authExpireEpoch = 0; sessionsDirty = true; }
    queueWebhook("blacklist", mac, clientIp.toString());
  }

  bool hijack = isCaptiveProbeDomain(host) || (!allowed && !isWalledGarden(host)) || blockVpn;
  if (hijack) {
    uint8_t target[4] = {0, 0, 0, 0};
    if (!blockVpn) { target[0] = portalIp[0]; target[1] = portalIp[1]; target[2] = portalIp[2]; target[3] = portalIp[3]; }
    sendDnsAResponse(clientIp, clientPort, buf, len, target, 10);
  } else if (WiFi.status() == WL_CONNECTED) {
    // 1. Check fast in-memory DNS cache first (<1ms)
    uint8_t cachedIp[4];
    if (dnsCacheLookup(host, cachedIp)) {
      sendDnsAResponse(clientIp, clientPort, buf, len, cachedIp, 30);
      return;
    }
    // 2. Dispatch non-blocking upstream forwarding to FreeRTOS DNS worker task
    if (dnsReqQueue) {
      IPAddress upDns;
      if (!upDns.fromString(cfg.staDns)) upDns = IPAddress(8, 8, 8, 8);
      DnsJob job;
      job.clientIp = (uint32_t)clientIp;
      job.clientPort = clientPort;
      job.upDnsIp = (uint32_t)upDns;
      job.qLen = len;
      memcpy(job.pkt, buf, len);
      xQueueSend(dnsReqQueue, &job, 0);
    }
  }
}

// ---------------- Unified DHCP Takeover Server (UDP :67) ----------------
static void handleDhcp() {
  if (!cfg.dhcpTakeover || WiFi.status() != WL_CONNECTED) return;
  int pktLen = dhcpUdp.parsePacket();
  if (pktLen < 240) return;
  uint8_t buf[576];
  int len = dhcpUdp.read(buf, sizeof(buf));
  if (len < 240 || buf[0] != 1) return;

  uint8_t msgType = 0; String hostName = ""; int p = 240;
  while (p < len && buf[p] != 255) {
    uint8_t opt = buf[p++]; if (opt == 0) continue; if (p >= len) break;
    uint8_t olen = buf[p++]; if (p + olen > len) break;
    if (opt == 53 && olen == 1) msgType = buf[p];
    else if (opt == 12 && olen > 0) {
      hostName = "";
      int maxLen = min((int)olen, 32);
      for (int k = 0; k < maxLen; k++) {
        char c = (char)buf[p + k];
        if (c >= 32 && c <= 126) hostName += c;
      }
      hostName.trim();
    }
    p += olen;
  }
  if (msgType != 1 && msgType != 3) return;

  String mac = macToStr(&buf[28]);
  IPAddress myIp = WiFi.localIP();
  IPAddress gwIp; gwIp.fromString(cfg.staGw);
  IPAddress maskIp; maskIp.fromString(cfg.staMask);
  IPAddress upDns; if (!upDns.fromString(cfg.staDns)) upDns = IPAddress(8, 8, 8, 8);

  uint8_t lastOctet = allocatePoolOctet(mac, myIp, gwIp);
  IPAddress offerIp(myIp[0], myIp[1], myIp[2], lastOctet);
  int idx = upsertDevice(mac, offerIp.toString(), "Main Router", hostName);
  bool allowed = (idx >= 0) ? devices[idx].allowed : isWhitelisted(mac);

  uint8_t resp[340]; memset(resp, 0, sizeof(resp));
  resp[0] = 2; resp[1] = 1; resp[2] = 6;
  memcpy(&resp[4], &buf[4], 4);
  memcpy(&resp[16], &offerIp[0], 4);
  memcpy(&resp[20], &myIp[0], 4);
  memcpy(&resp[28], &buf[28], 16);
  resp[236] = 99; resp[237] = 130; resp[238] = 83; resp[239] = 99;

  int o = 240;
  resp[o++] = 53; resp[o++] = 1; resp[o++] = (msgType == 1) ? 2 : 5;
  resp[o++] = 54; resp[o++] = 4; memcpy(&resp[o], &myIp[0], 4); o += 4;
  uint32_t lease = allowed ? (uint32_t)cfg.leaseAuth : (uint32_t)cfg.leaseUnauth;
  resp[o++] = 51; resp[o++] = 4;
  resp[o++] = (lease >> 24) & 0xFF; resp[o++] = (lease >> 16) & 0xFF;
  resp[o++] = (lease >> 8) & 0xFF;  resp[o++] = lease & 0xFF;
  resp[o++] = 1; resp[o++] = 4; memcpy(&resp[o], &maskIp[0], 4); o += 4;
  IPAddress useGw = (allowed || !cfg.strictBlock) ? gwIp : myIp;
  resp[o++] = 3; resp[o++] = 4; memcpy(&resp[o], &useGw[0], 4); o += 4;
  IPAddress useDns = allowed ? upDns : myIp;
  resp[o++] = 6; resp[o++] = 4; memcpy(&resp[o], &useDns[0], 4); o += 4;
  if (!allowed) {
    String capUrl = "http://" + myIp.toString() + "/capport";
    resp[o++] = 114; resp[o++] = capUrl.length();
    memcpy(&resp[o], capUrl.c_str(), capUrl.length()); o += capUrl.length();
  }
  resp[o++] = 255;

  dhcpUdp.beginPacket(IPAddress(255, 255, 255, 255), 68);
  dhcpUdp.write(resp, o);
  dhcpUdp.endPacket();
}

// ---------------- Periodic Expiry Sweep ----------------
static void sweepExpiredSessions() {
  uint32_t ep = nowEpoch();
  for (int i = 0; i < deviceCount; i++) {
    if (devices[i].allowed && !isWhitelisted(devices[i].mac) && devices[i].authExpireEpoch > 0 && devices[i].authExpireEpoch <= ep) {
      devices[i].allowed = false;
      devices[i].authExpireEpoch = 0;
      devices[i].expired = true;
      devices[i].expiredCode = devices[i].voucher;
      devices[i].expiredReason = devices[i].voucher.startsWith("FREE-") ? "TRIAL" : "VOUCHER";
      sessionsDirty = true;
      queueWebhook("expire", devices[i].mac, devices[i].ip, devices[i].voucher, 0);
    }
  }
}

// ---------------- Auth Helper ----------------
static void sendSecurityHeaders() {
  server.sendHeader("Cache-Control", "no-store, no-cache, must-revalidate", true);
  server.sendHeader("Pragma", "no-cache", true);
  server.sendHeader("X-Content-Type-Options", "nosniff", true);
}

static bool checkAdminAuth() {
  String tok = server.header("X-Auth-Token");
  if (tok.length() > 0 && tok == activeAdminToken) return true;
  sendSecurityHeaders();
  server.send(401, "application/json", "{\"ok\":false,\"msg\":\"Unauthorized\"}");
  return false;
}

static void sendJson(JsonDocument& doc, int code = 200) {
  sendSecurityHeaders();
  String out; serializeJson(doc, out);
  server.send(code, "application/json", out);
}

static void setupWifi() {
  bool hasSta = (cfg.staSsid.length() > 0);
  bool runAp = cfg.apEnabled || !hasSta || apFailsafeActive;
  if (runAp) {
    WiFi.mode(hasSta ? WIFI_AP_STA : WIFI_AP);
    IPAddress apIp(HS_AP_IP_A, HS_AP_IP_B, HS_AP_IP_C, HS_AP_IP_D);
    IPAddress apMask(255, 255, 255, 0);
    WiFi.softAPConfig(apIp, apIp, apMask);
    WiFi.softAP(cfg.apSsid.c_str(), HS_AP_PASS_DEFAULT, HS_AP_CHANNEL, cfg.apHidden ? 1 : 0, HS_AP_MAX_CONN);
    Serial.printf("[WIFI] SoftAP ON | SSID: %s | Hidden: %d | Failsafe: %d\n", cfg.apSsid.c_str(), cfg.apHidden ? 1 : 0, apFailsafeActive ? 1 : 0);
  } else {
    WiFi.softAPdisconnect(true);
    WiFi.mode(WIFI_STA);
    Serial.println("[WIFI] SoftAP OFF | Running STA-only mode");
  }

  if (hasSta) {
    IPAddress sip, sgw, smask, sdns;
    if (sip.fromString(cfg.staIp) && sgw.fromString(cfg.staGw) && smask.fromString(cfg.staMask)) {
      if (!sdns.fromString(cfg.staDns)) sdns = IPAddress(8, 8, 8, 8);
      WiFi.config(sip, sgw, smask, sdns);
    }
    WiFi.begin(cfg.staSsid.c_str(), cfg.staPass.c_str());
    lastStaAttempt = millis();
  }
}

static void handlePortalRedirect() {
  String ip = server.client().remoteIP().toString();
  bool onAp = ip.startsWith("192.168.4.");
  String target = "http://" + (onAp ? WiFi.softAPIP().toString() : WiFi.localIP().toString()) + "/";
  server.sendHeader("Location", target, true);
  server.send(302, "text/plain", "");
}

// ---------------- CSV Export / Import Helpers ----------------
static String csvEscape(const String& s) {
  bool needQuote = (s.indexOf(',') >= 0 || s.indexOf('"') >= 0 || s.indexOf('\n') >= 0 || s.indexOf('\r') >= 0);
  if (!needQuote) return s;
  String out = "\"";
  for (size_t i = 0; i < s.length(); i++) {
    if (s[i] == '"') out += "\"\"";
    else out += s[i];
  }
  out += "\"";
  return out;
}

static int parseCsvLine(const String& line, String fields[], int maxFields) {
  int count = 0;
  size_t i = 0, len = line.length();
  while (count < maxFields) {
    String val = "";
    bool inQuotes = false;
    while (i < len && (line[i] == ' ' || line[i] == '\t')) i++;
    if (i < len && line[i] == '"') {
      inQuotes = true;
      i++;
      while (i < len) {
        if (line[i] == '"') {
          if (i + 1 < len && line[i + 1] == '"') { val += '"'; i += 2; }
          else { i++; break; }
        } else {
          val += line[i++];
        }
      }
      while (i < len && line[i] != ',') i++;
    } else {
      while (i < len && line[i] != ',') val += line[i++];
      val.trim();
    }
    fields[count++] = val;
    if (i < len && line[i] == ',') { i++; continue; }
    break;
  }
  return count;
}

// ---------------- Centralized Order Approve / Reject ----------------
static String fmtOrderDur(int d, int h, int m) {
  String s = "";
  if (d > 0) s += String(d) + "d ";
  if (h > 0) s += String(h) + "h ";
  if (m > 0) s += String(m) + "m";
  s.trim();
  return s.length() ? s : "1d";
}

static bool processOrderAction(const String& oid, bool approve, String& outStatusMsg, int64_t tgMsgOverride = 0) {
  for (int i = 0; i < orderCount; i++) {
    if (orders[i].id == oid) {
      if (orders[i].status != "pending") {
        outStatusMsg = "Already " + orders[i].status + " (" + oid + ")";
        return false;
      }
      int64_t mid = (tgMsgOverride > 0) ? tgMsgOverride : orders[i].tgMsgId;
      if (tgMsgOverride > 0 && orders[i].tgMsgId <= 0) orders[i].tgMsgId = tgMsgOverride;
      if (approve) {
        int d = 1, h = 0, m = 0; String spd = "Unlimited";
        for (int p = 0; p < packageCount; p++) {
          if (packages[p].id == orders[i].pkgId) {
            d = packages[p].days; h = packages[p].hours; m = packages[p].mins; spd = packages[p].speed; break;
          }
        }
        uint32_t durSec = (uint32_t)d * 86400UL + (uint32_t)h * 3600UL + (uint32_t)m * 60UL;
        if (durSec < 60) durSec = 3600;
        String vc = randCode("ORD-");
        uint32_t exp = nowEpoch() + durSec;
        if (voucherCount < HS_MAX_VOUCHERS) {
          vouchers[voucherCount++] = {vc, d, h, m, spd, orders[i].price, true, orders[i].mac, exp, !ntpSynced};
          saveVouchers();
        }
        int idx = upsertDevice(orders[i].mac, "", "Main Router");
        if (idx >= 0) {
          devices[idx].voucher = vc; devices[idx].authExpireEpoch = exp;
          devices[idx].epochPendingSync = !ntpSynced; devices[idx].allowed = true; devices[idx].expired = false; devices[idx].expiredReason = ""; devices[idx].expiredCode = "";
          queueWebhook("authorize", orders[i].mac, devices[idx].ip, vc, durSec);
        }
        orders[i].status = "approved"; orders[i].voucher = vc;
        totalRevenue += orders[i].price; saveConfig();
        addAuthLog(vc, orders[i].mac, "ORDER");
        sessionsDirty = true;
        flushDirtyData(true);
        saveOrders();
        outStatusMsg = "Confirmed! Voucher: " + vc;
        if (mid > 0) {
          String txt = "Order CONFIRMED\nID: " + oid +
                       "\nPlan: " + orders[i].pkgName + " (BDT " + String(orders[i].price) + ")" +
                       "\nVoucher: " + vc +
                       "\nDuration: " + fmtOrderDur(d, h, m) +
                       "\nPhone: " + orders[i].phone + " | TrxID: " + orders[i].trx +
                       "\nMAC: " + orders[i].mac;
          queueTgEditMessage(mid, txt);
        }
        return true;
      } else {
        orders[i].status = "rejected";
        saveOrders();
        outStatusMsg = "Rejected (" + oid + ")";
        if (mid > 0) {
          String txt = "Order REJECTED\nID: " + oid +
                       "\nPlan: " + orders[i].pkgName + " (BDT " + String(orders[i].price) + ")" +
                       "\nPhone: " + orders[i].phone + " | TrxID: " + orders[i].trx +
                       "\nMAC: " + orders[i].mac;
          queueTgEditMessage(mid, txt);
        }
        return true;
      }
    }
  }
  outStatusMsg = "Order not found";
  return false;
}

static String parseUaDeviceName(const String& ua) {
  if (ua.length() == 0) return "";
  if (ua.indexOf("iPhone") >= 0) return "iPhone";
  if (ua.indexOf("iPad") >= 0) return "iPad";
  if (ua.indexOf("Android") >= 0) return "Android Device";
  if (ua.indexOf("Windows") >= 0) return "Windows PC";
  if (ua.indexOf("Macintosh") >= 0 || ua.indexOf("Mac OS") >= 0) return "Mac";
  if (ua.indexOf("Linux") >= 0) return "Linux Device";
  return "";
}

static void applyUaNameIfEmpty(const String& mac) {
  int idx = findDeviceByMac(mac);
  if (idx < 0 || devices[idx].name.length() > 0) return;
  String guessed = parseUaDeviceName(server.header("User-Agent"));
  if (guessed.length() > 0) {
    devices[idx].name = guessed;
    sessionsDirty = true;
  }
}

// ---------------- HTTP Routes ----------------
static void setupRoutes() {
  const char* headerKeys[] = {"X-Auth-Token", "User-Agent"};
  server.collectHeaders(headerKeys, 2);

  server.on("/", HTTP_GET, []() {
    String m = clientMacFromServer();
    applyUaNameIfEmpty(m);
    sendSecurityHeaders();
    server.send_P(200, "text/html; charset=utf-8", PORTAL_HTML);
  });
  server.on(cfg.adminPath.c_str(), HTTP_GET, []() {
    sendSecurityHeaders();
    server.send_P(200, "text/html; charset=utf-8", ADMIN_HTML);
  });

  // OS Captive Probes
  server.on("/capport", HTTP_GET, []() {
    String mac; bool allowed = isClientAllowedByIp(server.client().remoteIP().toString(), mac);
    String ip = server.client().remoteIP().toString().startsWith("192.168.4.") ? WiFi.softAPIP().toString() : WiFi.localIP().toString();
    JsonDocument doc; doc["captive"] = !allowed; doc["user-portal-url"] = "http://" + ip + "/";
    sendJson(doc);
  });
  server.on("/generate_204", HTTP_GET, handlePortalRedirect);
  server.on("/gen_204", HTTP_GET, handlePortalRedirect);
  server.on("/hotspot-detect.html", HTTP_GET, handlePortalRedirect);
  server.on("/library/test/success.html", HTTP_GET, handlePortalRedirect);
  server.on("/connecttest.txt", HTTP_GET, handlePortalRedirect);
  server.on("/ncsi.txt", HTTP_GET, handlePortalRedirect);
  server.on("/redirect", HTTP_GET, handlePortalRedirect);

  // Public Portal APIs
  server.on("/api/portal/status", HTTP_GET, []() {
    String mac = clientMacFromServer();
    applyUaNameIfEmpty(mac);
    int idx = findDeviceByMac(mac);
    uint32_t ep = nowEpoch();
    bool wl = isWhitelisted(mac);
    bool auth = wl || (idx >= 0 && devices[idx].authExpireEpoch > ep);
    uint32_t rem = (idx >= 0 && devices[idx].authExpireEpoch > ep) ? (devices[idx].authExpireEpoch - ep) : 0;

    JsonDocument doc;
    doc["title"] = cfg.title;
    doc["redirectUrl"] = cfg.redirectUrl;
    doc["trialEnabled"] = cfg.trialEnabled;
    doc["trialMin"] = cfg.trialMin;
    doc["trialDaily"] = cfg.trialDaily;
    doc["showSpeed"] = cfg.showSpeed;
    doc["authorized"] = auth;
    doc["whitelisted"] = wl;
    doc["deviceName"] = getWlName(mac);
    doc["voucher"] = (idx >= 0) ? devices[idx].voucher : "";
    doc["remSec"] = rem;
    doc["expired"] = (!auth && idx >= 0 && devices[idx].expired);
    doc["expiredReason"] = (idx >= 0) ? devices[idx].expiredReason : "";
    doc["expiredCode"] = (idx >= 0) ? devices[idx].expiredCode : "";

    JsonObject ui = doc["ui"].to<JsonObject>();
    ui["logoMono"] = cfg.logoMono;
    ui["onlineBn"] = cfg.onlineBn; ui["onlineEn"] = cfg.onlineEn;
    ui["vTitleBn"] = cfg.vTitleBn; ui["vTitleEn"] = cfg.vTitleEn;
    ui["vSubBn"] = cfg.vSubBn; ui["vSubEn"] = cfg.vSubEn;
    ui["vPhBn"] = cfg.vPhBn; ui["vPhEn"] = cfg.vPhEn;
    ui["vBtnBn"] = cfg.vBtnBn; ui["vBtnEn"] = cfg.vBtnEn;
    ui["pHeadBn"] = cfg.pHeadBn; ui["pHeadEn"] = cfg.pHeadEn;
    ui["pHintBn"] = cfg.pHintBn; ui["pHintEn"] = cfg.pHintEn;
    ui["pBuyBn"] = cfg.pBuyBn; ui["pBuyEn"] = cfg.pBuyEn;
    ui["tTitleBn"] = cfg.tTitleBn; ui["tTitleEn"] = cfg.tTitleEn;
    ui["tSubBn"] = cfg.tSubBn; ui["tSubEn"] = cfg.tSubEn;
    ui["heroTag"] = cfg.heroTag;
    ui["heroTitleBn"] = cfg.heroTitleBn; ui["heroTitleEn"] = cfg.heroTitleEn;
    ui["heroSubBn"] = cfg.heroSubBn; ui["heroSubEn"] = cfg.heroSubEn;
    ui["heroPrice"] = cfg.heroPrice;
    ui["heroLblBn"] = cfg.heroLblBn; ui["heroLblEn"] = cfg.heroLblEn;
    ui["heroDurBn"] = cfg.heroDurBn; ui["heroDurEn"] = cfg.heroDurEn;
    ui["tickerBn"] = cfg.tickerBn; ui["tickerEn"] = cfg.tickerEn;
    ui["footerText"] = cfg.footerText;
    ui["accent"] = cfg.accent;

    JsonObject pay = doc["pay"].to<JsonObject>();
    pay["phone"] = cfg.phone; pay["email"] = cfg.email; pay["web"] = cfg.web;
    pay["bkash"] = cfg.bkash; pay["nagad"] = cfg.nagad; pay["rocket"] = cfg.rocket; pay["tg"] = cfg.tgUser;

    JsonArray arr = doc["packages"].to<JsonArray>();
    for (int i = 0; i < packageCount; i++) {
      JsonObject o = arr.add<JsonObject>();
      o["id"] = packages[i].id; o["name"] = packages[i].name;
      o["days"] = packages[i].days; o["hours"] = packages[i].hours; o["mins"] = packages[i].mins;
      o["price"] = packages[i].price; o["speed"] = packages[i].speed;
      o["devices"] = packages[i].devices; o["visible"] = packages[i].visible;
    }
    sendJson(doc);
  });

  server.on("/api/portal/device", HTTP_GET, []() {
    String ip = server.client().remoteIP().toString();
    String mac = clientMacFromServer();
    int idx = findDeviceByMac(mac);
    uint32_t ep = nowEpoch();
    bool allowed = isWhitelisted(mac) || (idx >= 0 && devices[idx].authExpireEpoch > ep);
    JsonDocument doc;
    doc["ip"] = ip; doc["mac"] = mac;
    doc["mode"] = cfg.dhcpTakeover ? "strict-lan" : "softap-napt";
    doc["wan"] = (WiFi.status() == WL_CONNECTED);
    doc["auth"] = allowed;
    doc["remSec"] = (idx >= 0 && devices[idx].authExpireEpoch > ep) ? (devices[idx].authExpireEpoch - ep) : 0;
    sendJson(doc);
  });

  server.on("/api/portal/redeem", HTTP_POST, []() {
    JsonDocument req; deserializeJson(req, server.arg("plain"));
    String code = normMac(req["code"].as<String>());
    String ip = server.client().remoteIP().toString();
    String mac = clientMacFromServer();
    if (isBlacklisted(mac)) { server.send(200, "application/json", "{\"ok\":false,\"msg\":\"Device is blacklisted\"}"); return; }
    uint32_t ep = nowEpoch();
    for (int i = 0; i < voucherCount; i++) {
      if (vouchers[i].code == code) {
        uint32_t durSec = (uint32_t)vouchers[i].days * 86400UL + (uint32_t)vouchers[i].hours * 3600UL + (uint32_t)vouchers[i].mins * 60UL;
        if (durSec < 60) durSec = 3600;
        if (!vouchers[i].used) {
          vouchers[i].used = true; vouchers[i].usedByMac = mac; vouchers[i].expireEpoch = ep + durSec;
          vouchers[i].epochPendingSync = !ntpSynced;
          totalRevenue += vouchers[i].price; saveVouchers(); saveConfig();
        } else if (vouchers[i].usedByMac != mac) {
          server.send(200, "application/json", "{\"ok\":false,\"msg\":\"Voucher already used on another device\"}"); return;
        }
        if (vouchers[i].expireEpoch <= ep) { server.send(200, "application/json", "{\"ok\":false,\"msg\":\"Voucher expired\"}"); return; }
        int idx = upsertDevice(mac, ip, ip.startsWith("192.168.4.") ? "Hotspot AP" : "Main Router");
        if (idx < 0) { server.send(200, "application/json", "{\"ok\":false,\"msg\":\"Max active user capacity reached\"}"); return; }
        devices[idx].voucher = code; devices[idx].authExpireEpoch = vouchers[i].expireEpoch; devices[idx].epochPendingSync = vouchers[i].epochPendingSync; devices[idx].allowed = true; devices[idx].expired = false; devices[idx].expiredReason = ""; devices[idx].expiredCode = "";
        addAuthLog(code, mac, "VOUCHER");
        sessionsDirty = true;
        flushDirtyData(true); // Immediate persistence on voucher redeem
        uint32_t rem = vouchers[i].expireEpoch - ep;
        queueWebhook("authorize", mac, ip, code, rem);
        JsonDocument res; res["ok"] = true; res["code"] = code; res["pkg"] = "Voucher Plan";
        res["remSec"] = rem; res["speed"] = vouchers[i].speed;
        sendJson(res); return;
      }
    }
    server.send(200, "application/json", "{\"ok\":false,\"msg\":\"Invalid voucher code\"}");
  });

  server.on("/api/portal/trial", HTTP_POST, []() {
    if (!cfg.trialEnabled || cfg.trialMin <= 0 || cfg.trialDaily <= 0) {
      server.send(200, "application/json", "{\"ok\":false,\"msg\":\"Free trial is currently disabled\"}"); return;
    }
    String ip = server.client().remoteIP().toString();
    String mac = clientMacFromServer();
    String day = todayDateStr();
    int ti = -1;
    for (int i = 0; i < trialCount; i++) if (trials[i].mac == mac) { ti = i; break; }
    if (ti < 0) {
      if (trialCount < HS_MAX_TRIALS) ti = trialCount++;
      else {
        // Reuse oldest day entry
        ti = 0;
        for (int i = 0; i < HS_MAX_TRIALS; i++) if (trials[i].dayKey != day) { ti = i; break; }
      }
      trials[ti] = {mac, day, 0};
    }
    if (trials[ti].dayKey != day) { trials[ti].dayKey = day; trials[ti].count = 0; }
    if (trials[ti].count >= cfg.trialDaily) { server.send(200, "application/json", "{\"ok\":false,\"msg\":\"Daily trial limit reached\"}"); return; }
    int idx = upsertDevice(mac, ip, ip.startsWith("192.168.4.") ? "Hotspot AP" : "Main Router");
    if (idx < 0) { server.send(200, "application/json", "{\"ok\":false,\"msg\":\"Max active user capacity reached\"}"); return; }
    trials[ti].count++;
    uint32_t durSec = (uint32_t)cfg.trialMin * 60UL;
    String code = randCode("FREE-");
    devices[idx].voucher = code; devices[idx].authExpireEpoch = nowEpoch() + durSec; devices[idx].epochPendingSync = !ntpSynced; devices[idx].allowed = true; devices[idx].expired = false; devices[idx].expiredReason = ""; devices[idx].expiredCode = "";
    addAuthLog(code, mac, "TRIAL");
    sessionsDirty = true; trialsDirty = true;
    flushDirtyData(true); // Immediate persistence on trial activation
    queueWebhook("authorize", mac, ip, code, durSec);
    JsonDocument res; res["ok"] = true; res["code"] = code; res["pkg"] = String(cfg.trialMin) + " Min Trial"; res["remSec"] = durSec;
    sendJson(res);
  });

  server.on("/api/portal/order", HTTP_POST, []() {
    sendSecurityHeaders();
    JsonDocument req;
    if (deserializeJson(req, server.arg("plain"))) {
      server.send(400, "application/json", "{\"ok\":false,\"msg\":\"Invalid request\"}");
      return;
    }
    String pkgId = req["pkgId"].as<String>();
    String method = req["method"].as<String>(); method.trim();
    String phone = req["phone"].as<String>(); phone.trim();
    String trx = req["trx"].as<String>(); trx.trim(); trx.toUpperCase();
    String ip = server.client().remoteIP().toString();
    String mac = clientMacFromServer();

    // Extract digits only from phone for validation
    String phoneDigits = "";
    for (size_t i = 0; i < phone.length(); i++) if (isdigit(phone[i])) phoneDigits += phone[i];
    bool isMobilePay = (method == "bKash" || method == "Nagad" || method == "Rocket");
    if (phoneDigits.length() < 10 || phoneDigits.length() > 14) {
      server.send(400, "application/json", "{\"ok\":false,\"msg\":\"Enter a valid mobile number (10-14 digits)\"}");
      return;
    }
    if (isMobilePay && trx.length() < 4) {
      server.send(400, "application/json", "{\"ok\":false,\"msg\":\"Enter a valid TrxID (min 4 characters)\"}");
      return;
    }

    // Global duplicate TrxID block (pending or approved)
    if (isMobilePay && trx.length() >= 4) {
      for (int i = 0; i < orderCount; i++) {
        if ((orders[i].status == "pending" || orders[i].status == "approved") && orders[i].trx.equalsIgnoreCase(trx)) {
          server.send(409, "application/json", "{\"ok\":false,\"msg\":\"This TrxID has already been submitted\"}");
          return;
        }
      }
    }

    // 5-minute (300s) anti-spam cooldown by MAC, IP, or Phone
    uint32_t nowSec = millis() / 1000UL;
    for (int i = 0; i < HS_MAX_ORDER_RATE; i++) {
      if (orderRates[i].lastOrderSec == 0) continue;
      uint32_t elapsed = nowSec - orderRates[i].lastOrderSec;
      if (elapsed < HS_ORDER_COOLDOWN_SEC) {
        bool sameMac = (mac.length() > 0 && orderRates[i].mac == mac);
        bool sameIp = (ip.length() > 0 && orderRates[i].ip == ip);
        bool samePh = (phoneDigits.length() >= 10 && orderRates[i].phone == phoneDigits);
        if (sameMac || sameIp || samePh) {
          uint32_t waitSec = HS_ORDER_COOLDOWN_SEC - elapsed;
          JsonDocument err;
          err["ok"] = false;
          err["retryAfter"] = waitSec;
          err["msg"] = "Please wait " + String(waitSec) + "s before submitting another order";
          sendJson(err, 429);
          return;
        }
      }
    }

    String pkgName = "Package"; int price = 0;
    for (int i = 0; i < packageCount; i++) if (packages[i].id == pkgId) { pkgName = packages[i].name; price = packages[i].price; break; }
    if (orderCount >= HS_MAX_ORDERS) { for (int i = 0; i < HS_MAX_ORDERS - 1; i++) orders[i] = orders[i + 1]; orderCount = HS_MAX_ORDERS - 1; }
    String oid = randCode("ORD-", 5);
    orders[orderCount++] = {oid, pkgId, pkgName, price, method, phoneDigits, trx, mac, "pending", "", 0};
    saveOrders();

    // Record rate-limit entry ONLY after valid accepted order
    orderRates[orderRateNext] = {mac, ip, phoneDigits, nowSec == 0 ? 1UL : nowSec};
    orderRateNext = (orderRateNext + 1) % HS_MAX_ORDER_RATE;

    if (cfg.tgNotifyOrd) queueTgOrderAlert(oid, "New Order!\nID: " + oid + "\nPlan: " + pkgName + " (BDT " + String(price) + ")\nMethod: " + method + "\nPhone: " + phoneDigits + "\nTrxID: " + trx + "\nMAC: " + mac);
    server.send(200, "application/json", "{\"ok\":true,\"id\":\"" + oid + "\"}");
  });

  // Admin Auth (Salted SHA-256 + Brute-Force Lockout)
  server.on("/api/admin/authinfo", HTTP_GET, []() {
    JsonDocument doc; doc["title"] = cfg.title; doc["firstRun"] = !hasAdminPassword();
    sendJson(doc);
  });

  server.on("/api/admin/login", HTTP_POST, []() {
    if (millis() < loginLockUntilMs) {
      unsigned long wait = (loginLockUntilMs - millis()) / 1000UL + 1;
      server.send(429, "application/json", "{\"ok\":false,\"msg\":\"Too many attempts. Wait " + String(wait) + "s\"}");
      return;
    }
    JsonDocument req; deserializeJson(req, server.arg("plain"));
    String p = req["password"].as<String>();
    if (!hasAdminPassword()) {
      if (p.length() < 6) { server.send(200, "application/json", "{\"ok\":false,\"msg\":\"Minimum 6 characters required\"}"); return; }
      setAdminPassword(p);
      saveConfig();
    }
    if (verifyAdminPassword(p)) {
      loginFailCount = 0;
      activeAdminToken = randToken();
      server.send(200, "application/json", "{\"ok\":true,\"token\":\"" + activeAdminToken + "\"}");
    } else {
      loginFailCount++;
      if (loginFailCount >= 5) {
        loginFailCount = 0;
        loginLockUntilMs = millis() + 60000UL;
        server.send(429, "application/json", "{\"ok\":false,\"msg\":\"Locked for 60s after 5 failed attempts\"}");
      } else {
        server.send(200, "application/json", "{\"ok\":false,\"msg\":\"Wrong password (" + String(loginFailCount) + "/5)\"}");
      }
    }
  });

  server.on("/api/admin/logout", HTTP_POST, []() { activeAdminToken = ""; server.send(200, "application/json", "{\"ok\":true}"); });

  // Admin Status
  server.on("/api/admin/status", HTTP_GET, []() {
    if (!checkAdminAuth()) return;
    syncSoftApClients();
    int vUsed = 0, vFree = 0, online = 0, pendingOrd = 0;
    uint32_t nowS = millis() / 1000UL;
    for (int i = 0; i < voucherCount; i++) if (vouchers[i].used) vUsed++; else vFree++;
    for (int i = 0; i < deviceCount; i++) if (devices[i].allowed || (devices[i].lastSeenSec > 0 && nowS - devices[i].lastSeenSec < 900)) online++;
    for (int i = 0; i < orderCount; i++) if (orders[i].status == "pending") pendingOrd++;
    JsonDocument doc;
    doc["title"] = cfg.title; doc["apSsid"] = cfg.apSsid; doc["staSsid"] = cfg.staSsid;
    doc["staIp"] = (WiFi.status() == WL_CONNECTED) ? WiFi.localIP().toString() : "";
    doc["wan"] = (WiFi.status() == WL_CONNECTED); doc["rssi"] = (WiFi.status() == WL_CONNECTED) ? WiFi.RSSI() : 0;
    doc["date"] = todayDateStr(); doc["deviceId"] = deviceIdStr; doc["revenue"] = totalRevenue;
    doc["uptime"] = (millis() - bootMillis) / 1000UL;
    doc["dhcpTakeover"] = cfg.dhcpTakeover; doc["strictBlock"] = cfg.strictBlock;
    doc["vTotal"] = voucherCount; doc["vUsed"] = vUsed; doc["vFree"] = vFree;
    doc["online"] = online; doc["pendingOrders"] = pendingOrd;
    doc["rxBytes"] = totalRxBytes; doc["txBytes"] = totalTxBytes;
    doc["cpu"] = constrain(12 + (online * 2), 10, 95); doc["freeHeap"] = ESP.getFreeHeap();
    doc["fsTotal"] = LittleFS.totalBytes(); doc["fsFree"] = LittleFS.totalBytes() - LittleFS.usedBytes();
    JsonArray al = doc["authLog"].to<JsonArray>();
    for (int i = 0; i < authLogCount; i++) { JsonObject o = al.add<JsonObject>(); o["code"] = authLog[i].code; o["mac"] = authLog[i].mac; o["mode"] = authLog[i].mode; }
    sendJson(doc);
  });

  server.on("/api/admin/authlog/clear", HTTP_POST, []() { if (!checkAdminAuth()) return; authLogCount = 0; authLogDirty = true; flushDirtyData(true); server.send(200, "application/json", "{\"ok\":true}"); });

  // Portal Live Editor Save
  server.on("/api/admin/portal/save", HTTP_POST, []() {
    if (!checkAdminAuth()) return;
    JsonDocument req; deserializeJson(req, server.arg("plain"));
    String oldSsid = cfg.apSsid;
    cfg.title = req["title"] | cfg.title;
    if (req["apSsid"].is<const char*>()) { String ns = req["apSsid"].as<String>(); ns.trim(); if (ns.length() > 0 && ns.length() <= 32) cfg.apSsid = ns; }
    cfg.logoMono = req["logoMono"] | cfg.logoMono;
    cfg.onlineBn = req["onlineBn"] | cfg.onlineBn; cfg.onlineEn = req["onlineEn"] | cfg.onlineEn;
    cfg.vTitleBn = req["vTitleBn"] | cfg.vTitleBn; cfg.vTitleEn = req["vTitleEn"] | cfg.vTitleEn;
    cfg.vSubBn = req["vSubBn"] | cfg.vSubBn; cfg.vSubEn = req["vSubEn"] | cfg.vSubEn;
    cfg.vPhBn = req["vPhBn"] | cfg.vPhBn; cfg.vPhEn = req["vPhEn"] | cfg.vPhEn;
    cfg.vBtnBn = req["vBtnBn"] | cfg.vBtnBn; cfg.vBtnEn = req["vBtnEn"] | cfg.vBtnEn;
    cfg.pHeadBn = req["pHeadBn"] | cfg.pHeadBn; cfg.pHeadEn = req["pHeadEn"] | cfg.pHeadEn;
    cfg.pHintBn = req["pHintBn"] | cfg.pHintBn; cfg.pHintEn = req["pHintEn"] | cfg.pHintEn;
    cfg.pBuyBn = req["pBuyBn"] | cfg.pBuyBn; cfg.pBuyEn = req["pBuyEn"] | cfg.pBuyEn;
    cfg.tTitleBn = req["tTitleBn"] | cfg.tTitleBn; cfg.tTitleEn = req["tTitleEn"] | cfg.tTitleEn;
    cfg.tSubBn = req["tSubBn"] | cfg.tSubBn; cfg.tSubEn = req["tSubEn"] | cfg.tSubEn;
    cfg.accent = req["accent"] | cfg.accent;
    cfg.heroTag = req["heroTag"] | cfg.heroTag;
    cfg.heroTitleBn = req["heroTitleBn"] | cfg.heroTitleBn; cfg.heroTitleEn = req["heroTitleEn"] | cfg.heroTitleEn;
    cfg.heroSubBn = req["heroSubBn"] | cfg.heroSubBn; cfg.heroSubEn = req["heroSubEn"] | cfg.heroSubEn;
    cfg.heroPrice = req["heroPrice"] | cfg.heroPrice;
    cfg.heroLblBn = req["heroLblBn"] | cfg.heroLblBn; cfg.heroLblEn = req["heroLblEn"] | cfg.heroLblEn;
    cfg.heroDurBn = req["heroDurBn"] | cfg.heroDurBn; cfg.heroDurEn = req["heroDurEn"] | cfg.heroDurEn;
    cfg.tickerBn = req["tickerBn"] | cfg.tickerBn; cfg.tickerEn = req["tickerEn"] | cfg.tickerEn;
    cfg.footerText = req["footerText"] | cfg.footerText;
    if (req["redirectUrl"].is<const char*>()) { String ru = req["redirectUrl"].as<String>(); ru.trim(); cfg.redirectUrl = ru.length() ? ru : HS_REDIRECT_URL_DEFAULT; }
    cfg.trialEnabled = req["trialEnabled"] | cfg.trialEnabled;
    cfg.trialMin = constrain((int)(req["trialMin"] | cfg.trialMin), 0, 1440);
    cfg.trialDaily = constrain((int)(req["trialDaily"] | cfg.trialDaily), 0, 20);
    cfg.showSpeed = req["showSpeed"] | cfg.showSpeed;
    saveConfig();
    if (cfg.apSsid != oldSsid) {
      server.send(200, "application/json", "{\"ok\":true,\"msg\":\"Portal saved! AP SSID updated live.\"}");
      delay(200); setupWifi();
    } else {
      server.send(200, "application/json", "{\"ok\":true,\"msg\":\"Portal changes published!\"}");
    }
  });

  // Devices
  server.on("/api/admin/devices", HTTP_GET, []() {
    if (!checkAdminAuth()) return; syncSoftApClients();
    int act = 0, wl = 0, blk = 0; JsonDocument doc; JsonArray arr = doc["devices"].to<JsonArray>(); uint32_t ep = nowEpoch();
    for (int i = 0; i < deviceCount; i++) {
      bool isWl = isWhitelisted(devices[i].mac), isBl = isBlacklisted(devices[i].mac);
      bool allow = !isBl && (isWl || devices[i].authExpireEpoch > ep);
      if (isWl) wl++; else if (allow) act++; else blk++;
      JsonObject o = arr.add<JsonObject>();
      o["mac"] = devices[i].mac; o["ip"] = devices[i].ip; o["name"] = devices[i].name;
      o["src"] = devices[i].src; o["voucher"] = devices[i].voucher;
      o["whitelisted"] = isWl; o["blacklisted"] = isBl; o["allowed"] = allow;
      o["remSec"] = (devices[i].authExpireEpoch > ep) ? (devices[i].authExpireEpoch - ep) : 0;
    }
    doc["total"] = deviceCount; doc["active"] = act; doc["wl"] = wl; doc["blocked"] = blk;
    sendJson(doc);
  });

  server.on("/api/admin/device/action", HTTP_POST, []() {
    if (!checkAdminAuth()) return;
    JsonDocument req; deserializeJson(req, server.arg("plain"));
    String mac = normMac(req["mac"].as<String>()), action = req["action"].as<String>();
    int idx = findDeviceByMac(mac);
    String ip = (idx >= 0) ? devices[idx].ip : "";
    if (action == "rename" && idx >= 0) { devices[idx].name = req["name"].as<String>(); sessionsDirty = true; }
    else if (action == "whitelist") {
      if (!isWhitelisted(mac) && wlCount < HS_MAX_WL) { whitelist[wlCount++] = {mac, (idx >= 0 && devices[idx].name.length()) ? devices[idx].name : "VIP Device"}; saveMacList("/whitelist.json", whitelist, wlCount); }
      if (idx >= 0) { devices[idx].allowed = true; sessionsDirty = true; }
      queueWebhook("whitelist", mac, ip);
    } else if (action == "blacklist") {
      if (!isBlacklisted(mac) && blCount < HS_MAX_BL) { blacklist[blCount++] = {mac, "Admin Blocked"}; saveMacList("/blacklist.json", blacklist, blCount); }
      if (idx >= 0) { devices[idx].allowed = false; devices[idx].authExpireEpoch = 0; sessionsDirty = true; }
      queueWebhook("blacklist", mac, ip);
    } else if (action == "unblacklist") {
      for (int i = 0; i < blCount; i++) if (blacklist[i].mac == mac) { for (int j = i; j < blCount - 1; j++) blacklist[j] = blacklist[j + 1]; blCount--; saveMacList("/blacklist.json", blacklist, blCount); break; }
    } else if (action == "revoke" && idx >= 0) {
      devices[idx].expired = true; devices[idx].expiredReason = "REVOKED"; devices[idx].expiredCode = devices[idx].voucher;
      devices[idx].authExpireEpoch = 0; devices[idx].allowed = false; devices[idx].voucher = ""; sessionsDirty = true;
      queueWebhook("revoke", mac, ip);
    }
    flushDirtyData(true);
    server.send(200, "application/json", "{\"ok\":true,\"msg\":\"Updated\"}");
  });


  // Devices CSV Export (Streaming, low RAM)
  server.on("/api/admin/devices/export", HTTP_GET, []() {
    if (!checkAdminAuth()) return;
    syncSoftApClients();
    uint32_t ep = nowEpoch();
    server.sendHeader("Content-Disposition", "attachment; filename=\"tnayem48_devices.csv\"");
    server.setContentLength(CONTENT_LENGTH_UNKNOWN);
    server.send(200, "text/csv; charset=utf-8", "");
    server.sendContent("mac,ip,name,src,voucher,remaining_sec,expire_epoch,whitelisted,blacklisted,trial_day,trial_count\n");
    for (int i = 0; i < deviceCount; i++) {
      uint32_t rem = (devices[i].authExpireEpoch > ep) ? (devices[i].authExpireEpoch - ep) : 0;
      String tDay = ""; int tCnt = 0;
      for (int t = 0; t < trialCount; t++) {
        if (trials[t].mac == devices[i].mac) { tDay = trials[t].dayKey; tCnt = trials[t].count; break; }
      }
      String row = csvEscape(devices[i].mac) + "," + csvEscape(devices[i].ip) + "," +
                   csvEscape(devices[i].name) + "," + csvEscape(devices[i].src) + "," +
                   csvEscape(devices[i].voucher) + "," + String(rem) + "," +
                   String(devices[i].authExpireEpoch) + "," +
                   (isWhitelisted(devices[i].mac) ? "1" : "0") + "," +
                   (isBlacklisted(devices[i].mac) ? "1" : "0") + "," +
                   csvEscape(tDay) + "," + String(tCnt) + "\n";
      server.sendContent(row);
    }
    server.sendContent("");
  });

  // Devices CSV Import (Streamed chunk-by-chunk to LittleFS, line-by-line parse)
  server.on("/api/admin/devices/import", HTTP_POST, []() {
    if (!checkAdminAuth()) { LittleFS.remove("/import_tmp.csv"); return; }
    if (!csvUploadOk) {
      server.send(400, "application/json", "{\"ok\":false,\"msg\":\"No valid CSV uploaded\"}");
      return;
    }
    File f = LittleFS.open("/import_tmp.csv", "r");
    if (!f) {
      server.send(500, "application/json", "{\"ok\":false,\"msg\":\"Failed to open uploaded CSV\"}");
      return;
    }
    uint32_t ep = nowEpoch();
    int imported = 0, updated = 0, skipped = 0;
    bool wlChanged = false, blChanged = false;
    String cols[11];
    while (f.available()) {
      String line = f.readStringUntil('\n');
      line.trim();
      if (line.length() == 0) continue;
      int n = parseCsvLine(line, cols, 11);
      if (n < 1) { skipped++; continue; }
      String mac = normMac(cols[0]);
      if (mac == "MAC" || mac.length() < 11) { if (mac != "MAC") skipped++; continue; }

      String ip = (n > 1) ? cols[1] : "";
      String name = (n > 2) ? cols[2] : "";
      String src = (n > 3 && cols[3].length()) ? cols[3] : "Main Router";
      String voucher = (n > 4) ? cols[4] : "";
      uint32_t remSec = (n > 5) ? (uint32_t)strtoul(cols[5].c_str(), nullptr, 10) : 0;
      uint32_t expEp = (n > 6) ? (uint32_t)strtoul(cols[6].c_str(), nullptr, 10) : 0;
      bool isWl = (n > 7) && (cols[7] == "1" || cols[7].equalsIgnoreCase("true"));
      bool isBl = (n > 8) && (cols[8] == "1" || cols[8].equalsIgnoreCase("true"));
      String tDay = (n > 9) ? cols[9] : "";
      int tCnt = (n > 10) ? cols[10].toInt() : 0;

      if (isWl && !isWhitelisted(mac) && wlCount < HS_MAX_WL) {
        whitelist[wlCount++] = {mac, name.length() ? name : "VIP Device"};
        wlChanged = true;
      }
      if (isBl && !isBlacklisted(mac) && blCount < HS_MAX_BL) {
        blacklist[blCount++] = {mac, "CSV Import"};
        blChanged = true;
      }

      bool existed = (findDeviceByMac(mac) >= 0);
      int idx = upsertDevice(mac, ip, src, name);
      if (idx >= 0) {
        if (name.length() > 0) devices[idx].name = name;
        if (voucher.length() > 0) devices[idx].voucher = voucher;
        uint32_t newExp = 0;
        if (remSec > 0) newExp = ep + remSec;
        else if (expEp > ep) newExp = expEp;
        // Protect active paid users from accidental shorter overwrite
        if (newExp > devices[idx].authExpireEpoch) {
          devices[idx].authExpireEpoch = newExp;
          devices[idx].epochPendingSync = !ntpSynced;
        }
        devices[idx].allowed = !isBlacklisted(mac) && (isWhitelisted(mac) || devices[idx].authExpireEpoch > ep);
        sessionsDirty = true;
        if (existed) updated++; else imported++;
      } else {
        skipped++;
      }

      if (tDay.length() > 0 && tCnt >= 0) {
        int ti = -1;
        for (int t = 0; t < trialCount; t++) if (trials[t].mac == mac) { ti = t; break; }
        if (ti < 0 && trialCount < HS_MAX_TRIALS) ti = trialCount++;
        if (ti >= 0) { trials[ti] = {mac, tDay, tCnt}; trialsDirty = true; }
      }
    }
    f.close();
    LittleFS.remove("/import_tmp.csv");
    if (wlChanged) saveMacList("/whitelist.json", whitelist, wlCount);
    if (blChanged) saveMacList("/blacklist.json", blacklist, blCount);
    flushDirtyData(true);
    JsonDocument res;
    res["ok"] = true;
    res["imported"] = imported;
    res["updated"] = updated;
    res["skipped"] = skipped;
    res["msg"] = "CSV Imported: " + String(imported) + " new, " + String(updated) + " updated";
    sendJson(res);
  }, []() {
    HTTPUpload& upload = server.upload();
    if (upload.status == UPLOAD_FILE_START) {
      csvUploadOk = false;
      csvUploadFile = LittleFS.open("/import_tmp.csv", "w");
    } else if (upload.status == UPLOAD_FILE_WRITE) {
      if (csvUploadFile && upload.totalSize < 65536) {
        csvUploadFile.write(upload.buf, upload.currentSize);
      }
    } else if (upload.status == UPLOAD_FILE_END) {
      if (csvUploadFile) { csvUploadFile.close(); csvUploadOk = (upload.totalSize > 0); }
    } else if (upload.status == UPLOAD_FILE_ABORTED) {
      if (csvUploadFile) csvUploadFile.close();
      LittleFS.remove("/import_tmp.csv");
      csvUploadOk = false;
    }
  });

  // Vouchers
  server.on("/api/admin/vouchers", HTTP_GET, []() {
    if (!checkAdminAuth()) return;
    JsonDocument doc; JsonArray arr = doc["vouchers"].to<JsonArray>();
    for (int i = 0; i < voucherCount; i++) {
      JsonObject o = arr.add<JsonObject>();
      o["code"] = vouchers[i].code; o["days"] = vouchers[i].days; o["hours"] = vouchers[i].hours;
      o["mins"] = vouchers[i].mins; o["speed"] = vouchers[i].speed; o["price"] = vouchers[i].price; o["used"] = vouchers[i].used;
    }
    sendJson(doc);
  });
  server.on("/api/admin/voucher/create", HTTP_POST, []() {
    if (!checkAdminAuth()) return;
    if (voucherCount >= HS_MAX_VOUCHERS) { server.send(200, "application/json", "{\"ok\":false,\"msg\":\"Voucher limit reached\"}"); return; }
    JsonDocument req; deserializeJson(req, server.arg("plain"));
    String code = normMac(req["code"].as<String>()); if (code.length() == 0) code = randCode("TNX-");
    vouchers[voucherCount++] = {code, req["days"] | 0, req["hours"] | 0, req["mins"] | 0, req["speed"] | "Unlimited", req["price"] | 0, false, "", 0, false};
    saveVouchers(); server.send(200, "application/json", "{\"ok\":true,\"code\":\"" + code + "\"}");
  });
  server.on("/api/admin/voucher/bulk", HTTP_POST, []() {
    if (!checkAdminAuth()) return;
    JsonDocument req; deserializeJson(req, server.arg("plain"));
    int cnt = constrain((int)(req["count"] | 5), 1, 50), created = 0; String pref = req["prefix"] | "TNX-";
    for (int i = 0; i < cnt && voucherCount < HS_MAX_VOUCHERS; i++) {
      vouchers[voucherCount++] = {randCode(pref), req["days"] | 0, req["hours"] | 0, req["mins"] | 0, req["speed"] | "Unlimited", req["price"] | 0, false, "", 0, false}; created++;
    }
    saveVouchers(); server.send(200, "application/json", "{\"ok\":true,\"created\":" + String(created) + "}");
  });
  server.on("/api/admin/voucher/delete", HTTP_POST, []() {
    if (!checkAdminAuth()) return;
    JsonDocument req; deserializeJson(req, server.arg("plain")); String code = normMac(req["code"].as<String>());
    for (int i = 0; i < voucherCount; i++) if (vouchers[i].code == code) { for (int j = i; j < voucherCount - 1; j++) vouchers[j] = vouchers[j + 1]; voucherCount--; saveVouchers(); break; }
    server.send(200, "application/json", "{\"ok\":true}");
  });

  // Orders (Approve ALWAYS upserts device session even if not currently in devices[])
  server.on("/api/admin/orders", HTTP_GET, []() {
    if (!checkAdminAuth()) return;
    JsonDocument doc; JsonArray arr = doc["orders"].to<JsonArray>();
    for (int i = orderCount - 1; i >= 0; i--) {
      JsonObject o = arr.add<JsonObject>();
      o["id"] = orders[i].id; o["pkgName"] = orders[i].pkgName; o["price"] = orders[i].price;
      o["method"] = orders[i].method; o["phone"] = orders[i].phone; o["trx"] = orders[i].trx;
      o["mac"] = orders[i].mac; o["status"] = orders[i].status; o["voucher"] = orders[i].voucher;
    }
    sendJson(doc);
  });
  server.on("/api/admin/order/action", HTTP_POST, []() {
    if (!checkAdminAuth()) return;
    JsonDocument req; deserializeJson(req, server.arg("plain"));
    String oid = req["id"].as<String>(), act = req["action"].as<String>();
    String msg;
    bool ok = processOrderAction(oid, act == "approve", msg);
    JsonDocument res; res["ok"] = ok; res["msg"] = msg;
    sendJson(res);
  });

  // Packages (Add & Edit)
  server.on("/api/admin/packages", HTTP_GET, []() {
    if (!checkAdminAuth()) return;
    JsonDocument doc; JsonArray arr = doc["packages"].to<JsonArray>();
    for (int i = 0; i < packageCount; i++) {
      JsonObject o = arr.add<JsonObject>();
      o["id"] = packages[i].id; o["name"] = packages[i].name; o["days"] = packages[i].days;
      o["hours"] = packages[i].hours; o["mins"] = packages[i].mins; o["price"] = packages[i].price;
      o["speed"] = packages[i].speed; o["devices"] = packages[i].devices; o["visible"] = packages[i].visible;
    }
    sendJson(doc);
  });
  server.on("/api/admin/package/save", HTTP_POST, []() {
    if (!checkAdminAuth()) return;
    JsonDocument req; deserializeJson(req, server.arg("plain"));
    String id = req["id"].as<String>();
    if (id.length() > 0) {
      for (int i = 0; i < packageCount; i++) {
        if (packages[i].id == id) {
          packages[i].name = req["name"] | packages[i].name;
          packages[i].days = req["days"] | packages[i].days;
          packages[i].hours = req["hours"] | packages[i].hours;
          packages[i].mins = req["mins"] | packages[i].mins;
          packages[i].price = req["price"] | packages[i].price;
          packages[i].speed = req["speed"] | packages[i].speed;
          packages[i].devices = req["devices"] | packages[i].devices;
          packages[i].visible = req["visible"] | true;
          savePackages();
          server.send(200, "application/json", "{\"ok\":true}"); return;
        }
      }
    }
    if (packageCount >= HS_MAX_PACKAGES) { server.send(200, "application/json", "{\"ok\":false,\"msg\":\"Max packages\"}"); return; }
    packages[packageCount++] = {randCode("P", 4), req["name"].as<String>(), req["days"] | 0, req["hours"] | 0, req["mins"] | 0, req["price"] | 10, req["speed"] | "Unlimited", req["devices"] | 1, req["visible"] | true};
    savePackages(); server.send(200, "application/json", "{\"ok\":true}");
  });
  server.on("/api/admin/package/delete", HTTP_POST, []() {
    if (!checkAdminAuth()) return;
    JsonDocument req; deserializeJson(req, server.arg("plain")); String id = req["id"].as<String>();
    for (int i = 0; i < packageCount; i++) if (packages[i].id == id) { for (int j = i; j < packageCount - 1; j++) packages[j] = packages[j + 1]; packageCount--; savePackages(); break; }
    server.send(200, "application/json", "{\"ok\":true}");
  });

  // Whitelist / Blacklist / Allowlist / Blocked DoH+VPN Domains
  server.on("/api/admin/whitelist", HTTP_GET, []() { if (!checkAdminAuth()) return; JsonDocument doc; JsonArray arr = doc["items"].to<JsonArray>(); for (int i = 0; i < wlCount; i++) { JsonObject o = arr.add<JsonObject>(); o["mac"] = whitelist[i].mac; o["name"] = whitelist[i].name; } sendJson(doc); });
  server.on("/api/admin/whitelist/add", HTTP_POST, []() { if (!checkAdminAuth()) return; JsonDocument req; deserializeJson(req, server.arg("plain")); String mac = normMac(req["mac"].as<String>()); if (mac.length() >= 11 && wlCount < HS_MAX_WL && !isWhitelisted(mac)) { whitelist[wlCount++] = {mac, req["name"] | "IoT Device"}; saveMacList("/whitelist.json", whitelist, wlCount); sessionsDirty = true; } server.send(200, "application/json", "{\"ok\":true}"); });
  server.on("/api/admin/whitelist/delete", HTTP_POST, []() { if (!checkAdminAuth()) return; JsonDocument req; deserializeJson(req, server.arg("plain")); String mac = normMac(req["mac"].as<String>()); for (int i = 0; i < wlCount; i++) if (whitelist[i].mac == mac) { for (int j = i; j < wlCount - 1; j++) whitelist[j] = whitelist[j + 1]; wlCount--; saveMacList("/whitelist.json", whitelist, wlCount); sessionsDirty = true; break; } server.send(200, "application/json", "{\"ok\":true}"); });
  server.on("/api/admin/blacklist", HTTP_GET, []() { if (!checkAdminAuth()) return; JsonDocument doc; JsonArray arr = doc["items"].to<JsonArray>(); for (int i = 0; i < blCount; i++) { JsonObject o = arr.add<JsonObject>(); o["mac"] = blacklist[i].mac; o["reason"] = blacklist[i].name; } sendJson(doc); });
  server.on("/api/admin/blacklist/add", HTTP_POST, []() { if (!checkAdminAuth()) return; JsonDocument req; deserializeJson(req, server.arg("plain")); String mac = normMac(req["mac"].as<String>()); if (mac.length() >= 11 && blCount < HS_MAX_BL && !isBlacklisted(mac)) { blacklist[blCount++] = {mac, req["reason"] | "Manual"}; saveMacList("/blacklist.json", blacklist, blCount); int di = findDeviceByMac(mac); if (di >= 0) { devices[di].allowed = false; devices[di].authExpireEpoch = 0; sessionsDirty = true; } flushDirtyData(true); } server.send(200, "application/json", "{\"ok\":true}"); });
  server.on("/api/admin/blacklist/delete", HTTP_POST, []() { if (!checkAdminAuth()) return; JsonDocument req; deserializeJson(req, server.arg("plain")); String mac = normMac(req["mac"].as<String>()); for (int i = 0; i < blCount; i++) if (blacklist[i].mac == mac) { for (int j = i; j < blCount - 1; j++) blacklist[j] = blacklist[j + 1]; blCount--; saveMacList("/blacklist.json", blacklist, blCount); break; } server.send(200, "application/json", "{\"ok\":true}"); });
  server.on("/api/admin/allowlist", HTTP_GET, []() {
    if (!checkAdminAuth()) return;
    JsonDocument doc;
    doc["antiVpn"] = cfg.antiVpn; doc["autoBl"] = cfg.autoBl;
    doc["dns"] = cfg.allowDns; doc["domains"] = cfg.allowDomains;
    doc["blockedVpn"] = cfg.blockedVpnDomains;
    sendJson(doc);
  });
  server.on("/api/admin/allowlist/save", HTTP_POST, []() {
    if (!checkAdminAuth()) return;
    JsonDocument req; deserializeJson(req, server.arg("plain"));
    cfg.antiVpn = req["antiVpn"] | false; cfg.autoBl = req["autoBl"] | false;
    cfg.allowDns = req["dns"] | ""; cfg.allowDomains = req["domains"] | "";
    cfg.blockedVpnDomains = req["blockedVpn"] | cfg.blockedVpnDomains;
    saveConfig();
    server.send(200, "application/json", "{\"ok\":true}");
  });

  // Async Non-Blocking Wi-Fi Scan
  server.on("/api/admin/wifi/scan", HTTP_GET, []() {
    if (!checkAdminAuth()) return;
    int status = WiFi.scanComplete();
    if (status == WIFI_SCAN_RUNNING) {
      server.send(200, "application/json", "{\"scanning\":true,\"nets\":[]}");
      return;
    }
    if (!wifiScanRunning && status < 0) {
      WiFi.scanNetworks(true, false);
      wifiScanRunning = true;
      server.send(200, "application/json", "{\"scanning\":true,\"nets\":[]}");
      return;
    }
    wifiScanRunning = false;
    JsonDocument doc;
    doc["scanning"] = false;
    JsonArray arr = doc["nets"].to<JsonArray>();
    for (int i = 0; i < status && i < 15; i++) {
      JsonObject o = arr.add<JsonObject>();
      o["ssid"] = WiFi.SSID(i); o["rssi"] = WiFi.RSSI(i);
    }
    WiFi.scanDelete();
    sendJson(doc);
  });

  server.on("/api/admin/wifi/save", HTTP_POST, []() {
    if (!checkAdminAuth()) return; JsonDocument req; deserializeJson(req, server.arg("plain"));
    cfg.staSsid = req["staSsid"] | ""; cfg.staPass = req["staPass"] | "";
    cfg.staIp = req["staIp"] | HS_STA_IP_STR_DEFAULT; cfg.staGw = req["staGw"] | HS_STA_GW_STR_DEFAULT;
    cfg.staMask = req["staMask"] | HS_STA_SUBNET_DEFAULT; cfg.staDns = req["staDns"] | HS_STA_DNS_STR_DEFAULT;
    cfg.dhcpTakeover = req["dhcpTakeover"] | true; cfg.strictBlock = req["strictBlock"] | true; cfg.naptEnabled = req["naptEnabled"] | true;
    if (req["apEnabled"].is<bool>()) cfg.apEnabled = req["apEnabled"].as<bool>();
    if (req["apHidden"].is<bool>()) cfg.apHidden = req["apHidden"].as<bool>();
    if (cfg.apEnabled) apFailsafeActive = false;
    cfg.leaseUnauth = constrain((int)(req["leaseUnauth"] | cfg.leaseUnauth), 30, 600);
    cfg.leaseAuth = constrain((int)(req["leaseAuth"] | cfg.leaseAuth), 60, 3600);
    cfg.webhookEnabled = req["webhookEnabled"] | cfg.webhookEnabled;
    cfg.webhookUrl = req["webhookUrl"] | cfg.webhookUrl;
    cfg.webhookSecret = req["webhookSecret"] | cfg.webhookSecret;
    saveConfig(); setupWifi();
    server.send(200, "application/json", "{\"ok\":true,\"msg\":\"Saved! Connecting to router...\"}");
  });

  // Settings
  server.on("/api/admin/settings", HTTP_GET, []() {
    if (!checkAdminAuth()) return;
    JsonDocument doc;
    doc["title"] = cfg.title; doc["apSsid"] = cfg.apSsid; doc["apEnabled"] = cfg.apEnabled; doc["apHidden"] = cfg.apHidden;
    doc["logoMono"] = cfg.logoMono; doc["onlineBn"] = cfg.onlineBn; doc["onlineEn"] = cfg.onlineEn;
    doc["vTitleBn"] = cfg.vTitleBn; doc["vTitleEn"] = cfg.vTitleEn; doc["vSubBn"] = cfg.vSubBn; doc["vSubEn"] = cfg.vSubEn;
    doc["vPhBn"] = cfg.vPhBn; doc["vPhEn"] = cfg.vPhEn; doc["vBtnBn"] = cfg.vBtnBn; doc["vBtnEn"] = cfg.vBtnEn;
    doc["pHeadBn"] = cfg.pHeadBn; doc["pHeadEn"] = cfg.pHeadEn; doc["pHintBn"] = cfg.pHintBn; doc["pHintEn"] = cfg.pHintEn;
    doc["pBuyBn"] = cfg.pBuyBn; doc["pBuyEn"] = cfg.pBuyEn;
    doc["tTitleBn"] = cfg.tTitleBn; doc["tTitleEn"] = cfg.tTitleEn; doc["tSubBn"] = cfg.tSubBn; doc["tSubEn"] = cfg.tSubEn;
    doc["accent"] = cfg.accent;
    doc["heroTag"] = cfg.heroTag;
    doc["heroTitleBn"] = cfg.heroTitleBn; doc["heroTitleEn"] = cfg.heroTitleEn;
    doc["heroSubBn"] = cfg.heroSubBn; doc["heroSubEn"] = cfg.heroSubEn;
    doc["heroPrice"] = cfg.heroPrice;
    doc["heroLblBn"] = cfg.heroLblBn; doc["heroLblEn"] = cfg.heroLblEn;
    doc["heroDurBn"] = cfg.heroDurBn; doc["heroDurEn"] = cfg.heroDurEn;
    doc["tickerBn"] = cfg.tickerBn; doc["tickerEn"] = cfg.tickerEn;
    doc["footerText"] = cfg.footerText; doc["redirectUrl"] = cfg.redirectUrl; doc["ledConnectedMode"] = cfg.ledConnectedMode;
    doc["trialEnabled"] = cfg.trialEnabled; doc["trialMin"] = cfg.trialMin; doc["trialDaily"] = cfg.trialDaily; doc["showSpeed"] = cfg.showSpeed;
    doc["staSsid"] = cfg.staSsid; doc["staPass"] = cfg.staPass; doc["staIp"] = cfg.staIp; doc["staGw"] = cfg.staGw; doc["staMask"] = cfg.staMask; doc["staDns"] = cfg.staDns;
    doc["leaseUnauth"] = cfg.leaseUnauth; doc["leaseAuth"] = cfg.leaseAuth;
    doc["webhookEnabled"] = cfg.webhookEnabled; doc["webhookUrl"] = cfg.webhookUrl; doc["webhookSecret"] = cfg.webhookSecret;
    doc["dhcpTakeover"] = cfg.dhcpTakeover; doc["strictBlock"] = cfg.strictBlock; doc["naptEnabled"] = cfg.naptEnabled;
    doc["phone"] = cfg.phone; doc["email"] = cfg.email; doc["web"] = cfg.web; doc["tgUser"] = cfg.tgUser;
    doc["bkash"] = cfg.bkash; doc["nagad"] = cfg.nagad; doc["rocket"] = cfg.rocket;
    doc["tgToken"] = cfg.tgToken; doc["tgChat"] = cfg.tgChat; doc["tgNotifyDev"] = cfg.tgNotifyDev; doc["tgNotifyOrd"] = cfg.tgNotifyOrd;
    sendJson(doc);
  });
  server.on("/api/admin/settings/save", HTTP_POST, []() {
    if (!checkAdminAuth()) return; JsonDocument req; deserializeJson(req, server.arg("plain"));
    String oldSsid = cfg.apSsid;
    if (req["apSsid"].is<const char*>()) { String ns = req["apSsid"].as<String>(); ns.trim(); if (ns.length() > 0 && ns.length() <= 32) cfg.apSsid = ns; }
    cfg.phone = req["phone"] | cfg.phone;
    if (req["ledConnectedMode"].is<const char*>()) {
      String lm = req["ledConnectedMode"].as<String>();
      if (lm == "off" || lm == "blink5s" || lm == "solid") cfg.ledConnectedMode = lm;
    }
    if (req["adminPath"].is<const char*>()) {
      String ap = req["adminPath"].as<String>(); ap.trim();
      if (ap.length() > 0) {
        if (!ap.startsWith("/")) ap = "/" + ap;
        if (ap.length() >= 2 && ap != "/" && !ap.startsWith("/api")) cfg.adminPath = ap;
      }
    }
    cfg.email = req["email"] | cfg.email; cfg.web = req["web"] | cfg.web; cfg.tgUser = req["tgUser"] | cfg.tgUser;
    cfg.bkash = req["bkash"] | cfg.bkash; cfg.nagad = req["nagad"] | cfg.nagad; cfg.rocket = req["rocket"] | cfg.rocket;
    cfg.tgToken = req["tgToken"] | ""; cfg.tgChat = req["tgChat"] | "";
    cfg.tgNotifyDev = req["tgNotifyDev"] | true; cfg.tgNotifyOrd = req["tgNotifyOrd"] | true;
    saveConfig();
    if (cfg.apSsid != oldSsid) {
      server.send(200, "application/json", "{\"ok\":true,\"msg\":\"Settings saved! AP SSID updated live.\"}");
      delay(200); setupWifi();
    } else {
      server.send(200, "application/json", "{\"ok\":true,\"msg\":\"Settings saved!\"}");
    }
  });
  server.on("/api/admin/telegram/test", HTTP_POST, []() { if (!checkAdminAuth()) return; queueTelegram("Test Alert from " + cfg.title + " (" + deviceIdStr + ")"); server.send(200, "application/json", "{\"ok\":true,\"msg\":\"Test alert queued!\"}"); });
  server.on("/api/admin/password", HTTP_POST, []() {
    if (!checkAdminAuth()) return; JsonDocument req; deserializeJson(req, server.arg("plain"));
    String p = req["password"].as<String>(); if (p.length() < 6) { server.send(200, "application/json", "{\"ok\":false,\"msg\":\"Min 6 characters\"}"); return; }
    setAdminPassword(p); saveConfig();
    server.send(200, "application/json", "{\"ok\":true,\"msg\":\"Password updated (SHA-256)!\"}");
  });
  server.on("/api/admin/reboot", HTTP_POST, []() {
    if (!checkAdminAuth()) return;
    flushDirtyData(true);
    server.send(200, "application/json", "{\"ok\":true,\"msg\":\"Saving & rebooting...\"}");
    delay(400); ESP.restart();
  });
  server.on("/api/admin/reset/soft", HTTP_POST, []() {
    if (!checkAdminAuth()) return;
    flushDirtyData(true);
    LittleFS.remove("/config.json");
    server.send(200, "application/json", "{\"ok\":true,\"msg\":\"Config reset! Rebooting...\"}");
    delay(400); ESP.restart();
  });
  server.on("/api/admin/reset/factory", HTTP_POST, []() {
    if (!checkAdminAuth()) return;
    LittleFS.format();
    server.send(200, "application/json", "{\"ok\":true,\"msg\":\"Factory reset! Rebooting...\"}");
    delay(400); ESP.restart();
  });

  server.onNotFound(handlePortalRedirect);
}

// ---------------- Hardware LED & BOOT Button ----------------
static void handleHardware() {
  unsigned long now = millis();
  bool pressed = (digitalRead(HS_BOOT_PIN) == LOW);
  if (pressed && !bootPressed) { bootPressed = true; bootPressStart = now; }
  else if (!pressed && bootPressed) {
    unsigned long held = now - bootPressStart; bootPressed = false;
    if (held >= 10000) { LittleFS.format(); ESP.restart(); }
    else if (held >= 5000) { flushDirtyData(true); LittleFS.remove("/config.json"); ESP.restart(); }
    else if (held >= 2000) {
      // v2.2 Physical Recovery: force SoftAP ON & visible WITHOUT erasing any data
      cfg.apEnabled = true; cfg.apHidden = false; apFailsafeActive = false;
      saveConfig(); setupWifi();
      for (int b = 0; b < 3; b++) { digitalWrite(HS_LED_PIN, HIGH); delay(90); digitalWrite(HS_LED_PIN, LOW); delay(90); }
    }
  }
  if (bootPressed && (now - bootPressStart > 1000)) {
    if (now - lastLedMs > 120) { ledState = !ledState; digitalWrite(HS_LED_PIN, ledState); lastLedMs = now; }
  } else if (WiFi.status() == WL_CONNECTED) {
    if (cfg.ledConnectedMode == "solid") {
      digitalWrite(HS_LED_PIN, HIGH);
    } else if (cfg.ledConnectedMode == "blink5s") {
      unsigned long phase = now - lastLedBlinkCycleMs;
      if (phase >= 5000UL) { lastLedBlinkCycleMs = now; phase = 0; }
      digitalWrite(HS_LED_PIN, (phase < 100UL) ? HIGH : LOW);
    } else {
      // Default: "off" when connected
      digitalWrite(HS_LED_PIN, LOW);
    }
  } else if (now - lastLedMs > 1000) {
    ledState = !ledState; digitalWrite(HS_LED_PIN, ledState); lastLedMs = now;
  }
}

void setup() {
  Serial.begin(115200);
  bootMillis = millis();
  pinMode(HS_LED_PIN, OUTPUT);
  pinMode(HS_BOOT_PIN, INPUT_PULLUP);
  digitalWrite(HS_LED_PIN, LOW);

  uint64_t chip = ESP.getEfuseMac();
  char idBuf[24];
  snprintf(idBuf, sizeof(idBuf), "%s%06X%06X", HS_DEVICE_ID_PREFIX, (uint32_t)(chip >> 24), (uint32_t)chip);
  deviceIdStr = String(idBuf);

  Serial.println("\n" HS_FW_NAME " v" HS_FW_VERSION " | ID: " + deviceIdStr);
  LittleFS.begin(true);
  loadConfig();
  loadMacList("/whitelist.json", whitelist, wlCount, HS_MAX_WL);
  loadMacList("/blacklist.json", blacklist, blCount, HS_MAX_BL);
  loadVouchers();
  loadPackages();
  loadOrders();
  loadSessions();
  loadTrials();
  loadAuthLog();

  for (size_t i = 0; i < HS_SEED_WHITELIST_COUNT; i++) {
    String m = normMac(HS_SEED_WHITELIST[i].mac);
    if (m.length() >= 11 && !isWhitelisted(m) && wlCount < HS_MAX_WL) whitelist[wlCount++] = {m, HS_SEED_WHITELIST[i].name};
  }

  // Background tasks (non-blocking loop)
  httpQueue = xQueueCreate(12, sizeof(HttpJob));
  tgActionQueue = xQueueCreate(8, sizeof(TgActionJob));
  xTaskCreate(httpWorkerTask, "http_worker", 12288, nullptr, 1, nullptr);

  dnsReqQueue = xQueueCreate(12, sizeof(DnsJob));
  dnsRespQueue = xQueueCreate(12, sizeof(DnsJob));
  xTaskCreate(dnsWorkerTask, "dns_worker", 6144, nullptr, 2, nullptr);

  setupWifi();
  dnsUdp.begin(53);
  dhcpUdp.begin(67);
  setupRoutes();
  server.begin();
}

void loop() {
  server.handleClient();
  handleDns();
  handleDhcp();
  handleHardware();

  // Drain Telegram inline callback actions on main loop (100% race-free)
  TgActionJob aj;
  while (tgActionQueue && xQueueReceive(tgActionQueue, &aj, 0) == pdTRUE) {
    String msg;
    processOrderAction(String(aj.orderId), aj.approve, msg, aj.msgId);
    queueTgAnswerCallback(aj.callbackId, msg);
  }

  unsigned long now = millis();
  // Periodic expiry sweep every 5s
  if (now - lastSweepMs >= 5000UL) {
    lastSweepMs = now;
    sweepExpiredSessions();
  }
  // Flash-friendly dirty persistence flush every 45s
  if (now - lastFlushMs >= HS_FLUSH_INTERVAL_MS) {
    lastFlushMs = now;
    flushDirtyData(false);
  }

  bool conn = (WiFi.status() == WL_CONNECTED);
  if (conn && !staConnectedPrev) {
    staConnectedPrev = true; staBackoffMs = 5000; staDisconnectedSinceMs = 0;
    configTime(HS_GMT_OFFSET_SEC, HS_DST_OFFSET_SEC, "pool.ntp.org", "time.google.com");
    if (apFailsafeActive && !cfg.apEnabled) {
      apFailsafeActive = false;
      setupWifi();
    }
#if IP_NAPT
    if (cfg.naptEnabled && !naptActive && (cfg.apEnabled || apFailsafeActive || cfg.staSsid.length() == 0)) {
      ip_napt_enable((uint32_t)WiFi.softAPIP(), 1); naptActive = true;
    }
#endif
  } else if (!conn && staConnectedPrev) {
    staConnectedPrev = false;
    staDisconnectedSinceMs = now;
  } else if (!conn && cfg.staSsid.length() > 0) {
    if (staDisconnectedSinceMs == 0) staDisconnectedSinceMs = now;
    if (!cfg.apEnabled && !apFailsafeActive && (now - staDisconnectedSinceMs >= HS_AP_FAILSAFE_MS)) {
      apFailsafeActive = true;
      setupWifi();
    }
    if (now - lastStaAttempt > staBackoffMs) {
      lastStaAttempt = now; staBackoffMs = min(staBackoffMs * 2, 60000UL); WiFi.reconnect();
    }
  }
}
