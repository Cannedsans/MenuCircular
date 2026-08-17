#include <Arduino.h>
#include <LiquidCrystal_I2C.h>

// Pinos individuais para cada botão
#define LEFT_BNT  8
#define UP_BNT    9
#define DOWN_BNT  10
#define RIGHT_BNT 11

void readKey(int *item, int8_t *level, bool ajust);
LiquidCrystal_I2C tela(0x27, 16, 2);

const char *menu1 = "CONTROL";
const char *submenu1_1 = "Speed";
const char *submenu1_2 = "Sensitivity";
const char *submenu1_3 = "Invert Y";
const char *submenu1_4 = "Vibration";

const char *menu2 = "AUDIO";
const char *submenu2_1 = "Master Volume";
const char *submenu2_2 = "Music";
const char *submenu2_3 = "SFX";
const char *submenu2_4 = "Mute All";

const char *menu3 = "DISPLAY";
const char *submenu3_1 = "Resolution";
const char *submenu3_2 = "Brightness";
const char *submenu3_3 = "Fullscreen";
const char *submenu3_4 = "FPS Limit";

const char *menu4 = "SYSTEM";
const char *submenu4_1 = "Save Game";
const char *submenu4_2 = "Load Game";
const char *submenu4_3 = "Language";
const char *submenu4_4 = "Factory Reset";

static int menu = 1, sub[4] = {1, 1, 1, 1};
static int8_t level = 1; // Ajustado para int8_t para compatibilidade com readKey
int param[4][4];

void setup() {
  pinMode(LEFT_BNT, INPUT_PULLUP);
  pinMode(UP_BNT, INPUT_PULLUP);
  pinMode(DOWN_BNT, INPUT_PULLUP);
  pinMode(RIGHT_BNT, INPUT_PULLUP);

  tela.init();
  tela.backlight();
  tela.clear();

  tela.printstr("Circular list");
  tela.setCursor(0, 1);
  tela.printstr("By: Cannedsans");
  delay(1500);
  tela.clear();
}

