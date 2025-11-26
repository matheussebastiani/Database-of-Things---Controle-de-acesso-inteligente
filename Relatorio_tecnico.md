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

## Arquitetura Geral da Solução

A arquitetura do sistema é dividida em três camadas principais:

1. Camada de Dispositivo (ESP32 + RFID RC522). O ESP32 realiza:
   
   - Leitura do UID através do módulo RFID RC522 (via SPI);

   - Formatação do identificador em string;

   - Envio do UID à API via requisição HTTP POST;

   - Recebimento da resposta (“autorizado” ou “negado”);

   - Acionamento do display com o status referente.

   Essa camada funciona de forma totalmente autônoma e toma decisões localmente após consultar o servidor.

2. Camada de Servidor (API REST). A API foi desenvolvida para:

   - Receber o UID enviado pelo ESP32;

   - Consultar o banco de dados MongoDB;

   - Verificar se o usuário está autorizado;

   - Registrar logs das tentativas de acesso;

   - Retornar resposta em formato JSON.

3. Camada de Banco de Dados (MongoDB). O banco armazena:

   - Lista de usuários autorizados (coleção users);

   - Histórico de tentativas (coleção logs).

   Essa divisão permite escalar o sistema e adicionar dashboards ou novas funcionalidades sem alterar o ESP32.

## Descrição das APIs e Exemplos de Uso

1. POST /auth

Endpoint responsável pela autenticação do UID.

Corpo da requisição:
```json 
{
  "uid": "04A1B23F5C"
}
```
Resposta — autorizado:
```json
{
  "status": "autorizado",
  "usuario": "Loça",
  "timestamp": "2025-11-26T12:30:15Z"
}
```
Resposta — negado:
```json
{
  "status": "negado",
  "timestamp": "2025-11-26T12:31:04Z"
}
```
>[!NOTE]
>É valido salientar que os exemplos podem variar de acordo com a parte do código e mudanças feitas ao longo do tempo, o que está acima é apenas um exemplo de contrução.

## Explicação do Circuito:
O circuito utiliza o módulo RFID RC522 conectado ao ESP32 pelo protocolo SPI. No display da ESP32 irá aparecer:

Acesso Permitido! → Usuário autorizado

Acesso NEGADO → Acesso negado

# O fluxo é o seguinte:

1. O cartão RFID aproxima-se do sensor.

2. O RC522 envia o UID ao ESP32.

3. O ESP32 envia o UID para a API via HTTP.

4. A API consulta o banco e retorna a autorização.

5. O ESP32 mostra no display o "texto" referente

<p align="center">
 <img src="imgs/Diagrama_DatabaseOfThings.png" width=>
</p>

# Esquemático do circuito:

<p align="center">
 <img src="imgs/Schematic_DatabaseOfThings_2025-11-26.png" width=>
</p>


