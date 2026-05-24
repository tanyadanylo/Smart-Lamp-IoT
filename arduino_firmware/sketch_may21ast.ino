#include <ESP8266WiFi.h>
#include <ESP8266WebServer.h>
#include <FastLED.h>
#include <IRremoteESP8266.h>
#include <IRrecv.h>
#include <IRutils.h>

const char* ssid = "smart-lamp"; 
ESP8266WebServer server(80);

#define LED_PIN    D6
#define NUM_LEDS   20
#define LED_TYPE   WS2812B
#define COLOR_ORDER GRB
#define RECV_PIN   D5
#define SENSOR_PIN A0 

CRGB leds[NUM_LEDS];
IRrecv irrecv(RECV_PIN);
decode_results results;

bool isOn = true;
uint8_t currentBrightness = 100;
CRGB currentColor = CRGB::White;
String currentMode = "MODE_STATIC";

void applyCommand(String cmd) {
    Serial.print("=== ВИКОНУЮ КОМАНДУ: ");
    Serial.println(cmd);

    if (cmd == "POWER_ON") isOn = true;
    else if (cmd == "POWER_OFF") { isOn = false; fill_solid(leds, NUM_LEDS, CRGB::Black); }
    else if (cmd == "BRIGHT_UP") { currentBrightness = qadd8(currentBrightness, 25); FastLED.setBrightness(currentBrightness); }
    else if (cmd == "BRIGHT_DOWN") { currentBrightness = qsub8(currentBrightness, 25); FastLED.setBrightness(currentBrightness); }
    
    else if (cmd == "COLOR_RED") { isOn = true; currentMode = "MODE_STATIC"; currentColor = CRGB(0xFF0400); }
    else if (cmd == "COLOR_GREEN") { isOn = true; currentMode = "MODE_STATIC"; currentColor = CRGB(0x097C0F); }
    else if (cmd == "COLOR_BLUE") { isOn = true; currentMode = "MODE_STATIC"; currentColor = CRGB(0x085495); }
    else if (cmd == "COLOR_WHITE") { isOn = true; currentMode = "MODE_STATIC"; currentColor = CRGB::White; }
    
    else if (cmd == "COLOR_LIGHT_RED") { isOn = true; currentMode = "MODE_STATIC"; currentColor = CRGB(0xFF3B30); }
    else if (cmd == "COLOR_LIGHT_GREEN") { isOn = true; currentMode = "MODE_STATIC"; currentColor = CRGB(0x00A93E); }
    else if (cmd == "COLOR_LIGHT_BLUE") { isOn = true; currentMode = "MODE_STATIC"; currentColor = CRGB(0x0772D0); }
    
    else if (cmd == "COLOR_ORANGE") { isOn = true; currentMode = "MODE_STATIC"; currentColor = CRGB(0xFF8C00); }
    else if (cmd == "COLOR_TURQUOISE") { isOn = true; currentMode = "MODE_STATIC"; currentColor = CRGB(0x00536C); }
    else if (cmd == "COLOR_PURPLE") { isOn = true; currentMode = "MODE_STATIC"; currentColor = CRGB(0x51009C); }
    
    else if (cmd == "COLOR_LIGHT_ORANGE") { isOn = true; currentMode = "MODE_STATIC"; currentColor = CRGB(0xFF903C); }
    else if (cmd == "COLOR_DARK_TURQUOISE") { isOn = true; currentMode = "MODE_STATIC"; currentColor = CRGB(0x0E5255); }
    else if (cmd == "COLOR_LIGHT_PURPLE") { isOn = true; currentMode = "MODE_STATIC"; currentColor = CRGB(0x634281); }
    
    else if (cmd == "COLOR_YELLOW") { isOn = true; currentMode = "MODE_STATIC"; currentColor = CRGB(0xFFD000); }
    else if (cmd == "COLOR_DARK_BLUE") { isOn = true; currentMode = "MODE_STATIC"; currentColor = CRGB(0x174268); }
    else if (cmd == "COLOR_PINK") { isOn = true; currentMode = "MODE_STATIC"; currentColor = CRGB(0xFF00AE); }
    
    else if (cmd == "MODE_FLASH") { isOn = true; currentMode = "MODE_FLASH"; }
    else if (cmd == "MODE_STROBE") { isOn = true; currentMode = "MODE_STROBE"; }
    else if (cmd == "MODE_FADE") { isOn = true; currentMode = "MODE_FADE"; }
    else if (cmd == "MODE_SMOOTH") { isOn = true; currentMode = "MODE_SMOOTH"; }
}

