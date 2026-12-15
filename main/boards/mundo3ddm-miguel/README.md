# Mundo3DDM Miguelito — board prototype

Experimental ESP32-S3 Super Mini N4R2 target (4 MB flash / 2 MB quad PSRAM). Based on existing Xiaozhi SPI LCD and simplex I2S board patterns (MIT license). **Initial board build succeeded (run 2); generic visual build succeeded (run 4); private portrait revision not yet validated or hardware-tested. Do not flash or wire without verifying the exact development board and modules.**

- GC9A01 240 × 240: SPI driver and experimental Miguel vector face, with native UI fallback for onboarding, alerts and previews. The final personal portrait is intentionally not in the public repository.
- MPU6050: I2C identity verification (WHO_AM_I), 50 Hz accel/gyro sampling, stable posture and motion classifier. Provisional +Y up / +X side / +Z face axis map; calibrate before use.
- I2S: separate 16 kHz microphone and 24 kHz speaker interface using existing codec driver. Proposed INMP441/MAX98357A modules pending purchase; no tested audio, echo cancellation or voice integration.
- Backlight: no GPIO control in this revision. Verify module BL requirements before powering.
- GPIO map in config.h is provisional. Avoid reserved flash/PSRAM, USB and strapping pins; BOOT uses the board's existing GPIO0 button if present. Verify supply, common ground, logic levels, pin availability and speaker wiring before connection.
- Build setup: ESP-IDF per repository README. Run idf.py set-target esp32s3, then idf.py menuconfig; select Mundo3DDM Miguel (ESP32-S3) and Portuguese (Brazil), verify 4 MB flash, quad PSRAM and partitions/v2/4m.csv, then idf.py build. Initial board build validated in GitHub Actions run 2. This visual revision requires a fresh build.
- Do not distribute stock OTA firmware to this custom board. Confirm backend and OTA compatibility before connecting a prototype.
- Visual prototype: stable expression, 2–4 second blink intervals, mapped conversation emotions, listening/speaking indicators and approximate mouth animation based on PCM amplitude. Future: validated personal portrait, clocks, gestures, local configuration, hardware calibration of lip sync, privacy controls and offline behavior.

## N4R2 memory target

The board variant overrides upstream defaults: 4 MiB flash, quad PSRAM, `partitions/v2/4m.csv` (2.9375 MiB factory app, 1 MiB assets). CI checks selected configuration and merged image size. No conventional A/B firmware OTA slot is available; update by USB. Xiaozhi server activation/configuration is retained. Wake word remains disabled for this experimental build. The 2 MiB PSRAM capacity, default assets, private portrait size and runtime heap must be validated on actual hardware. Do not flash previous N16R8 artifacts. GPIO map remains provisional.

## Private portrait package

The public build never contains the personal portrait. A separately supplied ZIP contains
`main/boards/mundo3ddm-miguel/private/miguel_portrait_data.h` for local builds only.
Extract it at the root of a local checkout of this branch. The private directory is
ignored by Git; do not force-add it or upload personalized binaries to public CI/releases.

The optional renderer reconstructs the base plus expression, eyelid and mouth patches
into one 115,200-byte RGB565 PSRAM buffer. It keeps the generic face if the pack is absent
or allocation fails. The pack uses the previously approved simulator frames, not newly
generated faces. Mouth poses now follow the decoded PCM amplitude via the board-local audio codec.
This is approximate amplitude-driven lip motion, not phoneme or viseme recognition;
DMA buffering and thresholds must be tuned on the physical device. Neutral and happy
portraits have compatible mouth patches; other expressions remain static while speaking. Sleep shows the clock per user request; wink asset remains reserved.

Local build (ESP-IDF as documented above):
`python scripts/build.py mundo3ddm-miguel --name mundo3ddm-miguel --language pt-BR --wake-word disabled`

Run `git status --short` before committing and keep the pack, previews and compiled
personalized firmware private. The local personalized build still needs size, compilation,
RGB565 color and physical display validation. CI tests the public code, not the personal images.

## Clock prototype

Four original programmatic designs (240x240): Classic Red (white/red analog), Neon Blue (blue digital with seconds ring), Sport Red (red/white digital), Black & White (black/white analog with red seconds). No battery indicator or brand text. Displays date and weekday. Initial defaults chosen for this revision: Classic Red by day, Black & White by night, 21:00–06:00. NVS namespace miguel_clock stores day/night style indices 0–3, night_start/night_end hours and number_color RGB (or -1 for default); clock settings now exposed in the local Wi-Fi provisioning portal. No automatic periodic clock. Explicit request displays it for ten seconds after returning to idle with valid time. Pending requests expire after 60 seconds. Sleep or permanent clock mode keeps it visible while idle; conversation/alerts temporarily take priority. Waking restores avatar unless permanent mode remains selected. Uses existing Xiaozhi server-supplied local time convention; correct timezone needs device validation. MCP tool self.miguel.clock.get_time returns the synchronized device hour/minute without modifying display mode. A question such as 'que horas sao?' should receive a spoken answer in Brazilian Portuguese, retaining the face; clock.show is reserved for explicitly requesting the visual clock. The existing self.miguel.clock.set_only and self.miguel.sleep.set control persistent visual modes. Backend tool selection and spoken response are not yet validated; actual speech depends on the Xiaozhi voice backend. Sleep is a visual state, not microphone mute. Motion-triggered sleep/wake now calls the clock policy. Double-tap is deferred until physical calibration; no periodic clock. Permanent mode and sleep reset on reboot. Spoken greeting and birthday code added; final voice and backlight dimming are pending. Public CI validates the software, not the physical display or private portrait.

