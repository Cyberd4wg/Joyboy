#include <Arduino.h>    // Core Arduino Library
#include <SPI.h>        // SPI communication (for SD card)
#include <SD.h>         // Read/write the SD card
#include <Wire.h>       // I2C communication
#include <U8g2lib.h>    // OLED drawing
#include <vector>       // Dynamic lists for songs, playlists, and games
#include "Audio.h"      // ESP32-audioI2S

//============================== BITMAP =====================================
// ' icon_music', 16x16px
const unsigned char epd_bitmap__icon_music [] PROGMEM = {
	0x00, 0x00, 0x00, 0x00, 0x00, 0x30, 0x01, 0xf0, 0x07, 0xd0, 0x06, 0x10, 0x04, 0x10, 0x04, 0x10, 
	0x04, 0x10, 0x04, 0x70, 0x1c, 0xf0, 0x3c, 0xf0, 0x3c, 0x60, 0x18, 0x00, 0x00, 0x00, 0x00, 0x00
};
// ' icon_settings', 16x16px
const unsigned char epd_bitmap__icon_settings [] PROGMEM = {
	0x00, 0x00, 0x01, 0x80, 0x1a, 0x58, 0x26, 0x64, 0x20, 0x04, 0x10, 0x08, 0x31, 0x8c, 0x42, 0x42, 
	0x42, 0x42, 0x31, 0x8c, 0x10, 0x08, 0x20, 0x04, 0x26, 0x64, 0x1a, 0x58, 0x01, 0x80, 0x00, 0x00
};
// ' icon_games', 16x16px
const unsigned char epd_bitmap__icon_games [] PROGMEM = {
	0x00, 0x00, 0x00, 0x80, 0x01, 0x00, 0x00, 0x80, 0x01, 0x80, 0x1d, 0x38, 0x23, 0xc4, 0x48, 0x12, 
	0x5d, 0xaa, 0x48, 0x12, 0x41, 0x82, 0x26, 0x64, 0x24, 0x24, 0x18, 0x18, 0x00, 0x00, 0x00, 0x00
};
// Array of all bitmaps for convenience. (Total bytes used to store images in PROGMEM = 144)
const unsigned char* bitmap_icon[3] = {
	epd_bitmap__icon_music,
	epd_bitmap__icon_games,
	epd_bitmap__icon_settings
};


// ' scroll_bar', 8x8px
const unsigned char epd_bitmap__scroll_bar [] PROGMEM = {
	0x00, 0x07, 0x07, 0x07, 0x07, 0x07, 0x07, 0x07
};

// ' scroll_path', 8x64px
const unsigned char epd_bitmap__scroll_path [] PROGMEM = {
	0x00, 0x02, 0x00, 0x02, 0x00, 0x02, 0x00, 0x02, 0x00, 0x02, 0x00, 0x02, 0x00, 0x02, 0x00, 0x02, 
	0x00, 0x02, 0x00, 0x02, 0x00, 0x02, 0x00, 0x02, 0x00, 0x02, 0x00, 0x02, 0x00, 0x02, 0x00, 0x02, 
	0x00, 0x02, 0x00, 0x02, 0x00, 0x02, 0x00, 0x02, 0x00, 0x02, 0x00, 0x02, 0x00, 0x02, 0x00, 0x02, 
	0x00, 0x02, 0x00, 0x02, 0x00, 0x02, 0x00, 0x02, 0x00, 0x02, 0x00, 0x02, 0x00, 0x02, 0x00, 0x00
};

// ' item_sel_bg', 128x24px
const unsigned char epd_bitmap__item_sel_bg [] PROGMEM = {
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 
	0x1f, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0x80, 
	0x20, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x40, 
	0x40, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x60, 
	0x40, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x60, 
	0x40, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x60, 
	0x40, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x60, 
	0x40, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x60, 
	0x40, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x60, 
	0x40, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x60, 
	0x40, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x60, 
	0x40, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x60, 
	0x40, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x60, 
	0x40, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x60, 
	0x40, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x60, 
	0x40, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x60, 
	0x40, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x60, 
	0x40, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x60, 
	0x40, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x60, 
	0x40, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x60, 
	0x3f, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xc0, 
	0x1f, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0x80, 
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00
};

