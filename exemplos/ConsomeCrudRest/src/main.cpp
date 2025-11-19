/*
Engenharia de Computação - UPF
Comunicação de dados em Aplicações Embarcadas
Marcelo Trindade Rebonatto
13/10/2025
Consumidor Rest com Rotas e métodos
Usar para testar serviço crudMemPessoa2
*/

#include <WiFi.h>
#include <HTTPClient.h>
#include <ArduinoJson.h>

//#define EAP_ANONYMOUS_IDENTITY "anonymous@tuke.sk" //anonymous@example.com, or you can use also nickname@example.com
//#define EAP_IDENTITY "rebonatto"  //login
//const char* ssid = "Sou UPF";

const char* ssid = "raspberry";
const char* passwd = "rasp@2025";

// Your Domain name with URL path or IP address with path
// Inserção do URI (URL + URN) a acessar
String uri = "http://192.168.0.151:8000/crudMem/";

StaticJsonDocument<200> geraPessoas(int tipo);
void acessaGET(String URN);
void acessaPOST(String URN, int tipo);
void acessaPUT(String URN , int tipo);
void acessaDELETE1(String URN);
void acessaDELETE2(String URN , int tipo);
void testarMetodos();
String formataJsonTela(String str);

void setup() {
    /* Incializa gerador de número aleatório */
    randomSeed(analogRead(0));

    Serial.begin(9600);
    delay(5000);
    Serial.println();
    WiFi.disconnect(true);
    WiFi.mode(WIFI_STA);
    //WiFi.begin(ssid);
    WiFi.begin(ssid, passwd);
    //WiFi.begin(ssid, WPA2_AUTH_PEAP, EAP_ANONYMOUS_IDENTITY, EAP_IDENTITY, EAP_PASSWORD); //WITHOUT CERTIFICATE - WORKING WITH EXCEPTION ON RADIUS SERVER

    while (WiFi.status() != WL_CONNECTED) {
        delay(500);
        Serial.print(".");
    }
    Serial.println("MAC address: ");
    Serial.println(WiFi.macAddress());
    Serial.println("");
    Serial.println("IP address: ");
    Serial.println(WiFi.localIP());
}

void loop() {
    if(WiFi.status()== WL_CONNECTED)
        testarMetodos();
    else
        Serial.println("WiFi Disconnected");
}

void testarMetodos(){
    int quemaltera;
    String str, url;

    /* Usar com serviço crudMemPessoa2.py */
    acessaGET("");          delay(5000);
    // acessaPOST("", 1);      delay(5000);
    // acessaGET("");          delay(5000);
    // acessaPOST("", 2);      delay(5000);
    // acessaGET("");          delay(5000);
    // acessaGET("pessoa/2");  delay(5000);
    // acessaGET("");          delay(5000);
    // acessaGET("pessoa/1");  delay(5000);
    
    // quemaltera = random(4); /* caso use mais itens, alterar */
    // str = String(quemaltera);
    // acessaPUT("pessoa/"+str, quemaltera);       delay(5000);

    // acessaDELETE1("pessoa/"+str);               delay(5000);
    // acessaDELETE2("pessoa/"+str, quemaltera);   delay(5000);
}

void acessaPUT(String URN, int tipo){
    HTTPClient http;
    String rota;
    StaticJsonDocument<200> doc, docveio;
    String JsonGenerated;
    //String Jsonreceive;

    // Configura a conexão com URI via http
    rota = uri.c_str();
    rota.concat(URN.c_str());
    http.begin(rota.c_str());

    Serial.println("Vai acessar com PUT");
    Serial.println(rota);

    doc = geraPessoas(tipo);

    // Caso tipo não seja 1 ou 2 não vai alterar nada
    if (tipo == 1 ) // alteração da pessoa 1, na altura
        doc["altura"] = 1.5 + (random(50)/10);
    if (tipo == 2 )  // alteração da pessoa 2, no peso
        doc["peso"] = random(50, 100);   
    
    serializeJson(doc, JsonGenerated);
    Serial.println(JsonGenerated);

    // Envia uma requisição com o método PUT
    int httpResponseCode = http.PUT(JsonGenerated);
    if (httpResponseCode > 0) {
        Serial.print("Código de resposta HTTP: ");
        Serial.println(httpResponseCode);
        if (httpResponseCode == 200){
            Serial.print("Retorno PUT de ");
            Serial.println(rota.c_str());
            String payload = http.getString();
            deserializeJson(docveio, payload);
            Serial.println(payload);
            //Serial.println("Bonitinho");
            //serializeJsonPretty(docveio, Jsonreceive);
            //Serial.println(Jsonreceive);
        }
        else {
            String payload = http.getString(); // Para evitar erros na biblioteca
            Serial.print("Erro no processamento da requisição ");
            Serial.println(httpResponseCode);    
        }
    }
    else {
        Serial.print("Erro de acesso ao Serviço: ");                
        Serial.println(httpResponseCode);
    }
    http.end();
}

