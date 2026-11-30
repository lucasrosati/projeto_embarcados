# Arquitetura

> Status: **implementada e testada na placa real** em 12/11/2026, com o ESP32 no hotspot do celular e o Mosquitto,
> o back-end e o dashboard no PC da mesma rede. Resultados no [plano de testes](test-plan.md). Fonte: [especificação v2](Especificacao_ESP32_WiFi_IDS_v2_MQTT_Direto.md), seções 2–8.

![Arquitetura de comunicação](arquitetura-comunicacao.png)

Fonte editável: [arquitetura-comunicacao.svg](arquitetura-comunicacao.svg). Para regerar o PNG: abrir o SVG no Chrome
headless com `--screenshot`.

## Fluxo do dado

```text
AP 2,4 GHz (canal fixo, rede autorizada)
   │ frames 802.11                     ▲ Wi-Fi STA (TCP/IP)
   ▼                                   │
ESP32: driver Wi-Fi STA + promiscuous
   callback de captura ──captureQueue──> TaskDetector ──alertQueue + notificação──> TaskTelemetry
                                                                                      │
                                                         esp-mqtt (task interna) <────┘
   │ MQTT por Wi-Fi
   ▼
Mosquitto (IP LAN do PC) → subscriber Python → validação/deduplicação → SQLite → FastAPI/WebSocket → dashboard
```

O ESP32 é o próprio cliente MQTT. **Não há ponte USB/serial→MQTT.** A serial serve só para flash e depuração.

## Rádio

- STA conectado e sniffer ligado **ao mesmo tempo**. Não desligamos a captura para publicar.
- Monitora apenas o canal do AP (a spec prevê um roteador de laboratório com canal 2,4 GHz fixo, 20 MHz; os testes
  usaram o hotspot de um celular, no canal 6). Sem `esp_wifi_set_channel` com o STA associado.
- O driver Wi-Fi arbitra o rádio. Mutex e semáforo protegem memória, não o RF.
- Limitação: frames podem se perder enquanto o rádio transmite. Os testes A e B ([test-plan](test-plan.md)) não
  mostraram drops na fila, mas a comparação formal entre eles ainda está pendente.

## FreeRTOS

| Mecanismo | Uso |
|---|---|
| Queue `captureQueue` | callback → `TaskDetector` (metadados compactos) |
| Queue `alertQueue` | `TaskDetector` → `TaskTelemetry` |
| Queue de 1 posição (`xQueueOverwrite`) | snapshot das estatísticas da janela, `TaskDetector` → `TaskTelemetry` |
| Task Notification (bits) | acordar `TaskTelemetry`: alerta imediato, janela fechada (stats) e broker conectado (status `online`) |
| Event Group | bits `WIFI_CONNECTED`, `SNIFFER_ACTIVE`, `MQTT_CONNECTED` |
| Mutex | não usado: cada contador tem uma task dona, e os contadores lidos por outras tasks são atômicos |

O callback roda na task do driver Wi-Fi (não é ISR): extrai metadados e faz `xQueueSend(..., 0)`, sem bloquear, sem
JSON, sem MQTT e sem log por pacote. A publicação usa `esp_mqtt_client_enqueue()` (não bloqueante).

## Detecção (limiares iniciais, hipóteses de laboratório)

| Regra | Condição | Severidade |
|---|---|---|
| `DEAUTH_BURST` | ≥ 20 deauth em 10 s, por BSSID | high |
| `DISASSOC_BURST` | ≥ 15 disassoc em 10 s, por BSSID | medium |

Cooldown de 30 s por regra e BSSID. Beacon e probe request entram só como estatística.

## Tópicos MQTT

| Tópico | QoS | Retain | Frequência |
|---|---|---|---|
| `ids/esp32-ids-01/stats` | 0 | não | 10 s |
| `ids/esp32-ids-01/alerts` | 1 | não | sob demanda, com cooldown |
| `ids/esp32-ids-01/status` | 1 | sim | na conexão e a cada 30 s; Last Will `offline` |

Os payloads usam JSON com `schema_version: 2` (exemplos na spec, §7). Alertas são deduplicados por `event_id` no SQLite,
porque QoS 1 pode duplicar. O backend adiciona `received_at` em UTC.

## Segurança

Credenciais Wi-Fi/MQTT ficam fora do Git, o broker exige autenticação e só fica acessível na LAN, nunca na internet, e
nenhum payload 802.11 é enviado ou persistido.