// ' Joyboy', 112x38px
const unsigned char epd_bitmap__Joyboy [] PROGMEM = {
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 
	0x00, 0x00, 0x00, 0x00, 0x00, 0x0f, 0x80, 0x03, 0xff, 0xc0, 0x00, 0x00, 0x00, 0x00, 0x80, 0x00, 
	0x00, 0x00, 0x00, 0x3f, 0xf0, 0x03, 0xff, 0xc0, 0x00, 0x00, 0x01, 0x81, 0x70, 0x00, 0x61, 0xff, 
	0x00, 0x7f, 0xfc, 0x00, 0xff, 0x00, 0x00, 0x00, 0x07, 0xc2, 0x00, 0x00, 0x73, 0xff, 0x80, 0xe0, 
	0x7f, 0x00, 0xff, 0x00, 0x00, 0x00, 0x1f, 0xc1, 0x00, 0x10, 0x7f, 0xff, 0xc0, 0xc0, 0x3f, 0x00, 
	0x7c, 0x00, 0x01, 0x00, 0xff, 0xe0, 0x30, 0x1c, 0x3f, 0xc7, 0xe1, 0xc0, 0x1f, 0xc0, 0x7c, 0x00, 
	0x01, 0x03, 0xff, 0xa0, 0x70, 0x1f, 0x17, 0x83, 0xe1, 0x80, 0x07, 0xc0, 0xf0, 0x00, 0x03, 0x8f, 
	0xfe, 0x40, 0xf0, 0x1f, 0x17, 0x01, 0xe1, 0x84, 0x03, 0xf0, 0xf0, 0x00, 0x0e, 0xff, 0xfe, 0x81, 
	0xf8, 0x1f, 0x17, 0x01, 0xe0, 0xc4, 0x01, 0xf0, 0xc0, 0x00, 0x03, 0x9f, 0x9e, 0x83, 0xf8, 0x1f, 
	0x96, 0x03, 0xe0, 0x6c, 0xa1, 0xf1, 0xc0, 0x00, 0x01, 0x1e, 0x1e, 0x86, 0xfc, 0x3f, 0x96, 0x03, 
	0xc2, 0x38, 0x40, 0xff, 0x00, 0x00, 0x01, 0x0c, 0x1e, 0x87, 0x7c, 0x3e, 0x56, 0x0f, 0x87, 0x00, 
	0xa0, 0xff, 0x10, 0x00, 0x00, 0x00, 0x1e, 0x81, 0xfe, 0x3c, 0x56, 0x1e, 0x1f, 0x80, 0x00, 0x7f, 
	0x08, 0x80, 0x00, 0x00, 0x1e, 0x80, 0x7f, 0x7c, 0x96, 0x1f, 0x0e, 0x00, 0x00, 0x7f, 0x05, 0x00, 
	0x00, 0x00, 0x1e, 0x80, 0x1f, 0xfd, 0x96, 0x3f, 0xc4, 0x0f, 0x80, 0x3c, 0x02, 0x00, 0x00, 0x00, 
	0x0e, 0x87, 0xcf, 0xf9, 0x16, 0x7f, 0xe0, 0x3f, 0xf8, 0x3c, 0x05, 0x00, 0x00, 0x00, 0x0e, 0x8c, 
	0x67, 0xf9, 0x16, 0x73, 0xf0, 0x71, 0xf8, 0x3c, 0x08, 0x80, 0x00, 0x00, 0x0e, 0x88, 0x33, 0xfa, 
	0x16, 0x60, 0xf8, 0x60, 0x78, 0x3c, 0x00, 0x40, 0x00, 0x00, 0x0e, 0x98, 0x71, 0xf2, 0x16, 0x60, 
	0x78, 0x40, 0x38, 0x3c, 0x00, 0x00, 0x00, 0x00, 0x0e, 0x9a, 0x51, 0xf2, 0x16, 0x20, 0x3c, 0xc9, 
	0x18, 0x2c, 0x1c, 0x00, 0x01, 0x00, 0x1e, 0xb2, 0x99, 0xf4, 0x16, 0x30, 0x3c, 0xc9, 0x1c, 0x2c, 
	0x22, 0x00, 0x01, 0xc0, 0x1e, 0xb1, 0x1b, 0xc8, 0x16, 0x18, 0x3c, 0xc9, 0x0c, 0x2c, 0x61, 0x00, 
	0x00, 0xe0, 0x1e, 0xb2, 0x9b, 0xc9, 0x17, 0x00, 0x3c, 0xc9, 0x0c, 0x2c, 0x31, 0x00, 0x00, 0xf0, 
	0x3e, 0xb4, 0x93, 0x91, 0x17, 0x80, 0x78, 0xe0, 0x0c, 0x2c, 0x03, 0x00, 0x00, 0x7c, 0x3e, 0x90, 
	0x73, 0x93, 0x97, 0xc0, 0xf8, 0xe0, 0x0c, 0x2c, 0x03, 0x00, 0x00, 0x3e, 0x7e, 0x98, 0x23, 0xa6, 
	0xd7, 0xe1, 0xf0, 0x70, 0x0c, 0x2c, 0x03, 0x00, 0x00, 0x1f, 0xfc, 0x8c, 0x67, 0x23, 0x97, 0xff, 
	0xf0, 0x78, 0x0c, 0x2c, 0x06, 0x00, 0x00, 0x1f, 0xfd, 0x8f, 0xc7, 0x41, 0x1f, 0xff, 0xe2, 0x7c, 
	0x18, 0x2e, 0x0c, 0x00, 0x00, 0x0b, 0xf9, 0x03, 0x86, 0x41, 0x1f, 0xff, 0xc5, 0x7e, 0x30, 0x5f, 
	0x38, 0x00, 0x00, 0x05, 0xfa, 0x00, 0x0e, 0x80, 0x3e, 0x7f, 0x82, 0x0f, 0xe0, 0xbf, 0xf0, 0x00, 
	0x00, 0x02, 0x72, 0x00, 0x0d, 0x00, 0x7c, 0x3f, 0x00, 0x03, 0xc1, 0xff, 0xc0, 0x00, 0x00, 0x01, 
	0x84, 0x00, 0x1a, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x78, 0x00, 
	0x34, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xf8, 0x00, 
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xc0, 0x00, 0x00, 0x00, 
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 
	0x00, 0x00, 0x00, 0x00
};

