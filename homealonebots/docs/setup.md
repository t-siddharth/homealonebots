# Setup

About 20 minutes from a blank laptop to the first phone alert.

## 1. Arduino IDE and the ESP32 board package

1. Install the Arduino IDE 2.x from arduino.cc.
2. Open **Settings** and add this to **Additional boards manager URLs**:
   `https://espressif.github.io/arduino-esp32/package_esp32_index.json`
3. Open **Tools > Board > Boards Manager**, search for **esp32** (by Espressif Systems) and install it.
4. Choose **Tools > Board > esp32 > ESP32 Dev Module**.
5. Plug in the board. If no port appears, install the Silicon Labs CP210x USB driver, then pick the port under **Tools > Port**.

## 2. Phone alerts with ntfy

1. Install the **ntfy** app (iOS or Android).
2. Tap **+** and subscribe to a topic name of your own. Make it long and hard to guess, because anyone who knows the name can read the alerts (for example `homealone-` plus random letters).
3. Allow notifications. For the "urgent" alerts to break through Do Not Disturb, allow ntfy as an exception in your phone's focus settings.

## 3. Offline alerts with healthchecks.io

The board pings healthchecks.io every 60 seconds. If the pings stop (power cut, WiFi down, board crashed) healthchecks.io tells you.

1. Create a free account at healthchecks.io and add a check.
2. Set **Period** to 1 minute and **Grace** to 5–10 minutes. (A 1-minute grace is handy for a live demo, but it gives false alarms at home.)
3. Copy the check's ping URL (`https://hc-ping.com/...`).
4. Under **Integrations**, add **ntfy**, point it at the same topic, and enable it for this check. "Down" and "Up" alerts then arrive in the same app.

## 4. Secrets and upload

1. In `firmware/homealonebots/`, copy `secrets.example.h` to `secrets.h`.
2. Fill in your WiFi name and password, `https://ntfy.sh/<your topic>` and your healthchecks ping URL.
3. Open `firmware/homealonebots/homealonebots.ino` in the Arduino IDE and click **Upload**.
4. Open **Serial Monitor** at 115200 baud. You should see `WiFi connected`, an `ntfy 200` line and a "Sensor online" alert on your phone.

`secrets.h` is in `.gitignore`. Never commit it.

## 5. Test it

- Dip the sensor in a glass of water for a few seconds: red blinks and "WATER DETECTED" arrives.
- Dry it off: "All clear" arrives and green comes back.
- Pull the SIG wire halfway out for 10+ seconds: yellow lights and "Check sensor wiring" arrives. Push it back: "Wiring OK again".
- Unplug the board: after the grace period, healthchecks.io sends a "down" alert.
