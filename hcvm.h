#pragma once
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

/* EN: Array length helper (compile-time). | RUS: Хелпер длины массива (на этапе компиляции). */
#define LEN(a) (sizeof(a) / sizeof((a)[0]))

/*
 * EN: Opcodes. Normal ops execute unconditionally.
 *     B_* ("block") ops execute ONLY if the top of stack is not zero.
 * RUS: Опкоды. Обычные выполняются всегда.
 *      B_* ("block") выполняются ТОЛЬКО если верхушка стека не равна нулю.
 */
enum {
    PUSH, ADD, PRINT, HALT, SUB, MUL, DIV,               /* EN: normal | RUS: обычные */
    B_PUSH, B_ADD, B_PRINT, B_HALT, B_SUB, B_MUL, B_DIV, /* EN: blocking | RUS: блокирующие */
    STORE, LOAD, B_STORE, B_LOAD, JMP, POP, B_POP
};

/* EN: Run bytecode `in`, write stack snapshot to `out`. | RUS: Исполнить байткод `in`, записать снимок стека в `out`. */
uint8_t *interp(uint8_t in[], uint8_t out[]);

/* EN: Assemble source text into bytecode. Returns byte count, or -1 on error. | RUS: Собрать текст в байткод. Возвращает число байт или -1 при ошибке. */
int assemble_cvm(const char *src, uint8_t *out);