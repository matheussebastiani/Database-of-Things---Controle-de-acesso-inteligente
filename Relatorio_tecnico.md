### Descrição geral do projeto

## Gustavo Luiz Rosset (198100) & Matheus Sebastiani Silva (198204)

## Introdução e Justificativa do Tema

Com o avanço da Internet das Coisas (IoT), sistemas embarcados capazes de se comunicar com servidores remotos tornaram-se essenciais para aplicações de automações em controle de acesso.
Neste projeto, propõe-se o desenvolvimento de um sistema de autenticação de usuários baseado no microcontrolador ESP32, que realiza a leitura de um cartão RFID e se comunica com uma API REST hospedada em um servidor.

A API é responsável por verificar se o usuário está autorizado e retornar uma resposta indicando "autorizado" ou "negado". Cada tentativa de autenticação é registrada em um banco de dados, contendo informações como hora, identificador do usuário e status da validação relacioanda.

A escolha desse tema se justifica pela ampla aplicação de sistemas conectados em ambientes corporativos, residenciais e laboratoriais, que necessitam de controle de acesso seguro e monitoramento remoto.
Além disso, o projeto permite a integração prática entre hardware e software, abordando conceitos fundamentais como:

- Comunicação via HTTP/HTTPS entre o ESP32 e a API REST.

- Serialização e interpretação de dados em JSON.

- Persistência de dados em banco de dados (Em nosso projeto utilizamos  banco de dados MongoDB).

- Processamento embarcado para autenticação e tomada de decisão em tempo real.

O sistema proposto representa uma solução simples, modular e escalável que será de fácil uso e entendimento ao usuário. Também será possível ter o controle se o usuário está ou não autorizado no banco de dados com o acendimento de LEDs associados.

---

## Pinagens necessárias para a montagem do sistema

### ESP32 + Sensor RFID RC522

| ESP32 | RC522 |
|:------:|:-----:|
| D5     | SDA   |
| D18    | SCK   |
| D23    | MOSI  |
| GND    | GND   |
| D21    | RST   |
| 3V3    | 3V3   |
| D19    | MISO  |


### Na ESP com Display:

Para fazer com que seja possível alterar entre os ESPs mantendo a compatibilidade, é necessário fazer o seguinte:

1. No arquivo [platformio.ini](TDE_BLE/platformio.ini)

```ini
[env:esp32doit-devkit-v1]
platform = espressif32
;board = esp32doit-devkit-v1 esp convencional -> comentar para ESP com display
board = esp32dev ; com display -> comentar para esp convencional
framework = arduino
```

A pinagem do sensor com a ESP com Display é a seguinte:

| ESP32 | RC522 |
|:------:|:-----:|
| 15     | SDA   |
| 14    | SCK   |
| 13    | MOSI  |
| GND    | GND   |
| 16    | RST   |
| 3V3    | 3V3   |
| 12    | MISO  |

Necessário alterar o arquivo `pins_arduino.h`:

<p align="center">
 <img src="imgs/image.png" width="500">
</p>




