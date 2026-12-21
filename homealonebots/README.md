# HomeAloneBots

**Your house texts you before a leak becomes a flood.**

![HomeAloneBots](assets/thumbnail.jpg)

## The brief

A small water leak under a sink or next to the sump pump can turn into thousands of dollars of damage if nobody is home to see it. HomeAloneBots is a $10-class ESP32 and a Grove water sensor that sit on the floor where water shows up first. The moment it gets wet, your phone gets a push alert. It also tells you when its own wiring looks loose, and when it has gone offline, so silence actually means "all fine".

Built in a day at a Sundai hackathon (Dec 20, 2026).

## Features

- **Leak alerts** to your phone through [ntfy](https://ntfy.sh): "WATER DETECTED", repeated every 5 minutes while still wet, then "All clear".
- **No false alarms from a splash:** water must stay for 3 seconds before alerting.
- **Loose-wire detection:** a pull-up "tap test" tells real water apart from a floating, half-unplugged wire, and sends "Check sensor wiring" and later "Wiring OK again".
- **Offline alerts** through [healthchecks.io](https://healthchecks.io): a ping every 60 seconds, so a power cut or WiFi drop gets reported too. WiFi reconnects on its own.
- **Status LEDs** on the board: green dry, red blinking wet, yellow wiring problem.
- **Demo web pages:** a 60-second animated demo, a virtual Hue room that reacts to alerts, and a project write-up.
- **Secrets kept out of git:** WiFi, ntfy topic and healthchecks URL live in an ignored `secrets.h`.

## Quick start

1. Wire it up: Grove SIG to GPIO32, VCC to 3V3, GND to GND; LEDs on GPIO25/26/27 through 1 kΩ resistors. See [docs/wiring.md](docs/wiring.md).
2. Install the Arduino IDE and the esp32 board package, select **ESP32 Dev Module**. See [docs/setup.md](docs/setup.md).
3. Subscribe to your own ntfy topic in the ntfy app and create a healthchecks.io check (period 1 min, grace 5–10 min, ntfy integration on).
4. Copy `firmware/homealonebots/secrets.example.h` to `secrets.h` and fill it in.
5. Upload `firmware/homealonebots/homealonebots.ino`, then dip the sensor in water.

To view the web pages, open `web/index.html` in a browser.

## Repo layout

```
.
├── README.md
├── LICENSE                     MIT
├── .gitignore                  keeps secrets.h out of git
├── assets/
│   ├── thumbnail.jpg           README / social image
│   └── diagram.png             system diagram
├── firmware/
│   └── homealonebots/
│       ├── homealonebots.ino   ESP32 sketch
│       └── secrets.example.h   copy to secrets.h and fill in
├── web/
│   ├── index.html              project write-up / presentation
│   ├── demo/                   60-second animated demo
│   └── hue-room/               virtual Hue room (simulate or live ntfy)
└── docs/
    ├── wiring.md
    ├── setup.md
    ├── calibration.md
    └── roadmap.md
```

## Roadmap

Next up: whole-home Zigbee leak sensors with Home Assistant, sump level monitoring, an automatic water shutoff valve, and Hue / voice alerts. See [docs/roadmap.md](docs/roadmap.md).

## License

MIT. See [LICENSE](LICENSE).