// ' Author', 72x11px
const unsigned char epd_bitmap__Author [] PROGMEM = {
	0x3f, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xfc, 0x40, 0x00, 0x3f, 0xff, 0x7f, 0xff, 0xbf, 
	0xff, 0xfa, 0x84, 0x00, 0x3e, 0x7f, 0x7f, 0xff, 0xb3, 0xfe, 0x3d, 0x84, 0x00, 0x3d, 0xad, 0x1c, 
	0xc6, 0x3d, 0x75, 0xbd, 0x87, 0x24, 0x3d, 0xed, 0x68, 0x5d, 0xb1, 0x55, 0xbd, 0x84, 0xa4, 0x3d, 
	0xb1, 0x6b, 0xdd, 0xad, 0x56, 0x3d, 0x84, 0x9c, 0x3e, 0x7d, 0x1c, 0xde, 0x31, 0xaf, 0xbd, 0x83, 
	0x04, 0x3f, 0xe3, 0xff, 0xff, 0xff, 0xfc, 0x7d, 0x80, 0x38, 0x3f, 0xff, 0xff, 0xff, 0xff, 0xff, 
	0xf9, 0x40, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x02, 0x3f, 0xff, 0xff, 0xff, 0xff, 0xff, 
	0xff, 0xff, 0xfc
};

//======================= PIN DEFINITIONS =====================
// I2S Audio (PCM5102A)
#define I2S_LRCK 4  // LRCK Pin
#define I2S_DOUT 5  // DIN Pin
#define I2S_BCK  6  // BCK Pin

// SD Card
#define SD_CS     10 // D3/CS Pin
#define SPI_MOSI  11 // CMD/MOSI Pin
#define SPI_MISO  13 // D0/MISO Pin
#define SPI_SCK   12 // SCK/CLK Pin

// OLED Display (I2C)
#define OLED_SDA 8  // SDA Pin
#define OLED_SLC 9  // SCL Pin

// Battery ADC (Connect via 1:1 voltage divider from LiPo BAT+)
#define BATTERY_ADC_PIN 3

