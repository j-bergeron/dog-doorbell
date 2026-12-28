# 🐕 Doggie Doorbell

Welcome! 👋 This project is a battery-powered, Wi-Fi connected **doorbell for your dog**. When your dog wants to go outside, they press a big button, and a notification pops up on your phone, wherever you are in the house.

No more missed whines at the back door. No more guessing. Just a polite request from your good boy (or girl), delivered straight to your phone.

---

## ✨ What It Does

- **One press = one phone notification.** Your dog presses the button and you get an alert within a few seconds.
- **Instant feedback for your dog.** A chirp and a red light tell your dog the button worked.
- **Funny random messages.** Each alert picks a random message, such as *"Squirrel patrol shift starting now."* or *"One (1) good boy waiting at the door."*
- **Battery level in every alert.** Each notification includes the battery voltage, so you know when to recharge.
- **Long battery life.** The ESP32 stays in **deep sleep** and only wakes up when the button is pressed.
- **Spam protection.** A short cooldown after each message stops an excited dog from flooding your phone.
- **Free notifications.** It uses [ntfy](https://ntfy.sh), a free push notification service. No account, no phone number, no subscription.

---

## ⚙️ How It Works

```
 Dog presses button
        │
        ▼
 ESP32 wakes from deep sleep ──► chirp + red LED (feedback for the dog)
        │
        ▼
 Connects to Wi-Fi
        │
        ▼
 Sends a message to ntfy.sh ──► ntfy pushes a notification to your phone 📱
        │
        ▼
 Two chirps = sent ✅   |   Long low buzz = failed ❌
        │
        ▼
 Short cooldown, then back to deep sleep 😴
```

---

## 🧰 What You Need

### Hardware
| Part | Notes |
|---|---|
| **Adafruit HUZZAH32 – ESP32 Feather** | Any ESP32 works, but the pins and battery monitor in the code match this board |
| **Large push button** | Big enough for a paw to press |
| **Piezo buzzer** | For the chirp and buzz feedback |
| **Red LED + resistor** | About 220–330 Ω for the LED |
| **3.7 V LiPo battery** (JST connector) | Optional. Plugs into the Feather and charges over USB |
| **Breadboard + jumper wires** | Or solder everything for a permanent build |
| **Enclosure** | Something sturdy enough to survive an enthusiastic dog |
| **USB cable** | Must be a **data** cable, not a charge-only cable |

### Software
- [Arduino IDE 2.x](https://www.arduino.cc/en/software)
- **ESP32 board package** by Espressif Systems
- The **ntfy** app on your phone ([iOS](https://apps.apple.com/app/ntfy/id1625396347) / [Android](https://play.google.com/store/apps/details?id=io.heckel.ntfy))

---

## 🔌 Wiring

| Part | ESP32 Pin | Connection |
|---|---|---|
| Red LED | **GPIO 14** | GPIO 14 → resistor → LED (+, long leg) → LED (–) → GND |
| Piezo buzzer | **GPIO 32** | GPIO 32 → buzzer (+) → buzzer (–) → GND |
| Button | **GPIO 4** | One leg → GPIO 4, other leg → GND (uses the ESP32's internal pull-up, so no resistor is needed) |
| Battery monitor | **GPIO 35** | Built into the Feather, no wiring needed |
| LiPo battery | JST port | Plugs into the Feather's battery connector |

> ⚠️ ESP32 pins use **3.3 V logic** and are **not 5 V tolerant**. Keep each pin under about 20 mA.

---

## 🚀 Setup Guide

### 1. Install the ESP32 board in Arduino IDE
1. Open Arduino IDE and go to **File → Preferences**.
2. In **Additional boards manager URLs**, paste:
   ```
   https://espressif.github.io/arduino-esp32/package_esp32_index.json
   ```
3. Go to **Tools → Board → Boards Manager**, search for **esp32**, and install **esp32 by Espressif Systems**.
4. Select **Tools → Board → esp32 → Adafruit ESP32 Feather**.

### 2. Connect the board
1. Plug the ESP32 into your computer with a USB **data** cable.
2. Go to **Tools → Port** and select the ESP32's port.
   - **Windows:** **COM1 is usually not the ESP32.** Check Device Manager → *Ports (COM & LPT)* for the correct number.
   - **No port showing?** Install the USB driver for your board's USB chip: [Silicon Labs CP210x](https://www.silabs.com/developers/usb-to-uart-bridge-vcp-drivers) or WCH CH9102/CH340.

### 3. Set up ntfy on your phone
1. Install the **ntfy** app.
2. Tap **+** and subscribe to a topic. Make up a **long, hard-to-guess name** (for example `my-dog-door-x8k2p9q`).
   > 🔒 Anyone who knows your topic name can read or send messages on it, so treat it like a password.
3. Optional test: open `https://ntfy.sh/your-topic-name` in a browser and send a test message. It should appear on your phone.

### 4. Configure the code
Open the sketch and fill in the three settings at the top:

```cpp
// ---- EDIT THESE ----
const char* WIFI_SSID  = "wifi name";
const char* WIFI_PASS  = "password";
const char* NTFY_TOPIC = "unique ntfy text";
// --------------------
```

| Setting | What to put |
|---|---|
| `WIFI_SSID` | Your Wi-Fi network name (**must be 2.4 GHz**, because the ESP32 doesn't support 5 GHz) |
| `WIFI_PASS` | Your Wi-Fi password |
| `NTFY_TOPIC` | The exact topic name you subscribed to in the ntfy app (case-sensitive) |

> 🔒 **Never commit your real Wi-Fi name, password or ntfy topic to GitHub.** Fill them in locally and keep the placeholder values in the repo.

### 5. Upload
1. Click **Upload** (→).
2. When the output shows `Hard resetting via RTS pin...`, the upload succeeded.
3. You'll hear one high chirp. The doorbell is now asleep and ready.

> 💡 If the upload hangs at `Connecting.....`, press the **RST** button on the board while the dots are printing.

---

## 🐾 Using It

Press the button and listen:

| Sound | Meaning |
|---|---|
| One high chirp (at power-on or reset) | Started up and going to sleep, ready for presses |
| Chirp + red light | Button press detected, sending... |
| **Two chirps** | ✅ Message sent! Check your phone |
| **Long low buzz** | ❌ Failed to send (see Troubleshooting) |
| No sound | In the 5-second cooldown after a message, so the press was ignored |

### Teaching your dog
1. Place the button by the door your dog uses.
2. Every time you take your dog out, press the button with their paw first (or let them see you press it).
3. Reward them when they press it on their own. The chirp is a great "it worked!" signal.
4. Be consistent. Most dogs pick it up within a week or two.

---

## 🎨 Customizing

**Change the messages.** Edit the `MESSAGES` list. Avoid double quotes (`"`) inside messages.
```cpp
const char* MESSAGES[] = {
  "Your dog has requested outdoor access.",
  "Squirrel patrol shift starting now.",
  // add your own here!
};
```

**Change the notification title.**
```cpp
ok = sendNotification("Doggie Doorbell", msg);
```

**Change the cooldown.** The first number is seconds.
```cpp
const uint64_t COOLDOWN_US = 5ULL * 1000000ULL;   // 5 s
```

**Change the priority or emoji.** In `sendNotification()`, `priority` can be 1–5 (5 = urgent), and `tags` can be any [ntfy emoji name](https://docs.ntfy.sh/emojis/).

---

## 🔋 Battery

Each notification includes the battery voltage:

| Voltage | Status |
|---|---|
| 4.1–4.2 V | Full |
| 3.7–3.8 V | About half |
| Below 3.5 V | Recharge soon, because Wi-Fi may start failing |

Charge the battery by plugging the Feather into USB. The orange **CHG** light turns off when it's full.

---

## 🛠️ Troubleshooting

| Problem | Fix |
|---|---|
| `Failed to connect to ESP32: No serial data received` | Wrong port selected (often COM1). Pick the ESP32's port under **Tools → Port** |
| No port appears at all | Install the CP210x or CH340/CH9102 driver, or try a different USB cable (many are charge-only) |
| Compile error: `redefinition of ...` | You have two `.ino` files in the same folder. Each sketch needs its own folder |
| `Connecting to Wi-Fi.... FAILED` | Check the Wi-Fi name and password (case-sensitive) and make sure it's a **2.4 GHz** network |
| `ntfy response: 307` or other errors | Check that `NTFY_TOPIC` is just the topic name, with no `https://`, spaces or slashes |
| Message shows on the ntfy web page or in the app but no phone notification | Phone settings. **iPhone:** set ntfy to *Immediate Delivery* (not Scheduled Summary), check Focus modes, and turn off Low Power Mode. **Android:** turn on *Instant delivery* in ntfy and set battery usage to *Unrestricted* |
| Works on USB but not on battery | Battery is low. Charge it fully and check the voltage in the next alert |

**Serial Monitor:** for detailed logs, open **Tools → Serial Monitor** at **115200 baud** with the board plugged in.

---

## 📜 License

Feel free to use, modify and build your own Doggie Doorbell. If your dog uses it, they deserve a treat. 🦴
