#include "hcvm.h"

/*
 * EN: Convert source text into bytecode.
 *     Skips whitespace, strips '#' comments, handles '@' (blocking) prefix.
 * RUS: Превратить текст в байткод.
 *      Пропускает пробелы, вырезает '#'-комментарии, обрабатывает префикс '@' (блокирующий).
 */
int assemble_cvm(const char *src, uint8_t *out) {
    int n = 0;              /* EN: output byte count | RUS: число записанных байт */
    const char *p = src;    /* EN: cursor | RUS: курсор */

    while (*p) {
        /* EN: skip whitespace | RUS: пропустить пробелы */
        while (*p == ' ' || *p == '\t' || *p == '\n' || *p == '\r') p++;
        if (!*p) break;

        /* EN: '#' starts a comment until end of line | RUS: '#' — комментарий до конца строки */
        if (*p == '#') {
            while (*p && *p != '\n') p++;
            continue;
        }

        /* EN: '@' marks a blocking variant (B_*) | RUS: '@' — блокирующий вариант (B_*) */
        int is_b = 0;
        if (*p == '@') {
            is_b = 1;
            p++;
        }

        /* EN: read the word (letters/digits) | RUS: прочитать слово (буквы/цифры) */
        const char *start = p;
        while (isalnum((unsigned char)*p)) p++;
        int len = (int)(p - start);

        /* EN: match against known opcodes | RUS: сопоставить с известными опкодами */
        int op = -1;
        if      (len == 4 && !strncmp(start, "PUSH",  4)) op = is_b ? B_PUSH  : PUSH;
        else if (len == 3 && !strncmp(start, "POP",   3)) op = is_b ? B_POP   : POP;
        else if (len == 3 && !strncmp(start, "ADD",   3)) op = is_b ? B_ADD   : ADD;
        else if (len == 3 && !strncmp(start, "SUB",   3)) op = is_b ? B_SUB   : SUB;
        else if (len == 3 && !strncmp(start, "MUL",   3)) op = is_b ? B_MUL   : MUL;
        else if (len == 3 && !strncmp(start, "DIV",   3)) op = is_b ? B_DIV   : DIV;
        else if (len == 5 && !strncmp(start, "PRINT", 5)) op = is_b ? B_PRINT : PRINT;
        else if (len == 4 && !strncmp(start, "HALT",  4)) op = is_b ? B_HALT  : HALT;
        else if (len == 5 && !strncmp(start, "STORE", 5)) op = is_b ? B_STORE : STORE;
        else if (len == 4 && !strncmp(start, "LOAD",  4)) op = is_b ? B_LOAD  : LOAD;
        else if (len == 3 && !strncmp(start, "JMP",   3)) op = JMP;

        if (op < 0) return -1;   /* EN: unknown opcode | RUS: неизвестный опкод */

        out[n++] = (uint8_t)op;  /* EN: emit opcode | RUS: записать опкод */

        /* EN: PUSH/B_PUSH take one numeric argument | RUS: PUSH/B_PUSH принимают один числовой аргумент */
        if (op == PUSH || op == B_PUSH) {
            while (*p == ' ' || *p == '\t') p++;
            int v = 0;
            while (isdigit((unsigned char)*p)) v = v * 10 + (*p++ - '0');
            out[n++] = (uint8_t)v;
        }
        /* EN: STORE/B_STORE take two numeric arguments (address, value) | RUS: STORE/B_STORE принимают два числовых аргумента (адрес, значение) */
        else if (op == STORE || op == B_STORE) {
            while (*p == ' ' || *p == '\t') p++;
            int addr = 0;
            while (isdigit((unsigned char)*p)) addr = addr * 10 + (*p++ - '0');
            out[n++] = (uint8_t)addr;

            while (*p == ' ' || *p == '\t') p++;
            int val = 0;
            while (isdigit((unsigned char)*p)) val = val * 10 + (*p++ - '0');
            out[n++] = (uint8_t)val;
        }
        /* EN: LOAD/B_LOAD/JMP take one numeric argument (address) | RUS: LOAD/B_LOAD/JMP принимают один числовой аргумент (адрес) */
        else if (op == LOAD || op == B_LOAD || op == JMP) {
            while (*p == ' ' || *p == '\t') p++;
            int addr = 0;
            while (isdigit((unsigned char)*p)) addr = addr * 10 + (*p++ - '0');
            out[n++] = (uint8_t)addr;
        }
    }
    return n;
}