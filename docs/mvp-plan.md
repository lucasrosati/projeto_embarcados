# Plano do MVP

> Fonte: [especificação v2](Especificacao_ESP32_WiFi_IDS_v2_MQTT_Direto.md), seção 10.
>
> **Documento histórico.** O checkpoint foi entregue em 12/11/2026 e as etapas "depois do checkpoint" foram
> implementadas e testadas na placa. O estado atual está no [README](../README.md#status) e no
> [plano de testes](test-plan.md); o que foi entregue no checkpoint está no relatório preenchido, em
> [`checkpoint/`](checkpoint/).

## Checkpoint — relatório até qui 12/11/2026

Entregar só o que existir de fato:

- Repositório público com a estrutura exigida
- README
- Esquemático básico do circuito (`/schematics`)
- Arquitetura com MQTT direto, **marcada como planejada** (depois implementada)
- Protótipo da interface
- (se possível) ESP32 conectado ao AP rodando promiscuous

### Etapas até o envio

| Etapa | O que fazer | Pronto quando |
|---|---|---|
| 0. Preparação | Confirmar o modelo da placa, instalar o ESP-IDF, adicionar todos como colaboradores, abrir uma Issue por tarefa | `idf.py --version` roda e todos têm acesso |
| 1. Bancada | Montar o circuito ([schematics](../schematics/README.md)) e testar cada peça sozinha: LED, LCD (buzzer adiado: falta transistor) | Foto da montagem tirada |
| 2. PoC de rádio | STA conectado + promiscuous, contadores por tipo de frame e canal na serial, 10 min rodando | Log salvo em `docs/checkpoint-evidence/` |
| 3. Aplicação mínima | Protótipo estático do dashboard com dados marcados como `synthetic`; esqueleto do subscriber com SQLite | Print do protótipo |
| 4. Documentação | Esquemático em `/schematics`, diagrama de arquitetura em imagem, README com integrantes e status real | Tudo no `main` |
| 5. Relatório | Preencher, exportar PDF e enviar | Enviado em 12/11 |

Ordem de corte se o tempo apertar: etapa 3 primeiro, depois o LCD. A etapa 2 é a evidência que mais pesa.

## Depois do checkpoint

1. **PoC de coexistência** (prioridade máxima): STA conectado + callback promiscuous + contadores na serial; imprimir o canal real; rodar 10 min.
2. **Detector:** `captureQueue`, `TaskDetector`, janelas, alertas sintéticos/live identificados.
3. **MQTT direto:** Mosquitto na LAN, cliente ESP32, publicar `stats`/`status`, testar `alerts` com JSON conhecido.
4. **Integração FreeRTOS:** `alertQueue`, Task Notification, Event Groups, reconexão, limites e métricas de drop.
5. **Aplicação:** subscriber Python, SQLite, API/WebSocket, dashboard real e histórico.
6. **Validação:** testes A–E ([test-plan](test-plan.md)), evidências e demonstração final.

Estimativa bruta: 3–5 semanas até a versão integrada e validada.

## Pendências de informação (resolvidas)

- Modelo exato do ESP32 e toolchain: ESP32 38 pinos (ESP-WROOM-32), ESP-IDF 6.0.1 via PlatformIO
- IP LAN do broker: detectado por `applications/broker/setup_credentials.py` (muda com a rede)
- Número do grupo e integrantes: grupo 18, integrantes no [README](../README.md#integrantes)