// Buttons (Active LOW with internal pull-ups)
#define BUTTON_UP_PIN     1
#define BUTTON_DOWN_PIN   2
#define BUTTON_LEFT_PIN   7
#define BUTTON_RIGHT_PIN  14
#define BUTTON_A_PIN      15
#define BUTTON_B_PIN      16
#define BUTTON_START_PIN  17
#define BUTTON_SELECT_PIN 18


//============================ GLOBAL OBJECTS & STATES ===========================
U8G2_SSD1306_128X64_NONAME_F_HW_I2C u8g2(U8G2_R0, /* reset=*/ U8X8_PIN_NONE, OLED_SLC, OLED_SDA);
Audio audio;
// Top-Level AppState (appscreen)
enum AppState {
	STATE_BOOT_SCREEN,
	STATE_MAIN_MENU,
	STATE_MUSIC_PLAYER,
	STATE_GAME_LIBRARY,
	STATE_SETTINGS
};
AppState currentState = STATE_BOOT_SCREEN;

// Second-Level MusicSubState
enum MusicSubState {
	MUSIC_ROOT_MENU,     // "All Songs" vs "Playlists"
	MUSIC_ALL_SONGS,     // List of all MP3s
	MUSIC_PLAYLIST_DIR,  // List of playlist files
	MUSIC_PLAYLIST_VIEW, // Songs inside selected playlist
	MUSIC_NOW_PLAYING    // Playback screen
};
MusicSubState musicState = MUSIC_ROOT_MENU;

// Global Settings & Audio State
int currentVolume = 12; // 0 to 21
bool audioEnded = false;
bool exitComboTriggered = false;

// Audio end-of-file callback
void audio_eof_mp3(const char *info) {
	audioEnded = true;
}

//=========================== HELPER FUNCTIONS ===========================
bool isPressed(uint8_t pin) {
static unsigned long lastPress[40] = {0};
	if (pin < 40 && digitalRead(pin) == LOW && (millis() - lastPress[pin] > 200)) {
		lastPress[pin] = millis();
		return true;
	}
	return false;
}

bool checkExitCombo() {
static unsigned long comboStartTime = 0;
bool bothPressed = (digitalRead(BUTTON_A_PIN) == LOW && digitalRead(BUTTON_START_PIN) == LOW);
	if (bothPressed) {
	if (comboStartTime == 0) comboStartTime = millis();
	if (millis() - comboStartTime >= 1000) { // Hold for 1 second
		exitComboTriggered = true;
		return true;
		}
	} else {
		comboStartTime = 0;
	if (digitalRead(BUTTON_A_PIN) == HIGH && digitalRead(BUTTON_START_PIN) == HIGH) {
		exitComboTriggered = false;
		}
	}
	return false;
}

void drawScrollingList(const char* title, const std::vector<String>& items, int cursor) {
	u8g2.clearBuffer();
	u8g2.setFont(u8g2_font_6x10_tr);
	u8g2.drawStr(2, 10, title);
	u8g2.drawHLine(0, 12, 128);
	if (items.empty()) {
		u8g2.drawStr(10, 36, "No files found");
		u8g2.sendBuffer();
		return;
	}

	int startIdx = max(0, cursor - 1);
	for (int i = 0; i < 3; i++) {
	int idx = startIdx + i;
	if (idx >= (int)items.size()) break;
	int yPos = 26 + (i * 15);
	String label = items[idx];
	int slash = label.lastIndexOf('/');
	if (slash >= 0) label = label.substring(slash + 1);
	if (idx == cursor) {
		u8g2.drawBox(0, yPos - 10, 120, 13);
		u8g2.setDrawColor(0);
		u8g2.drawStr(4, yPos, label.substring(0, 19).c_str());
		u8g2.setDrawColor(1);
	} else {
		u8g2.drawStr(4, yPos, label.substring(0, 19).c_str());
		}
	}
	u8g2.sendBuffer();
}

