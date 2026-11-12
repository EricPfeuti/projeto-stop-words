#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_PALAVRAS 1000
#define MAX_STOP     1000
#define TAM_PALAVRA  101

typedef struct {
    char palavra[TAM_PALAVRA];
    int  freq;
} Entrada;

int eh_letra(int c) {
    return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z');
}

int ler_palavra(FILE *f, char *buf) {
    int c, len = 0;

    while ((c = getc(f)) != EOF && !eh_letra(c))
        ;
    if (c == EOF)
        return 0;

    do {
        if (len < TAM_PALAVRA - 1)
            buf[len++] = (char)tolower(c);
        c = getc(f);
    } while (c != EOF && eh_letra(c));

    buf[len] = '\0';
    return 1;
}

int ler_stopwords(FILE *f, char stop[][TAM_PALAVRA]) {
    int n = 0, c, len = 0, letras_na_linha = 0;
    char buf[TAM_PALAVRA];

    while ((c = getc(f)) != EOF) {
        if (eh_letra(c)) {
            if (len < TAM_PALAVRA - 1)
                buf[len++] = (char)tolower(c);
            letras_na_linha = 1;
        } else {
            if (len > 0) {
                buf[len] = '\0';
                if (n < MAX_STOP)
                    strcpy(stop[n++], buf);
                len = 0;
            }
            if (c == '\n') {
                if (!letras_na_linha)
                    break;
                letras_na_linha = 0;
            }
        }
    }
    if (len > 0 && n < MAX_STOP) {
        buf[len] = '\0';
        strcpy(stop[n++], buf);
    }
    return n;
}

int eh_stopword(char stop[][TAM_PALAVRA], int n_stop, const char *p) {
    int i;
    for (i = 0; i < n_stop; i++)
        if (strcmp(stop[i], p) == 0)
            return 1;
    return 0;
}

int busca_binaria(Entrada v[], int ini, int fim, const char *p, int *pos) {
    int meio, cmp;

    if (ini > fim) {
        *pos = ini;
        return -1;
    }
    meio = (ini + fim) / 2;
    cmp = strcmp(p, v[meio].palavra);
    if (cmp == 0)
        return meio;
    if (cmp < 0)
        return busca_binaria(v, ini, meio - 1, p, pos);
    return busca_binaria(v, meio + 1, fim, p, pos);
}

void inserir_ordenado(Entrada v[], int *n, int pos, const char *p) {
    int i;
    for (i = *n; i > pos; i--)
        v[i] = v[i - 1];
    strcpy(v[pos].palavra, p);
    v[pos].freq = 1;
    (*n)++;
}

int main(int argc, char *argv[]) {
    static char    stop[MAX_STOP][TAM_PALAVRA];
    static Entrada dic[MAX_PALAVRAS];
    char palavra[TAM_PALAVRA];
    int n_stop, n = 0, idx, pos, i;
    FILE *fstop = stdin, *ftexto = stdin;

    if (argc >= 3) {
        fstop  = fopen(argv[1], "r");
        ftexto = fopen(argv[2], "r");
        if (!fstop || !ftexto) {
            fprintf(stderr, "erro ao abrir arquivos\n");
            return 1;
        }
    }

    n_stop = ler_stopwords(fstop, stop);

    while (ler_palavra(ftexto, palavra)) {
        if (eh_stopword(stop, n_stop, palavra))
            continue;

        idx = busca_binaria(dic, 0, n - 1, palavra, &pos);
        if (idx >= 0)
            dic[idx].freq++;
        else if (n < MAX_PALAVRAS)
            inserir_ordenado(dic, &n, pos, palavra);
    }

    for (i = 0; i < n; i++)
        printf("%s, %d\n", dic[i].palavra, dic[i].freq);
    printf("\ntotal de palavras diferentes no dicionario = %d\n", n);

    return 0;
}