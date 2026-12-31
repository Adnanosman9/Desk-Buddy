#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <Adafruit_INA219.h>
#include <Adafruit_NeoPixel.h>


#define I2C_SDA       8
#define I2C_SCL       9
#define PIN_BTN_BOOT  0   // SW2 (IO0) - Cycle / Reset Stats
#define PIN_BTN_MODE  4   // SW3 (IO4) - Switch Display Mode
#define PIN_BTN_ACT   5   // SW4 (IO5) - Action / Pet / Timer Start
#define PIN_RGB       6   // 6x WS2812B via 74AHCT1G125
#define PIN_BUZZER    7   // Passive Buzzer via S8050

#define NUM_LEDS      6
#define SCREEN_W      128
#define SCREEN_H      64

Adafruit_SSD1306 display(SCREEN_W, SCREEN_H, &Wire, -1);
Adafruit_INA219 ina219; // Default address 0x40
Adafruit_NeoPixel strip(NUM_LEDS, PIN_RGB, NEO_GRB + NEO_KHZ800);


enum Mode { MODE_COMPANION, MODE_POWER_METER, MODE_POMODORO };
Mode currentMode = MODE_COMPANION;

// Power Telemetry
float busVoltage = 5.0;
float current_mA = 0.0;
float power_W = 0.0;
float total_mWh = 0.0;
unsigned long lastSampleMs = 0;
bool isCharging = false;
bool wasCharging = false;

// Companion Eye Animation
int eyeOffsetX = 0;
unsigned long nextBlinkMs = 2500;
bool isBlinking = false;
unsigned long petHappyUntil = 0;

// Pomodoro Timer (25 min focus)
const unsigned long POMO_DURATION = 25UL * 60UL * 1000UL;
unsigned long pomoRemaining = POMO_DURATION;
bool pomoRunning = false;
unsigned long lastPomoTick = 0;

// Button Debounce
unsigned long lastBtnMs = 0;

void playTone(int freq, int durationMs) {
  tone(PIN_BUZZER, freq, durationMs);
  delay(durationMs);
  noTone(PIN_BUZZER);
}

void playPlugChime() {
  playTone(880, 70);
  playTone(1318, 110);
}

void playUnplugChime() {
  playTone(1046, 70);
  playTone(659, 100);
}

void updateLEDs() {
  uint32_t color;
  float pulse = (sin(millis() / 400.0) + 1.0) * 0.5; // Smooth 0.0 -> 1.0 wave

  if (currentMode == MODE_POMODORO && pomoRunning) {
    // Warm amber focus glow
    uint8_t r = 180 + (uint8_t)(75 * pulse);
    uint8_t g = 60 + (uint8_t)(30 * pulse);
    color = strip.Color(r, g, 0);
  } else if (isCharging) {
    // Cyan/Green breathing proportional to charging power
    uint8_t g = 80 + (uint8_t)(175 * pulse);
    uint8_t b = (power_W > 7.5) ? 40 : (uint8_t)(160 * pulse);
    color = strip.Color(0, g, b);
  } else {
    // Soft idle desk blue-violet glow
    uint8_t b = 50 + (uint8_t)(60 * pulse);
    color = strip.Color(20, 10, b);
  }

  for (int i = 0; i < NUM_LEDS; i++) {
    strip.setPixelColor(i, color);
  }
  strip.show();
}

void drawCompanionFace() {
  display.clearDisplay();

  // Blink timing
  if (!isBlinking && millis() > nextBlinkMs) {
    isBlinking = true;
    nextBlinkMs = millis() + 140;
  } else if (isBlinking && millis() > nextBlinkMs) {
    isBlinking = false;
    nextBlinkMs = millis() + random(2200, 4800);
    eyeOffsetX = random(-6, 7);
  }

  int leftEyeX = 40 + eyeOffsetX;
  int rightEyeX = 88 + eyeOffsetX;
  int eyeY = 26;

  if (millis() < petHappyUntil || isCharging) {
    // Happy curved charging / petted eyes (^ ^)
    display.fillCircle(leftEyeX, eyeY, 12, SSD1306_WHITE);
    display.fillCircle(leftEyeX, eyeY + 6, 12, SSD1306_BLACK);
    display.fillCircle(rightEyeX, eyeY, 12, SSD1306_WHITE);
    display.fillCircle(rightEyeX, eyeY + 6, 12, SSD1306_BLACK);
  } else if (isBlinking) {
    // Closed blink lines
    display.fillRect(leftEyeX - 12, eyeY - 1, 24, 3, SSD1306_WHITE);
    display.fillRect(rightEyeX - 12, eyeY - 1, 24, 3, SSD1306_WHITE);
  } else {
    // Open expressive eyes with pupils
    display.fillRoundRect(leftEyeX - 11, eyeY - 13, 22, 26, 6, SSD1306_WHITE);
    display.fillRoundRect(rightEyeX - 11, eyeY - 13, 22, 26, 6, SSD1306_WHITE);
    display.fillCircle(leftEyeX + (eyeOffsetX / 2), eyeY, 4, SSD1306_BLACK);
    display.fillCircle(rightEyeX + (eyeOffsetX / 2), eyeY, 4, SSD1306_BLACK);
  }

  // Bottom status bar showing live charging watts
  display.drawFastHLine(0, 50, SCREEN_W, SSD1306_WHITE);
  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);
  display.setCursor(4, 54);
  if (isCharging) {
    display.printf("CHG: %.1fW (%.2fA)", power_W, current_mA / 1000.0);
  } else {
    display.print("IDLE | READY TO CHARGE");
  }

  display.display();
}

