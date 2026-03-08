#include <BleGamepad.h> // Biblioteca para emulação de joystick via Bluetooth

// Inicializa o gamepad com nome do dispositivo, fabricante e nível de bateria
BleGamepad gamepad("ESP32 Joystick", "Espressif", 100);

// Definição dos pinos dos potenciômetros
#define POT_VOLANTE 34   // Pino do potenciômetro do volante
#define POT_ACELERADOR 32 // Pino do potenciômetro do acelerador
#define POT_FREIO 33     // Pino do potenciômetro do freio
#define POT_EMBREAGEM 35 // Pino do potenciômetro da embreagem

void setup() {
    Serial.begin(115200);
    gamepad.begin(); // Inicializa o gamepad Bluetooth
}

void loop() {
    if (gamepad.isConnected()) { // Verifica se o gamepad está conectado
        // Lê os valores dos potenciômetros (0-4095)
        int potVolante = analogRead(POT_VOLANTE);
        int potAcelerador = analogRead(POT_ACELERADOR);
        int potFreio = analogRead(POT_FREIO);
        int potEmbreagem = analogRead(POT_EMBREAGEM);

        // Mapeia os valores para o intervalo do joystick (-32767 a 32767)
        int mappedVolante = map(potVolante, 0, 4095, -32767, 32767);
        int mappedAcelerador = map(potAcelerador, 0, 4095, -32767, 32767);
        int mappedFreio = map(potFreio, 0, 4095, -32767, 32767);
        int mappedEmbreagem = map(potEmbreagem, 0, 4095, -32767, 32767);

        // Envia os valores como eixos do joystick
        gamepad.setX(mappedVolante);       // Volante no eixo X
        gamepad.setY(mappedAcelerador);    // Acelerador no eixo Y
        gamepad.setZ(mappedFreio);         // Freio no eixo Z
        gamepad.setRX(mappedEmbreagem);    // Embreagem no eixo RX

        // Exibe os valores no Monitor Serial para depuração
        Serial.print("Volante: ");
        Serial.print(mappedVolante);
        Serial.print(" | Acelerador: ");
        Serial.print(mappedAcelerador);
        Serial.print(" | Freio: ");
        Serial.print(mappedFreio);
        Serial.print(" | Embreagem: ");
        Serial.println(mappedEmbreagem);

        delay(10); // Pequeno delay para estabilidade
    }
}