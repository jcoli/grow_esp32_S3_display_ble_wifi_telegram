/**
Version: 1a
Tecnocoli - 04/2026
jcoli - Jeferson Coli - jcoli@tecnocoli.com.br
STM32F407VET6 - Grown
**/

#include "greenhouse.h"
// Não precisamos incluir eprom.h aqui porque a classe Greenhouse
// já usa as funções de eprom.h internamente via linkage global

// ============================================================================
// INSTÂNCIA GLOBAL ÚNICA
// ============================================================================

/**
 * @brief Instância única da estufa
 * 
 * Parâmetros:
 * - gh_id = 1: ID lógico da estufa (para múltiplas estufas no futuro)
 * - eeprom_base = 16384: Endereço base na SPI Flash para Service 1
 *   (compatível com var_grow_1[i].eprom_address do seu código original)
 */
Greenhouse gh(1, 16384);