void drawPowerMeter() {
  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);

  display.setTextSize(1);
  display.setCursor(0, 0);
  display.print("LIVE POWER TELEMETRY");
  display.drawFastHLine(0, 10, SCREEN_W, SSD1306_WHITE);

  display.setTextSize(2);
  display.setCursor(0, 16);
  display.printf("%.2f W", power_W);

  display.setTextSize(1);
  display.setCursor(0, 38);
  display.printf("V: %.2fV   I: %.0fmA", busVoltage, current_mA);

  display.setCursor(0, 52);
  display.printf("Energy: %.1f mWh", total_mWh);

  display.display();
}

void drawPomodoro() {
  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);

  display.setTextSize(1);
  display.setCursor(0, 0);
  display.print(pomoRunning ? "FOCUS TIMER [RUNNING]" : "FOCUS TIMER [PAUSED]");
  display.drawFastHLine(0, 10, SCREEN_W, SSD1306_WHITE);

  unsigned long totalSec = pomoRemaining / 1000;
  int mins = totalSec / 60;
  int secs = totalSec % 60;

  display.setTextSize(3);
  display.setCursor(18, 20);
  display.printf("%02d:%02d", mins, secs);

  // Progress bar
  int barW = map(pomoRemaining, 0, POMO_DURATION, 0, 120);
  display.drawRect(4, 52, 120, 8, SSD1306_WHITE);
  display.fillRect(4, 52, barW, 8, SSD1306_WHITE);

  display.display();
}

void setup() {
  Serial.begin(115200);
  Wire.begin(I2C_SDA, I2C_SCL);

  pinMode(PIN_BTN_BOOT, INPUT_PULLUP);
  pinMode(PIN_BTN_MODE, INPUT_PULLUP);
  pinMode(PIN_BTN_ACT,  INPUT_PULLUP);
  pinMode(PIN_BUZZER,   OUTPUT);

  strip.begin();
  strip.setBrightness(90);
  strip.show();

  if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    Serial.println("SSD1306 init failed");
  }
  if (!ina219.begin()) {
    Serial.println("INA219 init failed");
  }

  lastSampleMs = millis();
  playPlugChime();
}

void loop() {
  unsigned long now = millis();

  // 1. Sample INA219 Power Sensor every 250ms
  if (now - lastSampleMs >= 250) {
    float dtHours = (now - lastSampleMs) / 3600000.0;
    lastSampleMs = now;

    busVoltage = ina219.getBusVoltage_V();
    current_mA = max(0.0f, ina219.getCurrent_mA());
    power_W    = (busVoltage * current_mA) / 1000.0;
    total_mWh += (busVoltage * current_mA) * dtHours;

    isCharging = (current_mA > 80.0); // Phone connected threshold
    if (isCharging && !wasCharging) {
      playPlugChime();
    } else if (!isCharging && wasCharging) {
      playUnplugChime();
    }
    wasCharging = isCharging;
  }

  // 2. Handle Buttons (with 200ms debounce)
  if (now - lastBtnMs > 200) {
    if (digitalRead(PIN_BTN_MODE) == LOW) {
      currentMode = (Mode)((currentMode + 1) % 3);
      playTone(1000, 40);
      lastBtnMs = now;
    } else if (digitalRead(PIN_BTN_ACT) == LOW) {
      if (currentMode == MODE_COMPANION) {
        petHappyUntil = now + 2000;
        playTone(1400, 60);
      } else if (currentMode == MODE_POMODORO) {
        pomoRunning = !pomoRunning;
        lastPomoTick = now;
        playTone(pomoRunning ? 1200 : 700, 60);
      }
      lastBtnMs = now;
    } else if (digitalRead(PIN_BTN_BOOT) == LOW) {
      // Reset energy counter or Pomodoro timer
      total_mWh = 0.0;
      pomoRemaining = POMO_DURATION;
      pomoRunning = false;
      playTone(800, 80);
      lastBtnMs = now;
    }
  }

  // 3. Update Pomodoro Countdown
  if (pomoRunning && now - lastPomoTick >= 1000) {
    unsigned long elapsed = now - lastPomoTick;
    lastPomoTick = now;
    if (pomoRemaining > elapsed) {
      pomoRemaining -= elapsed;
    } else {
      pomoRemaining = 0;
      pomoRunning = false;
      playPlugChime();
    }
  }

  // 4. Render Screen & Underglow LEDs
  updateLEDs();
  if (currentMode == MODE_COMPANION) drawCompanionFace();
  else if (currentMode == MODE_POWER_METER) drawPowerMeter();
  else drawPomodoro();

  delay(30);
}
