// Modo promiscuous (spec §2 e §4): ligado com o STA associado e nunca desligado para publicar.
#pragma once

#include <stdint.h>

#include "esp_err.h"

// Liga o sniffer (só frames de gerenciamento). Chamar depois de obter IP; depois de ligado, chamadas
// repetidas são ignoradas. Em caso de erro devolve o código e não marca SNIFFER_ACTIVE.
esp_err_t wifi_sniffer_start(void);

// Frames descartados porque a captureQueue estava cheia (acumulado desde o boot).
uint32_t wifi_sniffer_drops(void);
