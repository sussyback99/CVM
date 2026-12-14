#include "hcvm.h"

/*
 * EN: Execute bytecode. Stack is 8-bit (wrap-around is intentional).
 *     `out[0]` = number of valid items, `out[1..]` = stack snapshot.
 * RUS: Исполнить байткод. Стек 8-битный (переполнение — намеренное).
 *      `out[0]` = количество элементов, `out[1..]` = снимок стека.
 */
uint8_t *interp(uint8_t in[], uint8_t out[]) {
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
            if (sp > 0 && stack[sp - 1] != 0) {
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
            if (sp > 0 && stack[sp - 1] != 0) {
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
            if (sp > 0 && stack[sp - 1] != 0) {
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
            if (sp > 0 && stack[sp - 1] != 0) {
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
            if (sp > 0 && stack[sp - 1] != 0) {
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
            if (sp > 0 && stack[sp - 1] != 0) {
                uint8_t b = stack[sp - 1];
                sp--;
                uint8_t a = stack[sp - 1];
                stack[sp - 1] = (uint8_t)(a * b);
            }
            break;
        }

        /* EN: store value into memory | RUS: записать значение в память */
        case STORE: {
            uint8_t addr = in[ip++];
            uint8_t val = in[ip++];
            in[addr] = val;
            break;
        }

        /* EN: load value from memory onto stack | RUS: прочитать значение из памяти на стек */
        case LOAD: {
            uint8_t addr = in[ip++];
            stack[sp++] = in[addr];
            break;
        }

        /* EN: store, only if top != 0 | RUS: запись, только если верх != 0 */
        case B_STORE: {
            uint8_t addr = in[ip++];
            uint8_t val = in[ip++];
            if (sp > 0 && stack[sp - 1] != 0) {
                in[addr] = val;
            }
            break;
        }

        /* EN: pop top | RUS: снять верх */
        case POP:
            if (sp > 0) sp--;
            break;

        /* EN: pop, only if top != 0 | RUS: снять верх, только если верх != 0 */
        case B_POP: {
            if (sp > 0 && stack[sp - 1] != 0) {
                sp--;
            }
            break;
        }

        /* EN: load, only if top != 0 | RUS: чтение, только если верх != 0 */
        case B_LOAD: {
            uint8_t addr = in[ip++];
            if (sp > 0 && stack[sp - 1] != 0) {
                stack[sp++] = in[addr];
            }
            break;
        }

        /* EN: unconditional jump | RUS: безусловный прыжок */
        case JMP: {
            uint8_t addr = in[ip++];
            ip = addr;
            break;
        }

        /* EN: stop | RUS: останов */
        case HALT:
            goto done;

        /* EN: stop, only if top != 0 | RUS: останов, только если верх != 0 */
        case B_HALT: {
            if (sp > 0 && stack[sp - 1] != 0) {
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