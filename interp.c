#include "hcvm.h"

/*
 * EN: Execute bytecode. Stack is 8-bit (wrap-around is intentional).
 *     `out[0]` = number of valid items, `out[1..]` = stack snapshot.
 * RUS: Исполнить байткод. Стек 8-битный (переполнение — намеренное).
 *      `out[0]` = количество элементов, `out[1..]` = снимок стека.
 */
uint8_t *interp(const uint8_t in[], uint8_t out[]) {
    uint8_t stack[256] = {0};   /* EN: value stack | RUS: стек значений */
    int ip = 0;                 /* EN: instruction pointer | RUS: указатель инструкций */
    int sp = 0;                 /* EN: stack pointer (count) | RUS: указатель стека (количество) */

    while (1) {
        uint8_t op = in[ip++];  /* EN: fetch | RUS: выборка */

        switch (op) {
        /* EN: push argument unconditionally | RUS: положить аргумент всегда */
        case PUSH:
            stack[sp++] = in[ip++];
            break;

        /* EN: push only if top != 0 | RUS: положить только если верх != 0 */
        case B_PUSH: {
            uint8_t v = in[ip++];          /* EN: always consume argument | RUS: аргумент читаем всегда */
            if (stack[sp - 1] != 0) {
                stack[sp++] = v;
            }
            break;
        }

        /* EN: addition | RUS: сложение */
        case ADD: {
            uint8_t b = stack[sp - 1];
            sp--;
            uint8_t a = stack[sp - 1];
            stack[sp - 1] = (uint8_t)(a + b);
            break;
        }

        /* EN: addition, only if top != 0 | RUS: сложение, только если верх != 0 */
        case B_ADD: {
            if (stack[sp - 1] != 0) {
                uint8_t b = stack[sp - 1];
                sp--;
                uint8_t a = stack[sp - 1];
                stack[sp - 1] = (uint8_t)(a + b);
            }
            break;
        }

        /* EN: print top (peek, no pop) | RUS: напечатать верх (без снятия) */
        case PRINT:
            printf("%hhu\n", (unsigned char)stack[sp - 1]);
            break;

        /* EN: print, only if top != 0 | RUS: печать, только если верх != 0 */
        case B_PRINT: {
            if (stack[sp - 1] != 0) {
                printf("%hhu\n", (unsigned char)stack[sp - 1]);
            }
            break;
        }

        /* EN: subtraction (a - b) | RUS: вычитание (a - b) */
        case SUB: {
            uint8_t b = stack[sp - 1];
            sp--;
            uint8_t a = stack[sp - 1];
            stack[sp - 1] = (uint8_t)(a - b);
            break;
        }

        /* EN: subtraction, only if top != 0 | RUS: вычитание, только если верх != 0 */
        case B_SUB: {
            if (stack[sp - 1] != 0) {
                uint8_t b = stack[sp - 1];
                sp--;
                uint8_t a = stack[sp - 1];
                stack[sp - 1] = (uint8_t)(a - b);
            }
            break;
        }

        /* EN: division, abort on zero divisor | RUS: деление, остановка при нуле */
        case DIV: {
            uint8_t b = stack[sp - 1];
            if (b == 0) {
                printf("undefined behavior\n");
                return NULL;
            }
            sp--;
            uint8_t a = stack[sp - 1];
            stack[sp - 1] = (uint8_t)(a / b);
            break;
        }

        /* EN: division, only if top != 0 | RUS: деление, только если верх != 0 */
        case B_DIV: {
            if (stack[sp - 1] != 0) {
                uint8_t b = stack[sp - 1];
                if (b == 0) {
                    printf("undefined behavior\n");
                    return NULL;
                }
                sp--;
                uint8_t a = stack[sp - 1];
                stack[sp - 1] = (uint8_t)(a / b);
            }
            break;
        }

        /* EN: multiplication | RUS: умножение */
        case MUL: {
            uint8_t b = stack[sp - 1];
            sp--;
            uint8_t a = stack[sp - 1];
            stack[sp - 1] = (uint8_t)(a * b);
            break;
        }

        /* EN: multiplication, only if top != 0 | RUS: умножение, только если верх != 0 */
        case B_MUL: {
            if (stack[sp - 1] != 0) {
                uint8_t b = stack[sp - 1];
                sp--;
                uint8_t a = stack[sp - 1];
                stack[sp - 1] = (uint8_t)(a * b);
            }
            break;
        }

        /* EN: stop | RUS: останов */
        case HALT:
            goto done;

        /* EN: stop, only if top != 0 | RUS: останов, только если верх != 0 */
        case B_HALT: {
            if (stack[sp - 1] != 0) {
                goto done;
            }
            break;
        }

        /* EN: unknown opcode | RUS: неизвестный опкод */
        default:
            printf("undefined syntax opcode!\n");
            break;
        }
    }

done:
    out[0] = (uint8_t)sp;             /* EN: item count | RUS: количество элементов */
    for (int i = 0; i < sp; i++) {
        out[i + 1] = stack[i];        /* EN: copy stack bottom-up | RUS: копировать стек снизу вверх */
    }
    return out;
}