## Motion prototype

MPU6050 register reference: InvenSense MPU-6000/6050 Register Map, rev 4.2. Sensor runs in a separate FreeRTOS task, nominal 50 Hz. Provisional thresholds: stable lying/upright for 800 ms sleeps/wakes; stable side/upside-down surprises; gentle motion makes happy; sustained rapid motion makes confused. Expressions last three seconds, with a 2.5 s motion cooldown; conversation has priority. Motion faults do not stop normal avatar or audio. Physical mounting, axes, thresholds and gesture accuracy are not validated. No automatic sleep from inactivity. No impact or hard shaking required; use gentle handling during calibration.

## Spoken greetings and birthday prototype

First explicit call/activation of each period triggers a spoken greeting before listening: 06–12 morning, 12–18 afternoon, 18–06 evening. No unattended greeting. Further explicit greetings within the conversation are handled by the voice backend, using the device's actual local time even when the user's greeting differs; backend behavior still needs verification. Initial build has wake word disabled; Earlier bench firmware used BOOT. Customer operation must be voice-only: Oi, Miguelito; plain Miguel must not activate it. Recognition model still needs implementation and physical validation. Automatic birthday greeting occurs once on the configured date, when idle and awake, not in clock-only mode. No date by default. NVS saves last greeting period and birthday date across reboot. Local clips are generic synthetic eSpeak pt-BR for testing, not the final Xiaozhi voice; mouth uses playback PCM. CI generates clips with scripts/generate_miguel_speech.py. Initial phone configuration uses the existing Wi-Fi provisioning portal, with greeting/birthday switches and day/month; full separate client panel, custom names and exact final voice remain pending. Physical audio and wake word tests required.

## Product identity

The customer-facing avatar is named Miguelito. The existing repository name, branch, board target, MCP identifiers, source names and NVS keys remain unchanged for compatibility. The approved private face and clock designs are unchanged by this rename.

## Initial phone configuration

The earlier bench revision used a long BOOT press. That callback has been removed. The initial Wi-Fi portal is expected to start automatically with no configured network; later reconfiguration from a phone without a button is pending. Join the Mundo3DDM-XXXX network and open the address shown by the device. Clock section: day and night styles 0–3, start/end hours, optional RGB hex color (blank restores model default). Voice section: greeting and birthday switches and day/month. Save settings, then reconnect to normal Wi-Fi via the portal. Clock preferences reload on next clock display; greeting preferences read from NVS when evaluated. No continuous configuration server. This uses the existing portal, not a polished dedicated mobile-only UI; portal access is not technically restricted to phones. Actual network behavior, access protection and appearance need testing before distribution. The clock still appears only on request, sleep or permanent clock mode. No display brightness control yet.

## Wake phrase guard

Customer phrase: Oi, Miguelito. The board-specific policy accepts only this exact display label and refuses to start wake detection if a model publishes any other or multiple labels. This is a metadata/event guard, not a Portuguese acoustic model. Current CI still uses --wake-word disabled. Physical BOOT is reserved for hardware flashing/recovery; the board no longer registers application button callbacks. Current firmware cannot initiate conversation until the wake model is integrated. See docs/miguel/voice-setup.md for research limitations and physical acceptance tests.

## Voice-only release requirement

No physical user-operation button. Do not ship the current experimental build with wake word disabled. Preserve the previous bench firmware in Git history. The product requires a validated local Portuguese wake model, automatic first-time Wi-Fi onboarding and a button-free settings/recovery flow. No hardware or acoustic validation yet.

## Simplified customer settings (2026-12-15)
Supersedes the earlier four-style clock and advanced portal descriptions above. One fixed Neon Blue clock, no color/style selection. Existing Wi-Fi onboarding plus four simple groups: identity (name, immutable activation date), volume (0–100%), automatic night schedule (22–06 default, optional, whole hours), birthday (day/month; 0/0 disables). The date is stored once on successful backend activation with synchronized time; prior installations without a date cannot reconstruct their original activation. Name is independent of the fixed, not-yet-implemented wake phrase. During scheduled night the clock appears while idle; conversation still has priority. Existing manual clock requests and permanent mode remain. No periodic daytime clock. The existing provisioning portal is reused; dedicated always-accessible mobile page, slider/date-picker widgets, button-free re-entry and physical validation remain pending. Advanced OTA/search-key/sleep groups are hidden only for Miguelito. Public CI does not contain the private portrait.