//=========================== SETUP ===========================
void setup() {
	Serial.begin(115200);

	pinMode(BUTTON_UP_PIN, INPUT_PULLUP);
	pinMode(BUTTON_DOWN_PIN, INPUT_PULLUP);
	pinMode(BUTTON_LEFT_PIN, INPUT_PULLUP);
	pinMode(BUTTON_RIGHT_PIN, INPUT_PULLUP);
	pinMode(BUTTON_A_PIN, INPUT_PULLUP);
	pinMode(BUTTON_B_PIN, INPUT_PULLUP);
	pinMode(BUTTON_START_PIN, INPUT_PULLUP);
	pinMode(BUTTON_SELECT_PIN, INPUT_PULLUP);

	u8g2.begin();
	u8g2.setBitmapMode(1);

// Initialize SD Card
SPI.begin(SPI_SCK, SPI_MISO, SPI_MOSI, SD_CS);
	if (!SD.begin(SD_CS)) {
		u8g2.clearBuffer();
		u8g2.setFont(u8g2_font_7x13_mr);
		u8g2.drawStr(10, 35, "SD Card Failed!");
		u8g2.sendBuffer();
		while (1);
	}

// Initialize PCM5102A I2S Audio
audio.setPinout(I2S_BCK, I2S_LRCK, I2S_DOUT);
audio.setVolume(currentVolume);
}

//=========================== BOOT SCREEN ===========================
unsigned long previousMillis = 0;
const long blinkInterval = 500;
bool showText = true;

void runBootScreen() {
	unsigned long currentMillis = millis();

	if (currentMillis - previousMillis >= blinkInterval) {
		previousMillis = currentMillis;
		showText = !showText;
	}
		u8g2.clearBuffer();
		u8g2.drawBitmap(8, 4, 112 / 8, 38, epd_bitmap__Joyboy);
		u8g2.drawBitmap(28, 43, 72 / 8, 11, epd_bitmap__Author);
		u8g2.setFont(u8g2_font_04b_03b_tr);
	if (showText) {
	u8g2.drawStr(39, 62, "PRESS START");
	}
	u8g2.sendBuffer();

	if (isPressed(BUTTON_START_PIN)) {
		currentState = STATE_MAIN_MENU;
	}
}

//=========================== MAIN MENU ===========================
const int NUM_ITEMS = 3;
char menu_items[NUM_ITEMS][20] = {
	{"Music"},
	{"Games"},
	{"Settings"}
};

int item_selected = 0;
int screenHeight = 64;
int thumbHeight = 8;
int maxScrollY = screenHeight - thumbHeight;

void runMainMenu() {
	if (isPressed(BUTTON_UP_PIN)) {
		item_selected = (item_selected - 1 + NUM_ITEMS) % NUM_ITEMS;
	}

	if (isPressed(BUTTON_DOWN_PIN)) {
		item_selected = (item_selected + 1) % NUM_ITEMS;
	}

	int scroll_height = (NUM_ITEMS > 1) ? (maxScrollY * item_selected) / (NUM_ITEMS - 1) : 0;
	int item_sel_previous = (item_selected - 1 + NUM_ITEMS) % NUM_ITEMS;
	int item_sel_next = (item_selected + 1) % NUM_ITEMS;

	u8g2.clearBuffer();
	u8g2.drawBitmap(120, 0, 8 / 8, 64, epd_bitmap__scroll_path);
	u8g2.drawBitmap(0, 20, 128 / 8, 24, epd_bitmap__item_sel_bg);
	u8g2.drawBitmap(120, scroll_height, 8 / 8, 8, epd_bitmap__scroll_bar);

	u8g2.setFont(u8g2_font_7x13_mr);
	u8g2.drawStr(27, 15, menu_items[item_sel_previous]);
	u8g2.drawBitmap(6, 2, 16 / 8, 16, bitmap_icon[item_sel_previous]);

	u8g2.drawStr(27, 36, menu_items[item_selected]);
	u8g2.drawBitmap(6, 24, 16 / 8, 16, bitmap_icon[item_selected]);

	u8g2.drawStr(27, 60, menu_items[item_sel_next]);
	u8g2.drawBitmap(6, 46, 16 / 8, 16, bitmap_icon[item_sel_next]);
	u8g2.sendBuffer();

// Connect AppState to Sub-States
	if (isPressed(BUTTON_SELECT_PIN)) {
		if (item_selected == 0) {
			musicState = MUSIC_ROOT_MENU; // Reset MusicSubState on entry
			currentState = STATE_MUSIC_PLAYER;
		} else if (item_selected == 1) {
			currentState = STATE_GAME_LIBRARY;
		} else if (item_selected == 2) {
			currentState = STATE_SETTINGS;
		}
	}
}

