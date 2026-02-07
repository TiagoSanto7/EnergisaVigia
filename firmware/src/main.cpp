#include "vision.h"
#include "alerts.h"
#include "wifi_manager.h"

// Definições de Hardware
const int BUZZER_PIN = 12;
const float RISK_THRESHOLD = 0.85; // 85% de certeza da IA

void setup()
{
    Serial.begin(115200);

    // Inicializa a câmera e carrega o modelo MHCNN na memória
    if (!initCamera() || !loadMHCNNModel())
    {
        Serial.println("Erro ao iniciar Hardware de IA");
        return;
    }

    pinMode(BUZZER_PIN, OUTPUT);
    initBLEBeacon(); // Inicia o rádio Bluetooth em modo alerta
}

void loop()
{
    // 1. Captura frame da câmera
    camera_fb_t *frame = esp_camera_fb_get();

    // 2. Executa a Inferência On-Device (MHCNN)
    // Não envia para a nuvem, processa localmente
    float prediction = runInference(frame);

    if (prediction > RISK_THRESHOLD)
    {
        // 3. Ação Imediata (Baixa Latência)
        triggerLocalAlerts();
    }

    esp_camera_fb_return(frame);
    delay(100); // Frequência de monitoramento
}

void triggerLocalAlerts()
{
    // Som de alerta no local
    digitalWrite(BUZZER_PIN, HIGH);

    // Transmite o Escudo Digital via Bluetooth para celulares próximos
    startEmergencyBeacon("ALERTA: Rede Elétrica próximo de você!");

    char mensagemFormatada[64];
    const char *tipoRisco;

    // Monta a string: "Risco Incêndio detectado"
    sprintf(mensagemFormatada, "Risco %s detectado", tipoRisco);

    if (WiFi.status() == WL_CONNECTED)
    {
        sendAlertToBackend(GPS_LAT, GPS_LONG, mensagemFormatada);
    }
}
3. Protótipo da Task de Segundo Plano(backend / app / tasks.py)
    Como você mencionou Celery e Redis,
    aqui está como o servidor processaria o alerta vindo do poste:
