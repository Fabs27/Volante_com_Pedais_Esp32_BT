# Volante com Pedais ESP32 via Bluetooth 🎮

Projeto desenvolvido por **Fabricio Faustino** para emulação de volante e pedais utilizando um **ESP32** e a biblioteca **BleGamepad**, transformando o microcontrolador em um joystick Bluetooth compatível com PC e outros dispositivos.

---

## 🚗 Funcionalidades
- Emulação de volante no eixo **X**
- Emulação de acelerador no eixo **Y**
- Emulação de freio no eixo **Z**
- Emulação de embreagem no eixo **RX**
- Conexão Bluetooth automática
- Monitor Serial para depuração dos valores lidos

---

## 🛠️ Hardware necessário
- ESP32
- 4 potenciômetros (um para cada controle: volante, acelerador, freio e embreagem)
- Protoboard e fios de conexão
- Fonte de alimentação USB

---

## 📌 Conexões
| Componente   | Pino ESP32 |
|--------------|------------|
| Volante      | GPIO 34    |
| Acelerador   | GPIO 32    |
| Freio        | GPIO 33    |
| Embreagem    | GPIO 35    |

---

## 💻 Código principal

```cpp
#include <BleGamepad.h> // Biblioteca para emulação de joystick via Bluetooth

BleGamepad gamepad("ESP32 Joystick", "Espressif", 100);

#define POT_VOLANTE 34
#define POT_ACELERADOR 32
#define POT_FREIO 33
#define POT_EMBREAGEM 35

void setup() {
    Serial.begin(115200);
    gamepad.begin();
}

void loop() {
    if (gamepad.isConnected()) {
        int potVolante = analogRead(POT_VOLANTE);
        int potAcelerador = analogRead(POT_ACELERADOR);
        int potFreio = analogRead(POT_FREIO);
        int potEmbreagem = analogRead(POT_EMBREAGEM);

        int mappedVolante = map(potVolante, 0, 4095, -32767, 32767);
        int mappedAcelerador = map(potAcelerador, 0, 4095, -32767, 32767);
        int mappedFreio = map(potFreio, 0, 4095, -32767, 32767);
        int mappedEmbreagem = map(potEmbreagem, 0, 4095, -32767, 32767);

        gamepad.setX(mappedVolante);
        gamepad.setY(mappedAcelerador);
        gamepad.setZ(mappedFreio);
        gamepad.setRX(mappedEmbreagem);

        Serial.print("Volante: ");
        Serial.print(mappedVolante);
        Serial.print(" | Acelerador: ");
        Serial.print(mappedAcelerador);
        Serial.print(" | Freio: ");
        Serial.print(mappedFreio);
        Serial.print(" | Embreagem: ");
        Serial.println(mappedEmbreagem);

        delay(10);
    }
}