//=========================== 1. MP3 PLAYER MODULE ===========================
std::vector songQueue;
std::vector playlistFiles;

int musicCursor = 0;
int currentTrackIndex = 0;

bool isShuffle = false;
bool isPaused = false;
bool cameFromPlaylist = false;

void loadAllSongs() {
	songQueue.clear();
	File root = SD.open("/music");
	if (!root || !root.isDirectory()) return;
		File file = root.openNextFile();
		while (file) {
			String name = String(file.name());
			if (!file.isDirectory() && (name.endsWith(".mp3") || name.endsWith(".MP3"))) {
			if (!name.startsWith("/")) name = "/music/" + name;
				songQueue.push_back(name);
			}
			file = root.openNextFile();
		}
}

void loadPlaylists() {
	playlistFiles.clear();
	File root = SD.open("/playlists");
	if (!root || !root.isDirectory()) return;
		File file = root.openNextFile();
		while (file) {
			String name = String(file.name());

		if (!file.isDirectory() && (name.endsWith(".txt") || name.endsWith(".m3u"))) {
			if (!name.startsWith("/")) name = "/playlists/" + name;
			playlistFiles.push_back(name);
		}
		file = root.openNextFile();
	}
}

void loadSongsFromPlaylist(String playlistPath) {
	songQueue.clear();
	File file = SD.open(playlistPath);
	if (!file) return;
	while (file.available()) {
		String line = file.readStringUntil('\n');
		line.trim();

		if (line.length() > 0 && !line.startsWith("#")) {
			songQueue.push_back(line);
		}
	}
file.close();
}

void playTrack(int index) {
	if (songQueue.empty()) return;
	if (index < 0) index = songQueue.size() - 1;
	if (index >= (int)songQueue.size()) index = 0;
		currentTrackIndex = index;
		isPaused = false;
		audioEnded = false;
		audio.stopSong();
		audio.connecttoFS(SD, songQueue[currentTrackIndex].c_str());
}

void playNextTrack() {
	if (songQueue.empty()) return;
	if (isShuffle && songQueue.size() > 1) {
		int nextIdx = random(0, songQueue.size());
		while (nextIdx == currentTrackIndex) nextIdx = random(0, songQueue.size());
		playTrack(nextIdx);
		} else {
			playTrack(currentTrackIndex + 1);
		}
}

String formatTime(uint32_t seconds) {
	uint32_t mins = seconds / 60;
	uint32_t secs = seconds % 60;
	char buf[12];
	snprintf(buf, sizeof(buf), "%02lu:%02lu", (unsigned long)mins, (unsigned long)secs);
	return String(buf);
}

void exitMusicPlayerToMainMenu() {
	audio.stopSong();
	musicState = MUSIC_ROOT_MENU;
	musicCursor = 0;
	currentState = STATE_MAIN_MENU;
}

