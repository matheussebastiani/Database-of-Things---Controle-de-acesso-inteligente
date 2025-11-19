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

/* Variáveis Globais para interação com o Web Service */

const char *ssid = "raspberry";
const char *passwd = "rasp@2025";
String API_BASE = "http://192.168.1.100:8000";

/* Variáveis Globais para a interação com o sensor RFID */

MFRC522DriverPinSimple ss_pin(5);
MFRC522DriverSPI driver{ss_pin}; // Create SPI driver
MFRC522 mfrc522{driver};         // Create MFRC522 instance

/* Funções Auxiliares */

String leTAGRFID();
void menu();
void acessaGET_Permissao();
void acessaPOST_registra();
StaticJsonDocument<300> formataJSONPOST(String nome, String tag_rfid, bool acesso);

void setup()
{
  Serial.begin(9600);
  delay(3000);
  Serial.println("Iniciando comunicação Wi-Fi...");

  WiFi.disconnect(true);
  WiFi.mode(WIFI_STA);
  WiFi.begin(ssid, passwd);

  while (WiFi.status() != WL_CONNECTED)
  {
    delay(500);
    Serial.print(".");
  }

  Serial.println("\nWi-Fi Conectado!");
  Serial.print("IP da ESP32: ");
  Serial.println(WiFi.localIP());
  Serial.println("=============================");

  SPI.begin();
  mfrc522.PCD_Init();    // Init MFRC522 board.
  MFRC522Debug::PCD_DumpVersionToSerial(mfrc522, Serial);

}


// roda os testes de métodos a cada 30 segundos se a ESP estiver conectada ao WIFI.
void loop()
{
  if (WiFi.status() == WL_CONNECTED)
  {
    menu(); //chama a função que irá fazer as requisições a serem atendidas referente aos requisitos do trabalho
    delay(3000); // 30seg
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

  Serial.println("-==============================-");
  Serial.println("Sistema de Autenticacao RFID");
  Serial.println("Escolha uma opcao: ");
  Serial.println("1. Acessar o Sistema");
  Serial.println("2. Registrar uma nova TAG RFID");
  Serial.println("3. Visualizar uma TAG RFID");

  while(!Serial.available());

  opcao_string = Serial.readString();
  
  opcao = opcao_string.toInt();

  switch(opcao){

    case 1:

      acessaGET_Permissao();
      break;

    case 2:

      acessaPOST_registra();
      break;

    case 3:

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

void acessaGET_Permissao(){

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
    return;

  }

  Serial.print("Codigo de resposta HTTP: ");
  Serial.println(httpResponseCode);

  if(httpResponseCode == 200){
    Serial.println("Retorno do GET:");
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

