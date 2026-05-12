#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

#define C3  131
#define CS3 139
#define D3  147
#define DS3 156
#define E3  165
#define F3  175
#define FS3 185
#define G3  196
#define GS3 208
#define A3  220
#define AS3 233
#define B3  247

#define LENGTH(a) (sizeof(a)/sizeof(*(a)))
#define MIN(a, b) ((a) < (b) ? (a) : (b))
#define MAX(a, b) ((a) > (b) ? (a) : (b))

#define W 128
#define H 64

int position(int n) {
	switch (n) {
	case 0:  return 0;
	case 1:  return 1;
	case 2:  return 2;
	case 3:  return 3;
	case 4:  return 4;
	case 5:  return 6;
	case 6:  return 7;
	case 7:  return 8;
	case 8:  return 9;
	case 9:  return 10;
	case 10: return 11;
	case 11: return 12;
	case 12: return 13;
	}
}

int chromatic[] = {
	C3,
	CS3,
	D3,
	DS3,
	E3,
	F3,
	FS3,
	G3,
	GS3,
	A3,
	AS3,
	B3,
};

Adafruit_SSD1306 display(W, H, &Wire, -1);
int selected;

void setup() {
	Serial.begin(9600);
	selected = 0;

	pinMode(2, INPUT_PULLUP);
	pinMode(3, INPUT_PULLUP);
	pinMode(4, INPUT_PULLUP);

	display.begin(SSD1306_SWITCHCAPVCC, 0x3C);
	display.clearDisplay();
	display.display();
}


void loop() {
	int i, j;
	char buf[1024];

	if (digitalRead(2) == LOW) {
		selected--;
	}

	if (digitalRead(3) == LOW) {
		selected++;
	}

	selected = selected < 0 ? 12+selected : selected;
	selected %= 12;

	display.clearDisplay();

	/* draw white keys */
	for (i = 0; i < 13; i++) {
		switch (i) {
		case 0: case 2: case 4: case 6: case 8: case 10: case 12:
			display.drawRect(i*W/14, H/4, W/7, H/4*3, WHITE);
			if (position(selected) == i) {
				display.fillRect(i*W/14, H/4, W/7, H/4*3, WHITE);
			}
			break;
		default:
			continue;
		}
	}

	/* draw black keys */
	for (i = 0; i < 13; i++) {
		switch (i) {
		case 1: case 3: case 7: case 9: case 11:
			display.fillRect(i*W/14+W/28, H/4, W/14, H/4*2, BLACK);
			display.drawRect(i*W/14+W/28, H/4, W/14, H/4*2, WHITE);
			if (position(selected) == i) {
				display.fillRect(i*W/14+W/28, H/4, W/14, H/4*2, WHITE);
			}
			break;
		default:
			continue;
		}
	}

	/* draw cursor */
	display.fillCircle((position(selected)+1)*W/14, H/8, H/16, WHITE);
	display.display();

	tone(5, chromatic[selected]);

	delay(40);
}