void runMusicPlayer() {
	audio.loop();

	if (audioEnded) {
		playNextTrack();
	}

	if (checkExitCombo()) {
		exitMusicPlayerToMainMenu();
		return;
	}

	switch (musicState) {
	case MUSIC_ROOT_MENU: {
		std::vector<String> rootOpts = {"All Songs", "Playlists"};
		drawScrollingList("MUSIC PLAYER", rootOpts, musicCursor);

		if (isPressed(BUTTON_UP_PIN) || isPressed(BUTTON_DOWN_PIN)) {
			musicCursor = (musicCursor == 0) ? 1 : 0;
		}

		if (isPressed(BUTTON_SELECT_PIN)) {
		if (musicCursor == 0) {
			loadAllSongs();
			cameFromPlaylist = false;
			musicCursor = 0;
			musicState = MUSIC_ALL_SONGS;

		} else {
			loadPlaylists();
			musicCursor = 0;
			musicState = MUSIC_PLAYLIST_DIR;
		}
	}

		if (isPressed(BUTTON_B_PIN)) {
			exitMusicPlayerToMainMenu();
		}
		break;
	}

	case MUSIC_ALL_SONGS:
		case MUSIC_PLAYLIST_VIEW: {
			drawScrollingList(cameFromPlaylist ? "PLAYLIST SONGS" : "ALL SONGS", songQueue, musicCursor);
			if (isPressed(BUTTON_UP_PIN) && !songQueue.empty()) {
				musicCursor = (musicCursor - 1 + songQueue.size()) % songQueue.size();
			}

			if (isPressed(BUTTON_DOWN_PIN) && !songQueue.empty()) {
				musicCursor = (musicCursor + 1) % songQueue.size();
			}

			if (isPressed(BUTTON_SELECT_PIN) && !songQueue.empty()) {
				playTrack(musicCursor);
				musicState = MUSIC_NOW_PLAYING;
			}

			if (isPressed(BUTTON_B_PIN)) {
				musicCursor = 0;
				musicState = cameFromPlaylist ? MUSIC_PLAYLIST_DIR : MUSIC_ROOT_MENU;
			}
			break;
		}

	case MUSIC_PLAYLIST_DIR: {
		drawScrollingList("SELECT PLAYLIST", playlistFiles, musicCursor);
		if (isPressed(BUTTON_UP_PIN) && !playlistFiles.empty()) {
			musicCursor = (musicCursor - 1 + playlistFiles.size()) % playlistFiles.size();
		}
		if (isPressed(BUTTON_DOWN_PIN) && !playlistFiles.empty()) {
			musicCursor = (musicCursor + 1) % playlistFiles.size();
		}
		if (isPressed(BUTTON_SELECT_PIN) && !playlistFiles.empty()) {
			loadSongsFromPlaylist(playlistFiles[musicCursor]);
			cameFromPlaylist = true;
			musicCursor = 0;
		if (!songQueue.empty()) {
			playTrack(0);
			musicState = MUSIC_PLAYLIST_VIEW;
		}
		}
		if (isPressed(BUTTON_B_PIN)) {
			musicCursor = 1;
			musicState = MUSIC_ROOT_MENU;
		}
		break;
	}

	case MUSIC_NOW_PLAYING: {
		if (isPressed(BUTTON_START_PIN)) {
			audio.pauseResume();
			isPaused = !isPaused;
		}
		if (isPressed(BUTTON_RIGHT_PIN)) {
			playNextTrack();
		}
		if (isPressed(BUTTON_LEFT_PIN)) {
			playTrack(currentTrackIndex - 1);
		}
		if (isPressed(BUTTON_A_PIN)) {
			isShuffle = !isShuffle;
		}
		if (isPressed(BUTTON_B_PIN)) {
			musicCursor = currentTrackIndex;
			musicState = cameFromPlaylist ? MUSIC_PLAYLIST_VIEW : MUSIC_ALL_SONGS;
			return;
		}

		u8g2.clearBuffer();
		u8g2.setFont(u8g2_font_6x10_tr);
		u8g2.drawStr(2, 10, isPaused ? "PAUSED" : "PLAYING");

		if (isShuffle) u8g2.drawStr(80, 10, "[SHUF]");
			u8g2.drawHLine(0, 12, 128);
			String title = songQueue[currentTrackIndex];
			int slash = title.lastIndexOf('/');
			if (slash >= 0) title = title.substring(slash + 1);
			u8g2.drawStr(2, 28, title.substring(0, 20).c_str());
			uint32_t curTime = audio.getAudioCurrentTime();
			uint32_t totTime = audio.getAudioFileDuration();
			int barWidth = 0;

		if (totTime > 0) {
			barWidth = map(constrain(curTime, 0, totTime), 0, totTime, 0, 120);
		}
		u8g2.drawFrame(4, 38, 120, 8);
		u8g2.drawBox(4, 38, barWidth, 8);
		String timeStr = formatTime(curTime) + " / " + formatTime(totTime);
		u8g2.drawStr(28, 60, timeStr.c_str());
		u8g2.sendBuffer();
		break;
		}
	}
}

//=========================== 2. GAMES LIBRARY MODULE ===========================
std::vector gameList;
int gameCursor = 0;
bool gamesScanned = false;
bool isGameRunning = false;

void scanGamesFolder() {
	gameList.clear();
	File root = SD.open("/games");
	if (!root || !root.isDirectory()) return;
		File file = root.openNextFile();
		while (file) {
			String name = String(file.name());
			if (!file.isDirectory() && (name.endsWith(".hex") || name.endsWith(".arduboy"))) {
				if (!name.startsWith("/")) name = "/games/" + name;
				gameList.push_back(name);
			}
		file = root.openNextFile();
		}
	gamesScanned = true;
}

