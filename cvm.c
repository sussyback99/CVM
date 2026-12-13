#include "hcvm.h"

/*
 * EN: CLI: cvm [-ss|--show-stack] file1 [file2 ...]
 * RUS: CLI: cvm [-ss|--show-stack] файл1 [файл2 ...]
 */
int main(int argc, char **argv) {
    int show_stack = 0;      /* EN: flag | RUS: флаг */
    int first_file = 1;      /* EN: index of first file | RUS: индекс первого файла */

    /* EN: parse leading flags | RUS: разобрать ведущие флаги */
    for (int i = 1; i < argc; i++) {
        if (!strcmp(argv[i], "-ss") || !strcmp(argv[i], "--show-stack")) {
            show_stack = 1;
            first_file = i + 1;
        } else {
            first_file = i;
            break;
        }
    }

    char src[4096];          /* EN: source text buffer | RUS: буфер исходника */
    uint8_t code[256];       /* EN: bytecode | RUS: байткод */
    uint8_t out[256];        /* EN: stack snapshot | RUS: снимок стека */

    /* EN: process each file independently | RUS: обработать каждый файл отдельно */
    for (size_t i = (size_t)first_file; i < (size_t)argc; i++) {
        FILE *f = fopen(argv[i], "r");
        if (!f) {
            perror(argv[i]);
            continue;
        }

        size_t n = fread(src, 1, sizeof(src) - 1, f);
        src[n] = '\0';
        fclose(f);

        assemble_cvm(src, code);   /* EN: text -> bytecode | RUS: текст -> байткод */
        interp(code, out);         /* EN: run | RUS: исполнить */

        /* EN: optional stack printout | RUS: опциональная печать стека */
        if (show_stack) {
            int cnt = out[0];
            printf("stack: ");
            for (int j = 1; j <= cnt; j++)
                printf("%d ", out[j]);
            printf("\n");
        }
    }

    return 0;
}