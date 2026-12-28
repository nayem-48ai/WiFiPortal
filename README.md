# 📶 Tnayem48 WIFI ZONE — ESP32 Captive Portal & Hotspot Zone (v2.5.0 Pro)

**A complete, 100% open-source WiFi hotspot zone on a single ESP32** — captive portal with instant popup, DHCP-takeover control, voucher & package billing (bKash / Nagad / Rocket), free trial, anti-VPN guard, Telegram alerts, live-editable Bangla/English UI, CSV export and QR voucher printing.

**No OpenWrt. No MikroTik. No Raspberry Pi. No server. No license keys.** Flash the included `.bin` (or compile the `.ino` yourself) and your normal 2.4 GHz router becomes a paywall-controlled WiFi zone.

| | |
|---|---|
| **Author** | Tarikul Islam (Tnayem48) — [tnayem48@gmail.com](mailto:tnayem48@gmail.com) · [t.me/Tnayem48](https://t.me/Tnayem48) · [torikul.zone.id](https://torikul.zone.id/) |
| **Firmware** | v2.5.0 Pro — *Expired Banner + Auto Hostname + Clean Print* edition, 50-concurrent-user hardened |
| **Board** | ESP32-WROOM-32 (classic DevKit V1 / HW-394 30-pin Type-C, 4 MB flash) — ESP32-S2/S3/C3/C6 pin auto-mapping included |
| **License** | [MIT](LICENSE) — free to use, modify, redistribute |

---

## 📸 Screenshots — direct preview

<p align="center">
  <img src="https://raw.githubusercontent.com/nayem-48ai/WiFiPortal/main/assets/01_portal_home_en.png" width="49%" alt="User portal — English home">
  <img src="https://raw.githubusercontent.com/nayem-48ai/WiFiPortal/main/assets/02_portal_home_bn.png" width="49%" alt="User portal — Bangla home">
</p>
<p align="center"><b>① User captive portal</b> — English (left) &nbsp;·&nbsp; <b>② User captive portal</b> — বাংলা (right): voucher box, packages, free-trial button, expiry banner</p>

<p align="center">
  <img src="https://raw.githubusercontent.com/nayem-48ai/WiFiPortal/main/assets/03_admin_monitor.png" width="49%" alt="Admin live monitor">
  <img src="https://raw.githubusercontent.com/nayem-48ai/WiFiPortal/main/assets/04_admin_devices.png" width="49%" alt="Admin connected devices">
</p>
<p align="center"><b>③ Admin — live monitor</b> (traffic, sessions, revenue) &nbsp;·&nbsp; <b>④ Admin — connected devices</b> (auto device names, kick/rename/whitelist)</p>

<p align="center">
  <img src="https://raw.githubusercontent.com/nayem-48ai/WiFiPortal/main/assets/05_admin_vouchers_qr_3col.png" width="49%" alt="Admin vouchers and QR printing">
  <img src="https://raw.githubusercontent.com/nayem-48ai/WiFiPortal/main/assets/06_admin_portal_editor.png" width="49%" alt="Admin live portal editor">
</p>
<p align="center"><b>⑤ Admin — vouchers & QR</b> (batch generation, 3-column A4 print layout) &nbsp;·&nbsp; <b>⑥ Admin — portal editor</b> (edit every portal text/color live, no re-flash)</p>

<p align="center">
  <img src="https://raw.githubusercontent.com/nayem-48ai/WiFiPortal/main/assets/07_admin_wifi_bridge.png" width="49%" alt="Admin wifi bridge to main router">
  <img src="https://raw.githubusercontent.com/nayem-48ai/WiFiPortal/main/assets/08_admin_settings_security.png" width="49%" alt="Admin settings and security">
</p>
<p align="center"><b>⑦ Admin — Wi-Fi bridge</b> (scan & join your main 2.4 GHz router, static IP setup) &nbsp;·&nbsp; <b>⑧ Admin — settings & security</b> (anti-VPN, allowlist, Telegram, passwords)</p>

---

## ✨ Key features (v2.5.0)

- **Dual-mode hotspot architecture**
  - **Main-router DHCP-takeover mode** (recommended): ESP32 joins your main router (STA, static IP e.g. `192.168.1.50`), runs the LAN DHCP + DNS itself, traps unauthorized clients (strict block) — authorized/whitelisted devices route at **full router speed**.
  - **SoftAP + NAPT mode**: guests connect directly to the ESP32's own wifi **`Tnayem48 WIFI ZONE`** (`192.168.4.1`) with NAT internet sharing.
  - **AP failsafe**: temporary SoftAP auto-enables if the STA uplink is offline for 60s, so the admin portal never disappears.
- **Zero-bypass captive portal** — auto-popup on Android, iOS/macOS (RFC 8908/8910) and Windows NCSI; captive-probe protection so allowlisted domains can't dismiss the portal.
- **Vouchers (`TNX-` codes) & packages** — single/bulk batch generation, QR + A4 3-column print, validity tracking, status (active/unused/expired/revoked); **bKash / Nagad / Rocket** online package orders with admin approval; **free trial** (default 10 min/day, configurable).
- **Expired-session banners** (amber/red, বাংলা + English) persisted across reboots in `/sessions.json`.
- **Anti-VPN / DoH guard** — blocks WireGuard, OpenVPN, L2TP, PPTP, Shadowsocks, Apple Private Relay, DoH/DoT/private-DNS domains; toggleable auto-blacklist; walled-garden allowlist (e.g. `*.bka.sh`, `*.nagad.com.bd`, `*.firebaseio.com`).
- **Whitelist / blacklist** (60+60 slots) for CCTV / IoT / VIP devices + permanent seed whitelist in `config.h`.
- **Auto device naming** — DHCP Option 12 hostname + User-Agent fallback (iPhone / iPad / Android / Windows / Mac), never overwrites manual renames; shown in Devices, Telegram & CSV export.
- **Live-editable UI** — every portal text, price, ticker and color editable from `/admin → Portal Editor` (stored in flash; no re-flash needed).
- **Telegram alerts & remote control** — new-device & new-order notifications (bot token/chat-id set by you in admin; nothing hardcoded). Optional router webhook (MikroTik / OpenWrt / custom HTTP API) with HMAC secret.
- **50-concurrent-user hardened** — lock-free packet hooks offloaded to the tcpip thread, DNS worker task, LRU caches, heap guards, flash-wear-protected persistence (45s flush interval), gentle STA reconnect backoff.
- **Bangla + English** everywhere, Bangladesh Timezone (UTC+6) built in.

---

## 🔌 Flash the pre-built firmware (no compiling!)

All binaries are in [`firmware/`](firmware/) — compiled from the exact source in this repo. Full details: [`FLASH_GUIDE_v2.5.txt`](FLASH_GUIDE_v2.5.txt).

**Chip `ESP32` · Flash `4MB` · Mode `DIO` · Freq `80MHz` · Baud `115200` (best on phone OTG)**

### Method A — Split 4 files (most reliable on Android OTG)

| File | Offset |
|---|---|
| `firmware/bootloader.bin` | `0x1000` |
| `firmware/partitions.bin` | `0x8000` |
| `firmware/boot_app0.bin` | `0xe000` |
| `firmware/firmware.bin` | `0x10000` |

Apps: *ESP32 Loader* / *ESP Tool* (Play Store). If it stalls at *Connecting...*, hold the board's **BOOT** button 1–2s.

### Method B — Trimmed merged bin (single file, fast OTG flash)

| File | Offset |
|---|---|
| `firmware/Tnayem48WifiHotspot_v2.5_merged_0x0_trimmed.bin` (~1.2 MB) | **`0x0`** (always — never at `0x10000`!) |

No `0xFF` padding → flashes fast even on flaky OTG links, and **preserves LittleFS data at `0x310000`**.

> **Upgrading from v2.0–v2.4?** Flash `firmware.bin` **only** at `0x10000` — all saved LittleFS data (sessions, vouchers, settings) is kept.
>
> 💡 Flasher app failed at ~99% on a full 4 MB image? That's the app/cable, not the file — use Method A or the trimmed merged bin (Method B), or a short data-grade USB cable.

---

## 🚀 First boot & setup (≈5 minutes)

1. **Power the ESP32** (stable 5V 1–2A; avoid 12V on VIN — the AMS1117 overheats under WiFi load).
2. Connect your phone to the wifi **`Tnayem48 WIFI ZONE`** (open network) — the portal **pops up automatically**. If not: `http://192.168.4.1/`.
3. Open the admin panel **`http://192.168.4.1/admin`** — on first visit **set your admin password** (min. 6 chars, stored as salted SHA-256; there is no factory default password).
4. **Wi-Fi Bridge tab** → *Scan* → pick your **2.4 GHz main router** (ESP32 has no 5 GHz) → enter its password → set the static IP matching your router's subnet:
   - Router `192.168.1.1` → ESP32 static IP `192.168.1.50`, gateway `192.168.1.1`, DNS `8.8.8.8`
   - Router `192.168.0.1` → ESP32 static IP `192.168.0.50`, gateway `192.168.0.1`, DNS `8.8.8.8`
   - Keep **DHCP Takeover** + **Strict Block** checked for the best mode → *Save & Connect Bridge*.
5. Once connected (LED solid), admin is also reachable from your main-router LAN at `http://192.168.1.50/admin`.
6. **Vouchers tab** → generate `TNX-XXXXXX` codes (duration, quantity). **Packages/Settings** → set your bKash/Nagad/Rocket numbers, prices, support phone. Optional: **Telegram** bot token + chat id for instant alerts.
7. Router checklist: 2.4 GHz on, channel width 20 MHz, WPA2-PSK (AES), **AP/client isolation OFF**.

> **DHCP rule of thumb:** for DHCP-takeover mode turn the **main router's DHCP OFF** (ESP32 hands out IPs `.50`–`.249` pool: unauthorized clients get gateway+DNS = the ESP32 → portal blocks them; authorized clients get the real router gateway → full speed). Never run two DHCP servers on one subnet — if you keep router DHCP ON, uncheck *DHCP Takeover* in admin and use SoftAP+NAPT mode instead.

### Customer flow
Connect → portal pops up → enter voucher code **or** buy a package (bKash/Nagad order → you approve in admin) **or** use the daily free trial → internet for the purchased validity → amber/red expired banner + auto re-portal when time runs out.

---

## 🛠 Build from source (Arduino IDE / ArduinoDroid / PlatformIO)

Source: [`Tnayem48WifiHotspot/`](Tnayem48WifiHotspot/) — `Tnayem48WifiHotspot.ino` + `config.h` + `portal_ui.h` + `admin_ui.h` (UI is embedded in flash; **no LittleFS data upload needed** — the filesystem is formatted and populated at runtime).

**Board settings (Tools menu):**

| Setting | Value |
|---|---|
| Board | `ESP32 Dev Module` (S3/C3/C6 equivalents supported — LED/BOOT pins auto-map) |
| Flash Mode | `DIO` |
| Flash Size | `4MB (32Mb)` |
| Flash Frequency | `80MHz` |
| Partition Scheme | **`Huge APP (3MB No OTA/1MB SPIFFS)`** |
| PSRAM | `Disabled` (unless your board has it) |
| CPU Frequency | `240MHz (WiFi/BT)` |
| Upload Speed | `460800` (drop to `115200` if it fails) |

**Software:**
- ESP32 Arduino core **v2.0.14+** (verified on **2.0.17**; the `lwip` NAPT hooks used here compile on 2.x — on core 3.x keep `Huge APP` and re-check `IP_NAPT` behavior)
- Library: **ArduinoJson v7.x** (Library Manager)
- Everything else (WiFi, WebServer, LittleFS, DNSServer, HTTPClient, WiFiClientSecure, mbedtls) ships with the core

**ArduinoDroid (Android-only workflow):** copy the `Tnayem48WifiHotspot/` folder to your phone, open the `.ino`, install ArduinoJson v7 via *Sketch → Import Library → Add .ZIP Library*, select board settings as above, upload over USB-OTG. First compile is slow on phones — be patient.

**PlatformIO:** `pio run -t upload && pio device monitor -b 115200`

---

## ⚙️ Defaults & customization

Everything below is a compile-time default in [`config.h`](Tnayem48WifiHotspot/config.h) — and **most of it is also editable live from the admin panel** (Portal Editor / Settings), stored in flash:

| Item | Default |
|---|---|
| Hotspot SSID / password | `Tnayem48 WIFI ZONE` / open |
| AP IP | `192.168.4.1` (channel 6, max 8 SoftAP clients, failsafe 60s) |
| Uplink STA IP | `192.168.1.50`, GW `192.168.1.1`, DNS `8.8.8.8` (adjust to your subnet) |
| Voucher prefix | `TNX-` |
| Capacity | 100 devices, 200 vouchers, 16 packages, 50 orders, 60+60 whitelist/blacklist |
| Free trial | enabled — 10 min × 1/day per device |
| DHCP pool / leases | `.50`–`.249` · unauth 60s · auth 150s |
| Admin | path `/admin`, **password set on first login** (salted SHA-256) |
| Security defaults | DHCP takeover ON · strict block ON · anti-VPN ON · NAPT ON · show speed ON |
| Allowlist (walled garden) | `*.bka.sh`, `*.nagad.com.bd`, `*.firebaseio.com` |
| Timezone | Bangladesh (UTC+6) |
| LED / BOOT pin | auto: classic ESP32/S3 → GPIO2/GPIO0 · C3 → 8/9 · S2 → 15/0 · C6 → 15/9 |
| Seed whitelist | `HS_SEED_WHITELIST[]` in `config.h` (add CCTV/IoT/VIP MACs before compiling) |
| Payments/support | bKash/Nagad/Rocket `01719470590`, support phone, Telegram `@Tnayem48` — change to yours in admin |

---

## 🔓 Open-source guarantee

- **Every file in this repository is open source**: the complete firmware source (`.ino` + `.h`), the screenshots, and the flash guide. The `.bin` files in `firmware/` are compiled directly from this source — auditable and rebuildable by anyone.
- **No secrets embedded**: Telegram bot token, webhook URL/HMAC secret and the admin password are empty by default — you set your own in the admin panel (password stored salted-hashed in flash). Payment numbers/contacts are the author's public business details, editable in admin.
- **License:** [MIT](LICENSE) — use it, modify it, sell vouchers on it, redistribute it. No warranty.
- Third-party open-source components used by the build (ESP32 Arduino core, ArduinoJson, lwIP/mbedTLS — all bundled with Espressif's core) keep their own respective licenses.

---

## 📁 Repository structure

```
WiFiPortal/
├── Tnayem48WifiHotspot/            ← firmware source (open, unmodified)
│   ├── Tnayem48WifiHotspot.ino     ← main sketch (2,600 lines)
│   ├── config.h                    ← all defaults & capacity limits
│   ├── portal_ui.h                 ← guest portal HTML/CSS/JS (embedded)
│   └── admin_ui.h                  ← admin dashboard HTML/CSS/JS (embedded)
├── firmware/                       ← pre-built v2.5.0 binaries (from this source)
│   ├── Tnayem48WifiHotspot_v2.5_merged_0x0_trimmed.bin   ← flash @ 0x0 (single file)
│   ├── bootloader.bin  (@0x1000) · partitions.bin (@0x8000)
│   ├── boot_app0.bin   (@0xe000) · firmware.bin (@0x10000)
├── assets/                         ← the 8 screenshots above
├── FLASH_GUIDE_v2.5.txt            ← official flashing guide (offsets, upgrades)
├── LICENSE                         ← MIT
└── README.md                       ← this guide
```

## 📞 Credits & support

**Tarikul Islam (Tnayem48)** — Pania, Bagmara, Rajshahi, Bangladesh
📧 [tnayem48@gmail.com](mailto:tnayem48@gmail.com) · 📱 01719470590 · ✈️ [t.me/Tnayem48](https://t.me/Tnayem48) · 🌐 [torikul.zone.id](https://torikul.zone.id/)