void loop() {
  tela.setCursor(0, 0);
  tela.print('>'); // Desenha o cursor fixo na primeira linha

  // NÍVEL 1: MENUS PRINCIPAIS
  switch (level) {
  case 1:
    switch (menu) {
    case 1:
      tela.setCursor(1, 0); tela.print(menu1);
      tela.setCursor(1, 1); tela.print(menu2);
      break;
    case 2:
      tela.setCursor(1, 0); tela.print(menu2);
      tela.setCursor(1, 1); tela.print(menu3);
      break;
    case 3:
      tela.setCursor(1, 0); tela.print(menu3);
      tela.setCursor(1, 1); tela.print(menu4);
      break;
    case 4:
      tela.setCursor(1, 0); tela.print(menu4);
      tela.setCursor(1, 1); tela.print(menu1);
      break;
    }
    readKey(&menu, &level, false);
    break;

  // NÍVEL 2: SUBMENUS
  case 2:
    switch (menu) {
    case 1: // Submenus do CONTROL
      switch (sub[0]) {
      case 1:
        tela.setCursor(1, 0); tela.print(submenu1_1);
        tela.setCursor(1, 1); tela.print(submenu1_2);
        break;
      case 2:
        tela.setCursor(1, 0); tela.print(submenu1_2);
        tela.setCursor(1, 1); tela.print(submenu1_3);
        break;
      case 3:
        tela.setCursor(1, 0); tela.print(submenu1_3);
        tela.setCursor(1, 1); tela.print(submenu1_4);
        break;
      case 4:
        tela.setCursor(1, 0); tela.print(submenu1_4);
        tela.setCursor(1, 1); tela.print(submenu1_1);
        break;
      }
      readKey(&sub[0], &level, false);
      break;

    case 2: // Submenus do AUDIO
      switch (sub[1]) {
      case 1:
        tela.setCursor(1, 0); tela.print(submenu2_1);
        tela.setCursor(1, 1); tela.print(submenu2_2);
        break;
      case 2:
        tela.setCursor(1, 0); tela.print(submenu2_2);
        tela.setCursor(1, 1); tela.print(submenu2_3);
        break;
      case 3:
        tela.setCursor(1, 0); tela.print(submenu2_3);
        tela.setCursor(1, 1); tela.print(submenu2_4);
        break;
      case 4:
        tela.setCursor(1, 0); tela.print(submenu2_4);
        tela.setCursor(1, 1); tela.print(submenu2_1);
        break;
      }
      readKey(&sub[1], &level, false);
      break;

    case 3: // Submenus do DISPLAY
      switch (sub[2]) {
      case 1:
        tela.setCursor(1, 0); tela.print(submenu3_1);
        tela.setCursor(1, 1); tela.print(submenu3_2);
        break;
      case 2:
        tela.setCursor(1, 0); tela.print(submenu3_2);
        tela.setCursor(1, 1); tela.print(submenu3_3);
        break;
      case 3:
        tela.setCursor(1, 0); tela.print(submenu3_3);
        tela.setCursor(1, 1); tela.print(submenu3_4);
        break;
      case 4:
        tela.setCursor(1, 0); tela.print(submenu3_4);
        tela.setCursor(1, 1); tela.print(submenu3_1);
        break;
      }
      readKey(&sub[2], &level, false);
      break;

    case 4: // Submenus do SYSTEM
      switch (sub[3]) {
      case 1:
        tela.setCursor(1, 0); tela.print(submenu4_1);
        tela.setCursor(1, 1); tela.print(submenu4_2);
        break;
      case 2:
        tela.setCursor(1, 0); tela.print(submenu4_2);
        tela.setCursor(1, 1); tela.print(submenu4_3);
        break;
      case 3:
        tela.setCursor(1, 0); tela.print(submenu4_3);
        tela.setCursor(1, 1); tela.print(submenu4_4);
        break;
      case 4:
        tela.setCursor(1, 0); tela.print(submenu4_4);
        tela.setCursor(1, 1); tela.print(submenu4_1);
        break;
      }
      readKey(&sub[3], &level, false);
      break;
    }
    break;

  // NÍVEL 3: AJUSTE DE PARÂMETROS
  case 3:
    int mIdx = menu - 1;
    int sIdx = sub[mIdx] - 1;
    
    // Exibe o nome da opção selecionada na Linha 0
    tela.setCursor(1, 0);
    if (mIdx == 0) {
      if (sIdx == 0) tela.print(submenu1_1);
      else if (sIdx == 1) tela.print(submenu1_2);
      else if (sIdx == 2) tela.print(submenu1_3);
      else if (sIdx == 3) tela.print(submenu1_4);
    } else if (mIdx == 1) {
      if (sIdx == 0) tela.print(submenu2_1);
      else if (sIdx == 1) tela.print(submenu2_2);
      else if (sIdx == 2) tela.print(submenu2_3);
      else if (sIdx == 3) tela.print(submenu2_4);
    } else if (mIdx == 2) {
      if (sIdx == 0) tela.print(submenu3_1);
      else if (sIdx == 1) tela.print(submenu3_2);
      else if (sIdx == 2) tela.print(submenu3_3);
      else if (sIdx == 3) tela.print(submenu3_4);
    } else if (mIdx == 3) {
      if (sIdx == 0) tela.print(submenu4_1);
      else if (sIdx == 1) tela.print(submenu4_2);
      else if (sIdx == 2) tela.print(submenu4_3);
      else if (sIdx == 3) tela.print(submenu4_4);
    }

    // Exibe o valor do parâmetro na Linha 1 (Coluna 6)
    tela.setCursor(6, 1);
    tela.print(param[mIdx][sIdx] / 10);
    tela.print(param[mIdx][sIdx] % 10);

    readKey(&param[mIdx][sIdx], &level, true);
    break;
  }
}

void readKey(int *item, int8_t *level, bool ajust) {
  bool btnUp    = !digitalRead(UP_BNT);
  bool btnDown  = !digitalRead(DOWN_BNT);
  bool btnRight = !digitalRead(RIGHT_BNT);
  bool btnLeft  = !digitalRead(LEFT_BNT);

  if (btnUp || btnDown || btnRight || btnLeft) {
    delay(50); // Debounce

    if (btnUp) {
      if (ajust) {
        if (*item < 99) (*item)++;
      } else {
        (*item)--;
        if (*item < 1) *item = 4; // Rotação circular 1..4
      }
    }

    if (btnDown) {
      if (ajust) {
        if (*item > 0) (*item)--;
      } else {
        (*item)++;
        if (*item > 4) *item = 1; // Rotação circular 1..4
      }
    }

    if (btnRight) {
      if (*level < 3) (*level)++;
    }

    if (btnLeft) {
      if (*level > 1) (*level)--;
    }

    // Aguarda a liberação do botão antes de limpar a tela para redesenhar
    while (!digitalRead(UP_BNT) || !digitalRead(DOWN_BNT) || 
           !digitalRead(RIGHT_BNT) || !digitalRead(LEFT_BNT));
    
    tela.clear();
  }
}