void stepArduboyEmulator(String gamePath) {
	// Integration point for an AVR/Arduboy emulator core (such as Ardens)
	u8g2.clearBuffer();
	u8g2.setFont(u8g2_font_6x10_tr);
	u8g2.drawStr(10, 25, "RUNNING ARDUBOY:");
	u8g2.drawStr(10, 40, gamePath.c_str());
	u8g2.drawStr(10, 58, "Hold START+A to Exit");
	u8g2.sendBuffer();
}

void runGameLibrary() {
	if (checkExitCombo()) {
		isGameRunning = false;
		gamesScanned = false;
		currentState = STATE_MAIN_MENU;
		return;
	}

	if (isGameRunning) {
		stepArduboyEmulator(gameList[gameCursor]);
		return;
	}

	if (!gamesScanned) {
		scanGamesFolder();
	}

	drawScrollingList("ARDUBOY GAMES", gameList, gameCursor);

	if (isPressed(BUTTON_UP_PIN) && !gameList.empty()) {
		gameCursor = (gameCursor - 1 + gameList.size()) % gameList.size();
	}

	if (isPressed(BUTTON_DOWN_PIN) && !gameList.empty()) {
		gameCursor = (gameCursor + 1) % gameList.size();
	}

	if (isPressed(BUTTON_SELECT_PIN) && !gameList.empty()) {
		isGameRunning = true;
	}

	if (isPressed(BUTTON_B_PIN)) {
		gamesScanned = false;
		currentState = STATE_MAIN_MENU;
	}
}

//=========================== 3. SETTINGS MODULE ===========================
int getBatteryPercentage() {
	uint32_t mv = analogReadMilliVolts(BATTERY_ADC_PIN) * 2;
	return map(constrain(mv, 3300, 4200), 3300, 4200, 0, 100);
}

String getSystemTime() {
	unsigned long totalSecs = millis() / 1000;
	int hours = (totalSecs / 3600) % 24;
	int mins = (totalSecs / 60) % 60;
	int secs = totalSecs % 60;
	char buf[16];
	snprintf(buf, sizeof(buf), "%02d:%02d:%02d", hours, mins, secs);
	return String(buf);
}

void runSettings() {
	if (checkExitCombo() || isPressed(BUTTON_B_PIN)) {
		currentState = STATE_MAIN_MENU;
		return;
	}

	if (isPressed(BUTTON_RIGHT_PIN)) {
		currentVolume = constrain(currentVolume + 1, 0, 21);
		audio.setVolume(currentVolume);
	}

	if (isPressed(BUTTON_LEFT_PIN)) {
		currentVolume = constrain(currentVolume - 1, 0, 21);
		audio.setVolume(currentVolume);
	}
	u8g2.clearBuffer();
	u8g2.setFont(u8g2_font_6x10_tr);
	u8g2.drawStr(2, 10, "SETTINGS");
	u8g2.drawHLine(0, 12, 128);

	char volStr[24];
	snprintf(volStr, sizeof(volStr), "Volume: < %d / 21 >", currentVolume);
	u8g2.drawStr(4, 26, volStr);
	u8g2.drawFrame(4, 30, 105, 6);
	u8g2.drawBox(4, 30, map(currentVolume, 0, 21, 0, 105), 6);

	String timeDisplay = "Time:   " + getSystemTime();
	u8g2.drawStr(4, 48, timeDisplay.c_str());
	char batStr[20];
	snprintf(batStr, sizeof(batStr), "Battery: %d%%", getBatteryPercentage());
	u8g2.drawStr(4, 61, batStr);

	u8g2.sendBuffer();
}

//=========================== MAIN LOOP ===========================
void loop() {
	switch (currentState) {
		case STATE_BOOT_SCREEN:
		runBootScreen();
	break;

	case STATE_MAIN_MENU:
		runMainMenu();
		break;

	case STATE_MUSIC_PLAYER:
		runMusicPlayer();
		break;

	case STATE_GAME_LIBRARY:
		runGameLibrary();
		break;

	case STATE_SETTINGS:
		runSettings();
		break;
	}
}