void setup() {
    Serial.begin(115200);
    delay(1000); 
    Serial.println("\n--- Система запущена ---");

    FastLED.addLeds<LED_TYPE, LED_PIN, COLOR_ORDER>(leds, NUM_LEDS).setCorrection(TypicalLEDStrip);
    FastLED.setBrightness(currentBrightness);
    irrecv.enableIRIn();
    Serial.println("ІЧ-приймач активовано");

    WiFi.mode(WIFI_AP);
    WiFi.softAP(ssid);
    Serial.println("Wi-Fi точка доступу створена");

    server.on("/command", []() {
        String cmd = server.arg("value");
        applyCommand(cmd);
        server.send(200, "text/plain", "OK");
    });

    server.on("/sensor", []() {
        int rawValue = analogRead(SENSOR_PIN);
        int percentValue = map(rawValue, 0, 1023, 0, 100);
        if(percentValue < 0) percentValue = 0;
        if(percentValue > 100) percentValue = 100;

        String json = "{\"light_level_percent\":" + String(percentValue) + "}";
        server.send(200, "application/json", json);
    });

    server.begin();
    Serial.println("Веб-сервер запущено");
}

void handleEffects() {
    if (!isOn) {
        EVERY_N_MILLISECONDS(100) {
            fill_solid(leds, NUM_LEDS, CRGB::Black);
            FastLED.show();
        }
        return;
    }

    if (currentMode == "MODE_STATIC") {
        fill_solid(leds, NUM_LEDS, currentColor);
    } 
    else if (currentMode == "MODE_SMOOTH") {
        EVERY_N_MILLISECONDS(20) {
            static uint8_t hue = 0;
            fill_rainbow(leds, NUM_LEDS, hue++, 7);
        }
    }
    else if (currentMode == "MODE_FADE") {
        EVERY_N_MILLISECONDS(25) {
            static int8_t fadeAmount = 3;
            static uint8_t dynamicBrightness = 50;
            dynamicBrightness += fadeAmount;
            if (dynamicBrightness >= 255 || dynamicBrightness <= 15) fadeAmount = -fadeAmount;
            FastLED.setBrightness(dynamicBrightness);
            fill_solid(leds, NUM_LEDS, currentColor);
        }
    }
    else if (currentMode == "MODE_FLASH") {
        EVERY_N_MILLISECONDS(300) {
            static bool state = false;
            state = !state;
            fill_solid(leds, NUM_LEDS, state ? currentColor : CRGB::Black);
            FastLED.setBrightness(currentBrightness); 
        }
    }
    else if (currentMode == "MODE_STROBE") {
        EVERY_N_MILLISECONDS(50) {
            static bool strobeState = false;
            strobeState = !strobeState;
            fill_solid(leds, NUM_LEDS, strobeState ? currentColor : CRGB::Black);
            FastLED.setBrightness(currentBrightness);
        }
    }
    
    EVERY_N_MILLISECONDS(20) {
        FastLED.show();
    }
}

void loop() {
    server.handleClient(); 

    if (irrecv.decode(&results)) { 
        uint32_t code = (uint32_t)results.value;
        Serial.print("Датчик зловив сигнал: 0x");
        Serial.println(code, HEX);

        switch (code) {
            case 0xFF52AD: applyCommand("POWER_ON"); break; 
            case 0xFF42BD: applyCommand("POWER_OFF"); break;
            case 0xFF629D: applyCommand("BRIGHT_UP"); break;
            case 0xFA0857: 
            case 0xFFA857: applyCommand("BRIGHT_DOWN"); break;
            
            case 0xFF6897: applyCommand("COLOR_RED"); break;
            case 0xFF9867: applyCommand("COLOR_GREEN"); break;
            case 0xFFB04F: applyCommand("COLOR_BLUE"); break;
            case 0xFF30CF: applyCommand("COLOR_WHITE"); break;
            
            case 0xFF18E7: applyCommand("COLOR_ORANGE"); break;
            case 0xFF7A85: applyCommand("COLOR_TURQUOISE"); break;
            case 0xFF10EF: applyCommand("COLOR_PURPLE"); break;
            case 0xFF38C7: applyCommand("COLOR_YELLOW"); break;
            case 0xFF5AA5: applyCommand("COLOR_DARK_BLUE"); break;
            case 0xFF4AB5: applyCommand("COLOR_PINK"); break;
            
            case 0xBC43FF00: applyCommand("MODE_FLASH"); break;
            case 0xFFC23D: applyCommand("MODE_FADE"); break;
            case 0xFF22DD: applyCommand("MODE_SMOOTH"); break;
            
            case 0xFFFFFFFF: break;
            
            default: Serial.println("-> Код не знайдено в базі (switch)"); break;
        }
        irrecv.resume();
    }
    handleEffects();
}