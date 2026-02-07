from celery import Celery
import requests

app = Celery('energisa_tasks', broker='redis://localhost:6379/0')

@app.task
def process_emergency_alert(device_id, location):
    """
    Task executada em segundo plano quando o dispositivo reporta risco.
    """
    # 1. Registra no mapa de calor da Energisa
    save_to_database(device_id, location)

    # 2. Notifica a Defesa Civil ou Centro de Operações
    msg = f"ALERTA CRÍTICO: Risco de acidente no Dispositivo {device_id}. Local: {location}"
    
    # Exemplo: Integração com API de WhatsApp/SMS
    requests.post("https://api.energisa.com.br/notify", json={"msg": msg})
    
    return "Notificações enviadas com sucesso"