void acessaPOST(String URN, int tipo){
    /* Tipo 1 = Uma pessoa, Tipo 2 = outra pessoa, tipo 3 = outra ainda */
    HTTPClient http;
    String rota;
    StaticJsonDocument<200> doc, docveio;
    String JsonGenerated;
    //String Jsonreceive;

    // Configura a conexão com URI via http
    rota = uri.c_str();
    rota.concat(URN.c_str());
    http.begin(rota.c_str());
    Serial.println("Vai acessar com POST");
    Serial.println(rota);

    doc = geraPessoas(tipo); 

    serializeJson(doc, JsonGenerated);
    Serial.println(JsonGenerated);

    int httpResponseCode = http.POST(JsonGenerated);
    if (httpResponseCode > 0) {
        Serial.print("Código de resposta HTTP: ");
        Serial.println(httpResponseCode);
        if (httpResponseCode == 200){
            Serial.print("Retorno POST de ");
            Serial.println(rota.c_str());
            String payload = http.getString();
            deserializeJson(docveio, payload);
            Serial.println(payload);
            //Serial.println("Bonitinho");
            //serializeJsonPretty(docveio, Jsonreceive);
            //Serial.println(Jsonreceive);
        }
        else {
            String payload = http.getString(); // Para evitar erros na biblioteca
            Serial.print("Erro no processamento da requisição ");
            Serial.println(httpResponseCode);    
        }
    }
    else {
        Serial.print("Erro de acesso ao Serviço: ");                
        Serial.println(httpResponseCode);
    }
    http.end();
}

void acessaGET(String URN){
    HTTPClient http;
    String rota;
    StaticJsonDocument<200> docveio;

    // Configura a conexão com URI via http
    rota = uri.c_str();
    rota.concat(URN.c_str());
    http.begin(rota.c_str());

    // Envia uma requisição com o método GET
    int httpResponseCode = http.GET();
    if (httpResponseCode > 0) {
        Serial.print("Código de resposta HTTP: ");
        Serial.println(httpResponseCode);
        if (httpResponseCode == 200){
            Serial.print("Retorno GET de ");
            Serial.println(rota.c_str());
            String payload = http.getString();
            Serial.println(payload);
            Serial.println(formataJsonTela(payload));
        }
        else {
            String payload = http.getString(); // Para evitar erros na biblioteca
            Serial.print("Erro no processamento da requisição ");
            Serial.println(httpResponseCode);    
            Serial.println(http.getString());
        }
    }
    else {
        Serial.print("Erro de acesso ao Serviço: ");                
        Serial.println(httpResponseCode);    
    }
    http.end();
}

void acessaDELETE1(String URN){
    HTTPClient http;
    String rota;
    StaticJsonDocument<200> docveio;

    // Configura a conexão com URI via http
    rota = uri.c_str();
    rota.concat(URN.c_str());
    http.begin(rota.c_str());

    // Envia uma requisição para o método DELETE (não está implementado nessa biblioteca)
    int httpResponseCode = http.sendRequest("DELETE");
    if (httpResponseCode > 0) {
        Serial.print("Código de resposta HTTP: ");
        Serial.println(httpResponseCode);
        if (httpResponseCode == 200){
            Serial.print("Retorno DELETE1 de ");
            Serial.println(rota.c_str());
            String payload = http.getString();
            Serial.println(payload);
            Serial.println(formataJsonTela(payload));
        }
        else {
            String payload = http.getString(); // Para evitar erros na biblioteca
            Serial.print("Erro no processamento da requisição ");
            Serial.println(httpResponseCode);    
            Serial.println(http.getString());
        }
    }
    else {
        Serial.print("Erro de acesso ao Serviço: ");                
        Serial.println(httpResponseCode);    
    }
    // Free resources
    http.end();
}


void acessaDELETE2(String URN, int tipo){
    HTTPClient http;
    String rota;
    String JsonGenerated;    
    StaticJsonDocument<200> doc, docveio;

    // Configura a conexão com URI via http
    rota = uri.c_str();
    rota.concat(URN.c_str());
    http.begin(rota.c_str());

    doc["id"] = 1;
    serializeJson(doc, JsonGenerated);
    Serial.println(JsonGenerated);

    // Envia uma requisição com o método DELETE. Pode-se usar o método PATH (tem no serviço?) Não recomendado
    int httpResponseCode = http.PATCH(JsonGenerated);

    if (httpResponseCode > 0) {
        Serial.print("Código de resposta HTTP: ");
        Serial.println(httpResponseCode);
        if (httpResponseCode == 200){
            Serial.print("Retorno DELETE2 de ");
            Serial.println(rota.c_str());
            String payload = http.getString();
            Serial.println(payload);
            Serial.println(formataJsonTela(payload));
        }
        else {
            String payload = http.getString(); // Para evitar erros na biblioteca
            Serial.print("Erro no processamento da requisição ");
            Serial.println(httpResponseCode);    
        }
    }
    else {
        Serial.print("Erro de acesso ao Serviço: ");                
        Serial.println(httpResponseCode);    
    }
    http.end();
}

StaticJsonDocument<200> geraPessoas(int tipo){
    StaticJsonDocument<200> doc;

    if (tipo == 1){
        doc["id"] = 1;
        doc["nome"] = "Bilguêiti Silva";
        doc["altura"] = 1.65;    // 1.7
        doc["peso"] = 75;        // 100
    } else if (tipo == 2){
        doc["id"] = 2;
        doc["nome"] = "Torvalino Ferreira";
        doc["altura"] = 1.7;
        doc["peso"] = 64;
    } else if (tipo == 3){
        doc["id"] = 3;
        doc["nome"] = "Ólanmusgo Santos";
        doc["altura"] = 1.88;
        doc["peso"] = 64;
    } else {
        doc["id"] = 999;
        doc["nome"] = "Não sei o nome";
        doc["altura"] = 1.7;
        doc["peso"] = 95;
    }
    return doc;
}

String formataJsonTela(String str){
    String Jsonreceive;    
    StaticJsonDocument<300> docveio;

    deserializeJson(docveio, str);
    serializeJsonPretty(docveio, Jsonreceive);

    return Jsonreceive;
}
