#include "USB.h"
#include "USBHIDKeyboard.h"

USBHIDKeyboard Keyboard;

void setup() {
  Serial.begin(115200);
  USB.begin();
  Keyboard.begin();
  delay(2000);
}

void typeString(const char* text) {
  for (int i = 0; text[i] != '\0'; i++) {
    
    if (text[i] == '\n') {
      Keyboard.press(KEY_RETURN);
      Keyboard.release(KEY_RETURN);
    } else if (text[i] == '\t') {
      Keyboard.press(KEY_TAB);
      Keyboard.release(KEY_TAB);
    } else {
      Keyboard.print(text[i]);
    }
    delay(50); 
  }
}

void executePayload() {
  delay(1000);
  
  Keyboard.press(KEY_LEFT_GUI);
  Keyboard.press('t');
  Keyboard.releaseAll();
  delay(500);

  delay(2000);
  
  typeString("Prueba con simbolos");
  delay(500);
}

void loop() {
  static bool executed = false;
  
  if (!executed) {
    Serial.println("Ejecutando script de recuperación...");
    executePayload();
    executed = true;
    Serial.println("Script completado");
  }
  
  delay(10000);
}
