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