# PDF do esquematicoinline:
[PDF_do esquemático aqui"](sch/Schematic_DatabaseOfThings_2025-11-26.pdf)
## Modelagem do Banco de Dados:
Coleção: users
```json
{
  "_id": "04A1B23F5C",
  "nome": "Silva",
  "autorizado": true
}
```
Coleção: logs
```json
{
  "uid": "04A1B23F5C",
  "status": "autorizado",
  "timestamp": "2025-11-25T18:20:00Z"
}
```
>[!NOTE]
>É valido salientar que, também nesse caso, os exemplos podem variar de acordo com a parte do código e mudanças feitas ao longo do tempo, o que está acima é apenas um exemplo de contrução.

## Conclusões e Resultados Esperados

Com este projeto, foi possível integrar hardware (ESP32 + RFID), software embarcado e uma API REST conectada a um banco MongoDB. 

### O sistema demonstrou:

1. Leitura consistente de cartões RFID;

2. Comunicação confiável com servidor via HTTP;

3. Registro histórico de tentativas;

4. Indicação visual imediata do acesso;

5. Arquitetura modular e expansível;

Espera-se, com isso, um sistema de controle de acesso funcional, didático e facilmente escalável para aplicações reais.

## Códigos-Fonte

O projeto inclui:

# 1. Firmware ESP32

1.1 Inicialização do Wi-Fi

1.2 Leitura do RFID

1.3 Envio do UID

1.4 Tratamento do JSON recebido

1.5 Acionamento do display para status de acesso

Abaixo estará o código fonte:

```c
#include <Arduino.h>

/* Bibliotecas para interação com o Serviço Web */

#include <HTTPClient.h>
#include <WiFiClient.h>
#include <ArduinoJson.h>
#include <WiFi.h>

/* Bibliotecas para a interação com o leitor de tag RFID */

#include <MFRC522v2.h>
#include <MFRC522DriverSPI.h>
#include <MFRC522DriverPinSimple.h>
#include <MFRC522Debug.h>
#include <SPI.h>


/* Bibliotecas Display */

#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

#define SCREEN_WIDTH 128 // largura em pixels
#define SCREEN_HEIGHT 64 // altura em pixels
#define OLED_RESET    -1 // se seu módulo não tiver pino RESET externo

#define SCREEN_ADDRESS 0x3C // endereço I2C, confirme no seu módulo

Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

/* Defines */

#define ACESSO_NEGADO    0
#define ACESSO_PERMITIDO 1
#define PINO_BUZZER      4


/* Variáveis Globais para interação com o Web Service */

const char *ssid = "iPhone";
const char *passwd = "12345678";
String API_BASE = "http://172.20.10.2:8000";

/* Variáveis Globais para a interação com o sensor RFID */

MFRC522DriverPinSimple ss_pin(15); // Chip Select
MFRC522DriverPinSimple rst_pin(16);

MFRC522DriverSPI driver{ss_pin}; // Create SPI driver
MFRC522 mfrc522{driver};         // Create MFRC522 instance

/* Funções Auxiliares */

String leTAGRFID();
void menu();
int acessaGET_Permissao();
void acessaPOST_registra();
void acessaPUT_alteraAcesso();
void acessaDELETE_removeTAG();

StaticJsonDocument<300> formataJSONPOST(String nome, String tag_rfid, bool acesso);
StaticJsonDocument<300> formataJSONPUT(String novoNome, String novoAcesso);

void setup()
{
  Serial.begin(9600);
  
  Serial.println("Iniciando comunicação Wi-Fi...");

  WiFi.disconnect(true);
  WiFi.mode(WIFI_STA);
  WiFi.begin(ssid, passwd);

  while (WiFi.status() != WL_CONNECTED)
  {
    delay(500);
    Serial.print(".");
  }

   if(!display.begin(SSD1306_SWITCHCAPVCC, SCREEN_ADDRESS)) {
      Serial.println(F("Falha ao inicializar SSD1306"));
   }

  Serial.println("\nWi-Fi Conectado!");
  Serial.print("IP da ESP32: ");
  Serial.println(WiFi.localIP());
  Serial.println("=============================");

  //SPI.begin(14, 12, 13, 15);
  mfrc522.PCD_Init();    // Init MFRC522 board.
  MFRC522Debug::PCD_DumpVersionToSerial(mfrc522, Serial);


}

void loop()
{
  if (WiFi.status() == WL_CONNECTED)
  {
    menu(); //chama a função que irá fazer as requisições a serem atendidas referente aos requisitos do trabalho
    delay(3000);
  }
  else
  {
    Serial.println("Wi-Fi desconectado");
    delay(5000);
  }
}



void menu(){

  String opcao_string;
  int opcao;
  int ret = 0;

  display.clearDisplay();

  // Texto de teste
  display.setTextSize(2);      // tamanho do texto
  display.setTextColor(SSD1306_WHITE); // cor “branco” (monocromático)
  display.setCursor(0,0);      // canto superior esquerdo
  display.println(F("Escolha 1 a 5"));
  display.display();           // envia para o display


  Serial.println("-==============================-");
  Serial.println("Sistema de Autenticacao RFID");
  Serial.println("Escolha uma opcao: ");
  Serial.println("1. Acessar o Sistema");
  Serial.println("2. Registrar uma nova TAG RFID");
  Serial.println("3. Alterar um cadastro de TAG existente");
  Serial.println("4. Deletar uma TAG registrada");
  Serial.println("5. Visualizar uma TAG RFID");

  while(!Serial.available());

  opcao_string = Serial.readString();
  
  opcao = opcao_string.toInt();

  switch(opcao){

    case 1:

      ret = acessaGET_Permissao();
      
      if(ret == ACESSO_PERMITIDO){

        display.clearDisplay();
        display.println("Acesso Permitido!");
        display.display();


        delay(500);

    
      } else {

        display.clearDisplay();
        display.println("Acesso NEGADO!");
        display.display();

        delay(500);
        
      }
      
      
      break;

    case 2:

      acessaPOST_registra();
      break;
    
    case 3:
      acessaPUT_alteraAcesso();
      break;

    case 4:
     acessaDELETE_removeTAG();
      break;
    
    case 5:

      leTAGRFID();
      break;


    default:
      Serial.println("Opcao Invalida!");
      return;
  }

}

String leTAGRFID(){

  while(!mfrc522.PICC_IsNewCardPresent());

  while (!mfrc522.PICC_ReadCardSerial());

  Serial.print("UUID do Cartao: ");
  
  // Salva a UUID do cartão em uma string para depois retorná-la
  
  String uidString = "";
  for (byte i = 0; i < mfrc522.uid.size; i++) {
    if (mfrc522.uid.uidByte[i] < 0x10) {
  
      uidString += "0"; 
  
    }
    uidString += String(mfrc522.uid.uidByte[i], HEX);
  }

  Serial.println(uidString);

  return uidString;

}

int acessaGET_Permissao(){

  String tagUID;
  HTTPClient http;
  String URN = "/api/tags/";
  String URL = API_BASE + URN;
  StaticJsonDocument<300> JsonGenerated;  
  int httpResponseCode;
  String payload;
  String JSONReceived;

  Serial.println("Aproxime a TAG RFID do Sensor.");

  tagUID = leTAGRFID();

  URL += tagUID; // GET no caminho + TAG

  http.begin(URL.c_str());
  httpResponseCode = http.GET();

  // Após fazer o GET no caminho + TAG RFID, precisaremos verificar o status de retorno e desserializar o JSON
  
  if(httpResponseCode < 0){

    Serial.print("Erro de acesso ao serviço. Codigo de Retorno: ");
    Serial.println(httpResponseCode);
    http.end();
    return ACESSO_NEGADO;

  }

  Serial.print("Codigo de resposta HTTP: ");
  Serial.println(httpResponseCode);

  if(httpResponseCode == 200){
    Serial.println("Retorno do GET:");
    payload = http.getString();

    deserializeJson(JsonGenerated, payload);
    serializeJsonPretty(JsonGenerated, JSONReceived);

    Serial.println(JSONReceived);
    http.end();
    return ACESSO_PERMITIDO;

  } else {

    payload = http.getString();
    Serial.println(payload);
    Serial.println("Erro no processamento da requisicao");
    
    http.end();

    return ACESSO_NEGADO;

  }

}

StaticJsonDocument<300> formataJSONPOST(String nome, String tag_rfid, bool acesso){
  StaticJsonDocument<300> doc;

  if(!(nome.length() && tag_rfid.length())){

    Serial.println("Argumentos inválidos!");

    doc.set(nullptr); // Apenas para retornar algo nulo em caso de erro 
    
    return doc;
  
  }

  doc["tag"] = tag_rfid;
  doc["nome"] = nome;
  doc["acesso"] = acesso;
  doc["ultimaAtt"] = nullptr;

  return doc;

}

void acessaPOST_registra(){

  String tagUID;
  HTTPClient http;
  String URN = "/api/tags/";
  String URL = API_BASE + URN;
  StaticJsonDocument<300> JsonGenerated;  
  int httpResponseCode;
  String payload;
  String JSONRequest;
  String nomeUsuario;
  String JSONReceived;

  // 1. Pegar o nome (opcional)
  // 2. Scanear a TAG de RFID
  // 3. Montar o JSON e enviar

  Serial.println("Informe o nome do portador da tag a ser registrada: ");
  
  while(!Serial.available());

  nomeUsuario = Serial.readString();

  Serial.println("Aproxime a TAG RFID do leitor: ");

  tagUID = leTAGRFID();

  JsonGenerated = formataJSONPOST(nomeUsuario, tagUID, true);

  if(JsonGenerated.isNull()){
    return;
  }
  
  // Enviando o POST:

  http.begin(URL.c_str());
  
  Serial.println("Iniciando acesso ao POST");
  serializeJson(JsonGenerated, JSONRequest);
  httpResponseCode = http.POST(JSONRequest);

  Serial.println(JSONRequest);


  if(httpResponseCode < 0){

    Serial.print("Erro de acesso ao serviço. Codigo de Retorno: ");
    Serial.println(httpResponseCode);
    return;

  }

  Serial.print("Codigo de resposta HTTP: ");
  Serial.println(httpResponseCode);

  if(httpResponseCode == 200){
    Serial.println("Retorno do POST:");
    payload = http.getString();

    deserializeJson(JsonGenerated, payload);
    serializeJsonPretty(JsonGenerated, JSONReceived);

    Serial.println(JSONReceived);

  } else {

    payload = http.getString();
    Serial.println(payload);
    Serial.println("Erro no processamento da requisicao");

  }

  http.end();

  return;

}

StaticJsonDocument<300> formataJSONPUT(String novoNome, String novoAcesso){

  StaticJsonDocument<300> doc;

  // Operador ternário para simplificar o código

  if(novoNome.equals("0")){
    doc["nome"] = nullptr;
  
  } else {
    doc["nome"] = novoNome;
  
  } 

  doc["acesso"] = (novoAcesso.equals("0")) ? false : true;
  doc["ultimaAtt"] = nullptr;

  return doc;

}


void acessaPUT_alteraAcesso(){

  String tagUID;
  HTTPClient http;
  String URN = "/api/tags/";
  String URL = API_BASE + URN;
  StaticJsonDocument<300> JsonGenerated;  
  int httpResponseCode;
  String payload;
  String JSONRequest;
  String JSONReceived;

  String novoNome;
  String novoAcesso;

  Serial.println("Aproxime a TAG RFID do Sensor de RFID.");

  tagUID = leTAGRFID();

  URL += tagUID;

  Serial.println("Informe um novo nome a ser atribuido (0 para nao alterar): ");
  while(!Serial.available());
  
  novoNome = Serial.readString();

loop_acesso:

  Serial.println("O acesso deve ser mantido?");
  Serial.println("0 - Nao permitir acesso");
  Serial.println("1 - Permitir acesso");
  while(!Serial.available());

  novoAcesso = Serial.readString();

  if(!(novoAcesso.equals("0") || novoAcesso.equals("1"))){
    Serial.println("Por favor, insira um valor válido");
    goto loop_acesso;
  }

  serializeJson(formataJSONPUT(novoNome, novoAcesso), JSONRequest);

  // Agora começa a requisição HTTP

  http.begin(URL.c_str());
  
  httpResponseCode = http.PUT(JSONRequest);

  Serial.println(JSONRequest);

  if(httpResponseCode < 0){

    Serial.print("Erro de acesso ao serviço. Codigo de Retorno: ");
    Serial.println(httpResponseCode);
    return;

  }

  Serial.print("Codigo de resposta HTTP: ");
  Serial.println(httpResponseCode);

  if(httpResponseCode == 200){
    Serial.println("Retorno do PUT:");
    payload = http.getString();

    deserializeJson(JsonGenerated, payload);
    serializeJsonPretty(JsonGenerated, JSONReceived);

    Serial.println(JSONReceived);

  } else {

    payload = http.getString();
    Serial.println(payload);
    Serial.println("Erro no processamento da requisicao");

  }

  http.end();

  return;
  


}

void acessaDELETE_removeTAG(){

  String tagUID;
  HTTPClient http;
  String URN = "/api/tags/";
  String URL = API_BASE + URN;
  int httpResponseCode;
  String payload;

  StaticJsonDocument<300> JsonGenerated;
  String JSONReceived;

  Serial.println("Aproxime a TAG a ser removida do leitor.");
  tagUID = leTAGRFID();

  URL += tagUID;
  
  // Início da requisição HTTP:

  http.begin(URL.c_str());
  httpResponseCode = http.sendRequest("DELETE");

  if(httpResponseCode < 0){

    Serial.print("Erro de acesso ao serviço. Codigo de Retorno: ");
    Serial.println(httpResponseCode);
    return;

  }

  Serial.print("Codigo de resposta HTTP: ");
  Serial.println(httpResponseCode);

  if(httpResponseCode == 200){
    Serial.println("Retorno do DELETE:");
    payload = http.getString();

    deserializeJson(JsonGenerated, payload);
    serializeJsonPretty(JsonGenerated, JSONReceived);

    Serial.println(JSONReceived);

  } else {

    payload = http.getString();
    Serial.println(payload);
    Serial.println("Erro no processamento da requisicao");

  }

  http.end();


}
```
# 2. API REST

Endpoints principais:

2.1 POST /auth

2.2 GET /logs

Abaixo estarão tanto o codigo para a API REST como para a dos LOGs:

## API REST
```python
from fastapi import FastAPI, HTTPException
from data_model import TagRFID, TagRFIDAlt, Acesso, AcessoAlt
from database import colecao_usuarios
from datetime import datetime, timezone
import requests

IP_LOG = "http://172.20.10.2:8001/api/logs"

app = FastAPI(
    title = "API REST de controle de acesso"
)

# Endpoint para verificar se determinada TAG possui acesso ou não. Receberá apenas a TAG da ESP32 via path
@app.get("/api/tags/{tag_RFID}")
async def get_acesso(tag_RFID: str):
    usuario = colecao_usuarios.find_one({"tag" : tag_RFID},
                                        {"_id" : 0, "tag" : 1, "acesso" : 1, "nome" : 1}) # Comando CRUD para nao pegarmos o id

    if not usuario:
    #LOG
        try:
            requests.post(IP_LOG, json={
                "tag": tag_RFID,
                "nome": None,
                "autorizado": False,
                "ultimoAcesso": None
            })
        except Exception as e:
            print("Falha ao enviar log (TAG NAO ENCONTRADA)", e)    
        # antes de dar o raise na HTTPException, chamar o serviço de logs
        raise HTTPException(status_code=404, detail=" ID DA TAG NAO ENCONTRADA") # ESP deverá tratar como negado

    resposta = {} # Dicionário que será retornado como resposta para a ESP
    
    if usuario["tag"] is not None:
        resposta["tag"] = usuario["tag"]
    
    if usuario["acesso"] is not None:
        resposta["acesso"] = usuario["acesso"]

    if usuario["nome"] is not None:
        resposta["nome"] = usuario["nome"]

    #LOG
    try:
        requests.post(IP_LOG, json={
            "tag": usuario.get("tag"),
            "nome": usuario.get("nome"),
            "autorizado": usuario.get("acesso")
        })
    except Exception as e:
        print("Falha ao enviar log (ACESSO):", e)

    return resposta

@app.post("/api/tags/")
async def criar_tag(tag: TagRFID):
    if colecao_usuarios.find_one({"tag": tag.tag}):
        raise HTTPException(status_code=409, detail=" TAG JA CADASTRADA")
    
    tag.ultimaAtt = datetime.now(timezone.utc)
    colecao_usuarios.insert_one(tag.model_dump()) #  Salva os dados recebidos da ESP no Banco
    
    #LOG
    try:
        requests.post(IP_LOG, json={
            "tag": tag.tag,
            "nome": tag.nome,
            "autorizado": tag.acesso
        })
    except Exception as e:
        print("Falha ao enviar log (CADASTRO):", e)

    return {"mensagem" : "tag cadastrada com sucesso"}

@app.put("/api/tags/{tag_rfid}")
async def altera_tag(tag_rfid: str, tagAlt: TagRFIDAlt):
    # 1.  consultar no banco se essa tag existe
    tag_existe = colecao_usuarios.find_one({"tag": tag_rfid})

    if not tag_existe:
        raise HTTPException(status_code = 404, detail = "TAG NAO ENCONTRADA")
    
    # 2.  Encontrar a tag no banco
    # 3.  Aplicar as alterações necessárias

    novos_dados = {}

    if tagAlt.nome is not None:
        novos_dados["nome"] = tagAlt.nome
    
    if tagAlt.acesso is not None:
        novos_dados["acesso"] = tagAlt.acesso

    if novos_dados:
        novos_dados["ultimaAtt"] = datetime.now(timezone.utc)
        colecao_usuarios.update_one({"tag" : tag_rfid}, {"$set" : novos_dados})
    else:
        raise HTTPException(status_code=400, detail="FALTA PRESENCA DE CAMPOS")
    
    #LOG
    try:
        requests.post(IP_LOG, json={
            "tag": tag_rfid,
            "nome": novos_dados.get("nome", tag_existe.get("nome")),
            "autorizado": novos_dados.get("acesso", tag_existe.get("acesso"))
        })
    except Exception as e:
        print("Falha ao enviar log (ALTERACAO)", e)

    return {"mensagem" : "ALTERADO COM SUCESSO POR PUT "}

@app.delete("/api/tags/{tag_rfid}")
async def delete_tag(tag_rfid: str):

    tag_existe = colecao_usuarios.find_one({"tag": tag_rfid})

    ret = colecao_usuarios.delete_one({"tag": tag_rfid}) #  Exclui o dado forçadamente

    if ret.deleted_count == 1:                           #  O banco possui um atributo que conta a quantidade de coleções excluídas. Caso seja > 0, 
        #LOG
        try:
            requests.post(IP_LOG, json={
                "tag": tag_rfid,
                "nome": tag_existe.get("nome") if tag_existe else None,
                "autorizado": False
            })
        except Exception as e:
            print("Falha ao enviar log (DELETE):", e)

        return{"mensagem": " Tag deletada com sucesso", "tag": tag_rfid}
    else:
        raise HTTPException(status_code=404, detail="A TAG NAO FOI ENCONTRADA")
    
@app.delete("/api/tags")
async def delete_all():
    ret = colecao_usuarios.delete_many({})

    if ret.deleted_count == 0:
        raise HTTPException(status_code=404, detail= "NAO HA TAGS PARA SEREM DELETADAS")
    else:
        #LOG
        try:
            requests.post(IP_LOG, json={
                "tag": None, 
                "nome": None,
                "autorizado": False
            })

        except Exception as e:
            print("Falha ao enviar log (DELETAR TUDO):", e)
        return {"mensagem" : "TAGS DELETADAS COM SUCESSO", "qtd_removida": ret.deleted_count}
```
## API LOGs
```python
from fastapi import FastAPI, HTTPException
from data_model import Acesso, AcessoAlt
from database import colecao_historico_acessos
from datetime import datetime, timezone

app = FastAPI(title="API para o registro de logs de acesso de TAGs RFID")

# Pega todos os logs relacionados àquela TAG
@app.get("/api/logs/{tag_rfid}")
async def consulta_logs(tag_rfid: str):
    try:
        colecao = list(colecao_historico_acessos.find({"tag" : tag_rfid}, {"_id" : 0, "tag" : 1 ,"nome" : 1, "autorizado" : 1, "ultimoAcesso" : 1}))
        if not colecao:
            raise HTTPException(status_code=404, detail="tag inexistente")

        return colecao

    except Exception as e:
        raise HTTPException(status_code=500, detail="Erro interno")

# Registra um log de acesso na devida coleção
@app.post("/api/logs")
async def criar_log(log: Acesso):
    
    log.ultimoAcesso = datetime.now(timezone.utc)

    try:
        colecao_historico_acessos.insert_one(log.model_dump())
        return {"logs" : "log registrado com sucesso"}
    
    except Exception as e:
        raise HTTPException(status_code=500, detail="Erro ao tentar salvar o log")
    
# Remove todos os logs de acesso    
@app.delete("/api/logs")
async def del_log():
    ret = colecao_historico_acessos.delete_many({})

    if ret.deleted_count == 0:
        raise HTTPException(status_code=404, detail= "NENHUM LOG FOI ENCONTRADO")
    else:
        return{"mensagem": "LOGS DELETADOS COM SUCESSO", "qtd_removida": ret.deleted_count}

    
```
