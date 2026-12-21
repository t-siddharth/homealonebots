# Roadmap

Cheapest route first, upgrades later. Prices are rough US estimates from Dec 2026.

## Phase 1: Whole-home leak coverage (about $230)

- Raspberry Pi 4 (2 GB) with a USB-C power supply, running Home Assistant (uses a spare microSD card).
- Home Assistant Connect ZBT-2 Zigbee radio.
- ThirdReality Zigbee leak sensors, 4-pack: sump pit, kitchen and two bathrooms.
- JSN-SR04T waterproof ultrasonic sensor on this ESP32 to watch the sump water level.
- ThirdReality E3 energy-monitoring smart plug on the sump pump, to see that it actually runs.

## Phase 2: Stop the water and survive power cuts (about $155)

- Aqara Valve Controller T1 on the main water shutoff, so a leak can close the valve automatically.
- APC BE425M UPS to keep the hub and network up during short outages.

Open questions before buying: the sump pump's amp rating (for the smart plug) and the main valve's type and size (for the valve controller).

## Phase 3: Backup and more

- Battery backup sump pump.
- More sensors (water heater, washer, under sinks).
- Philips Hue alerts (lights flash red on a leak; `web/hue-room/` simulates this), HomePod / Alexa spoken alerts, and randomized "someone's home" lighting while away.
