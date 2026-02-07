# Energisa Vigia: Inteligência de Borda para Segurança de Redes

O Energisa Vigia é uma solução de monitoramento preventivo que utiliza Inteligência Artificial de Borda (Edge AI) para mitigar acidentes elétricos e furtos de ativos. Através de modelos de Deep Learning (MHCNN) rodando localmente em microcontroladores de baixo custo, o sistema identifica situações de risco e reage em milissegundos, independentemente da disponibilidade de conectividade.

## Diferenciais da Solução

- Inferência On-Device: Processamento de imagem local (ESP32-S3), eliminando a latência de envio para nuvem e garantindo funcionamento em áreas remotas.

- Escudo Digital (BLE): Notificação direta para smartphones próximos via Bluetooth sem necessidade de pareamento.

- Resiliência de Dados: Arquitetura baseada em Broker (Redis) e tarefas assíncronas (Celery) para garantir que alertas cheguem à central assim que a rede for restabelecida.

## Estrutura de Código

1. Firmware (Edge AI)
Localizado em firmware/src/main.cpp, este código é responsável pelo ciclo de vida crítico:

        Captura: Coleta frames da câmera integrada.

        Detecção: Executa o modelo MHCNN para classificar riscos (escadas, humanos em postes, furtos).

        Resposta: Se a confiança ultrapassar o RISK_THRESHOLD, ativa o buzzer e o sinal Bluetooth.

2. Backend (Orquestração e Alertas)
Localizado em backend/app/tasks.py, gerencia a inteligência logística:

        Gestão de Filas: Utiliza Redis como broker para evitar perda de pacotes.

        Notificação Multicanal: Dispara alertas via API para o Centro de Operações da Energisa, Defesa Civil e canais de comunicação direta (WhatsApp/SMS).

        Mapa de Calor: Registra geolocalização para análise preditiva de hotspots de acidentes.

```
energisavigia/
├── firmware/              # Código que vai no ESP32-S3
│   ├── src/
│   │   ├── main.cpp       # Lógica principal (Loop de detecção)
│   │   ├── vision.cpp     # Interface com a câmera e MHCNN
│   │   └── alerts.cpp     # Acionamento de Buzzer e BLE Beacon
│   ├── model/
│   │   └── model_data.h   # MHCNN quantizada em array de bytes (Hex)
│   └── platformio.ini     # Configurações de build
├── backend/               # Servidor que recebe os alertas
│   ├── app/
│   │   ├── main.py        # API FastAPI/Flask
│   │   ├── tasks.py       # Tasks do Celery (Envio de WhatsApp/Email)
│   │   └── worker.py      # Configuração do Broker (Redis/RabbitMQ)
│   ├── requirements.txt
│   └── docker-compose.yml # Para subir o Redis e o Backend rápido
├── docs/                  # Documentação e Fotos do Protótipo
└── README.md              # O "Pitch" escrito com as instruções
```

## Tecnologias Utilizadas
#### Linguagens: C++ (Firmware), Python (Backend).

#### Frameworks de IA: TensorFlow Lite Micro / PyTorch.

#### Infraestrutura: Redis, Celery, FastAPI/Flask.

#### Hardware: ESP32-S3 com câmera, Buzzer piezoelétrico.

## Fluxo de Dados
POSTE (ESP32-S3): Detecta aproximação perigosa -> Aciona som local -> Envia pacote JSON com coordenadas e métricas do dispositivo.

BROKER (Redis): Recebe e enfileira a demanda de segurança.

WORKER (Celery): Processa o alerta, registra no banco de dados e notifica os responsáveis em tempo real.

