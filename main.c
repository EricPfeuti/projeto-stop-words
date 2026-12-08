/*
 * O Primeiro Dicionario do Samuel
 * Le um texto e monta um dicionario ordenado com as palavras distintas e suas
 * frequencias, ignorando stop words. Usa busca binaria recursiva e insercao
 * ordenada (sem sort).
 */
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_PALAVRAS 1000   /* maximo de palavras diferentes no dicionario */
#define MAX_STOP     1000   /* limite de seguranca para as stop words */
#define TAM_PALAVRA  101    /* 100 letras + '\0' */

/* Uma entrada do dicionario: a palavra e quantas vezes apareceu */
typedef struct {
    char palavra[TAM_PALAVRA];
    int  freq;
} Entrada;

/* Retorna 1 se c e letra (A-Z ou a-z): so letras formam palavras */
int eh_letra(int c) {
    return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z');
}

/* Le a proxima palavra de f, ja em minusculo.
   Retorna 1 se leu uma palavra, 0 se o arquivo acabou. */
int ler_palavra(FILE *f, char *buf) {
    int c, len = 0;

    /* pula tudo que nao e letra (espacos, pontuacao, numeros) */
    while ((c = getc(f)) != EOF && !eh_letra(c))
        ;
    if (c == EOF)
        return 0;

    /* junta as letras ate achar um separador */
    do {
        if (len < TAM_PALAVRA - 1)          /* protege o tamanho do buffer */
            buf[len++] = (char)tolower(c);  /* case insensitive */
        c = getc(f);
    } while (c != EOF && eh_letra(c));

    buf[len] = '\0';
    return 1;
}

/* Le as stop words ate uma linha em branco (ou o fim do arquivo).
   Retorna quantas foram lidas. */
int ler_stopwords(FILE *f, char stop[][TAM_PALAVRA]) {
    int n = 0, c, len = 0, letras_na_linha = 0;
    char buf[TAM_PALAVRA];

    while ((c = getc(f)) != EOF) {
        if (eh_letra(c)) {
            if (len < TAM_PALAVRA - 1)
                buf[len++] = (char)tolower(c);
            letras_na_linha = 1;
        } else {
            if (len > 0) {                  /* terminou uma stop word */
                buf[len] = '\0';
                if (n < MAX_STOP)
                    strcpy(stop[n++], buf);
                len = 0;
            }
            if (c == '\n') {
                if (!letras_na_linha)       /* linha em branco: fim da lista */
                    break;
                letras_na_linha = 0;
            }
        }
    }
    if (len > 0 && n < MAX_STOP) {          /* ultima palavra sem '\n' */
        buf[len] = '\0';
        strcpy(stop[n++], buf);
    }
    return n;
}

/* Retorna 1 se p esta na lista de stop words (busca simples) */
int eh_stopword(char stop[][TAM_PALAVRA], int n_stop, const char *p) {
    int i;
    for (i = 0; i < n_stop; i++)
        if (strcmp(stop[i], p) == 0)
            return 1;
    return 0;
}

/* Busca binaria RECURSIVA no dicionario (que esta sempre ordenado).
   Achou: retorna o indice.
   Nao achou: retorna -1 e grava em *pos onde a palavra deve ser inserida. */
int busca_binaria(Entrada v[], int ini, int fim, const char *p, int *pos) {
    int meio, cmp;

    if (ini > fim) {                        /* caso base: nao existe */
        *pos = ini;
        return -1;
    }
    meio = (ini + fim) / 2;
    cmp = strcmp(p, v[meio].palavra);
    if (cmp == 0)
        return meio;
    if (cmp < 0)                            /* vem antes: metade esquerda */
        return busca_binaria(v, ini, meio - 1, p, pos);
    return busca_binaria(v, meio + 1, fim, p, pos);   /* metade direita */
}

/* Insere p na posicao pos mantendo a ordem: desloca os elementos para a
   direita (do fim para o comeco) e grava a nova palavra com freq 1. */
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

    /* Uso: ./dicionario [stopwords.txt texto.txt]
       Sem argumentos, le tudo da entrada padrao: stop words, uma linha em
       branco e depois o texto. */
    if (argc >= 3) {
        fstop  = fopen(argv[1], "r");
        ftexto = fopen(argv[2], "r");
        if (!fstop || !ftexto) {
            fprintf(stderr, "erro ao abrir arquivos\n");
            return 1;
        }
    }

    n_stop = ler_stopwords(fstop, stop);

    /* Para cada palavra do texto: descarta stop word; se ja existe soma 1,
       senao insere na posicao ordenada. */
    while (ler_palavra(ftexto, palavra)) {
        if (eh_stopword(stop, n_stop, palavra))
            continue;

        idx = busca_binaria(dic, 0, n - 1, palavra, &pos);
        if (idx >= 0)
            dic[idx].freq++;
        else if (n < MAX_PALAVRAS)
            inserir_ordenado(dic, &n, pos, palavra);
    }

    /* Relatorio no formato exato exigido pelo enunciado */
    for (i = 0; i < n; i++)
        printf("%s, %d\n", dic[i].palavra, dic[i].freq);
    printf("\ntotal de palavras diferentes no dicionario = %d\n", n);

    return 0;
}
