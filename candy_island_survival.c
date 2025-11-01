/* candy_island_survival.c
   Mini-game 'Candy Island Survival' - Estruturas de Dados em C
   - Vetor estático (inventário)
   - Array dinâmico (redimensionável)
   - Lista encadeada
   - Busca sequencial, busca binária (iterativa/recursiva)
   - Selection Sort (com contagem de comparações e trocas)
   - Comparação simples entre vetor e lista (contagem de operações)
   Tema: ilha de doces (itens com nomes temáticos)
*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_STATIC 10
#define NAME_LEN 40

typedef struct {
    char nome[NAME_LEN];
    int prioridade; // para ordenação (menor = maior prioridade)
} Item;

/* ----------------------- VETOR ESTÁTICO (inventário) ----------------------- */
typedef struct {
    Item itens[MAX_STATIC];
    int n;
    long op_insercao; // contador de "operações" (deslocamentos) para comparação
    long op_remocao;
} VetorEstatico;

void inicializaVetor(VetorEstatico *v) {
    v->n = 0;
    v->op_insercao = v->op_remocao = 0;
}

int inserirVetor(VetorEstatico *v, Item it) {
    if (v->n >= MAX_STATIC) return 0; // cheio
    v->itens[v->n++] = it;
    // inserir no fim -> custo pequeno (0 deslocamentos), mas para comparar,
    // podemos considerar 1 operação por cópia:
    v->op_insercao += 1;
    return 1;
}

int removerVetorAt(VetorEstatico *v, int idx) {
    if (v->n == 0 || idx < 0 || idx >= v->n) return 0;
    // remover e shift à esquerda
    for (int i = idx; i < v->n - 1; i++) {
        v->itens[i] = v->itens[i + 1];
        v->op_remocao += 1; // conta cada deslocamento
    }
    v->n--;
    return 1;
}

void exibirVetor(VetorEstatico *v) {
    if (v->n == 0) {
        printf("Inventário (vetor): [vazio]\n");
        return;
    }
    printf("Inventário (vetor):\n");
    for (int i = 0; i < v->n; i++) {
        printf(" %d) %s (prio:%d)\n", i, v->itens[i].nome, v->itens[i].prioridade);
    }
}

/* ----------------------- ARRAY DINÂMICO (redimensionável) ------------------ */
typedef struct {
    Item *itens;
    int n;
    int capacity;
} VetorDinamico;

void inicializaVetorD(VetorDinamico *v, int cap) {
    v->itens = (Item*) malloc(sizeof(Item) * cap);
    v->n = 0;
    v->capacity = cap;
}

void redimensiona(VetorDinamico *v, int newcap) {
    v->itens = (Item*) realloc(v->itens, sizeof(Item) * newcap);
    v->capacity = newcap;
}

void inserirVetorD(VetorDinamico *v, Item it) {
    if (v->n >= v->capacity) redimensiona(v, v->capacity * 2);
    v->itens[v->n++] = it;
}

void removerVetorDAt(VetorDinamico *v, int idx) {
    if (idx < 0 || idx >= v->n) return;
    for (int i = idx; i < v->n - 1; i++) v->itens[i] = v->itens[i+1];
    v->n--;
    if (v->n > 0 && v->n <= v->capacity / 4) redimensiona(v, v->capacity / 2);
}

void exibirVetorD(VetorDinamico *v) {
    if (v->n == 0) {
        printf("Inventário (dinâmico): [vazio]\n");
        return;
    }
    printf("Inventário (dinâmico):\n");
    for (int i = 0; i < v->n; i++) {
        printf(" %d) %s (prio:%d)\n", i, v->itens[i].nome, v->itens[i].prioridade);
    }
}

/* ----------------------- LISTA ENCADEADA (inventário alternativo) --------- */
typedef struct Node {
    Item it;
    struct Node *next;
} Node;

typedef struct {
    Node *head;
    long op_insercao; // contador de travessias
    long op_remocao;
} ListaEnc;

void inicializaLista(ListaEnc *L) {
    L->head = NULL;
    L->op_insercao = L->op_remocao = 0;
}

void inserirListaFim(ListaEnc *L, Item it) {
    Node *novo = (Node*) malloc(sizeof(Node));
    novo->it = it;
    novo->next = NULL;
    if (L->head == NULL) {
        L->head = novo;
        L->op_insercao += 1; // operação para alocar/conectar
        return;
    }
    Node *p = L->head;
    while (p->next) {
        p = p->next;
        L->op_insercao += 1; // cada avanço conta como operação
    }
    p->next = novo;
    L->op_insercao += 1;
}

int removerListaPos(ListaEnc *L, int pos) {
    if (L->head == NULL || pos < 0) return 0;
    Node *p = L->head, *prev = NULL;
    int idx = 0;
    while (p && idx < pos) {
        prev = p;
        p = p->next;
        idx++;
        L->op_remocao += 1; // travessia
    }
    if (p == NULL) return 0;
    if (prev == NULL) L->head = p->next;
    else prev->next = p->next;
    free(p);
    L->op_remocao += 1;
    return 1;
}

void exibirLista(ListaEnc *L) {
    if (!L->head) {
        printf("Inventário (lista): [vazio]\n");
        return;
    }
    printf("Inventário (lista):\n");
    Node *p = L->head;
    int i = 0;
    while (p) {
        printf(" %d) %s (prio:%d)\n", i++, p->it.nome, p->it.prioridade);
        p = p->next;
    }
}

/* ----------------------- SELECTION SORT (contadores) ---------------------- */
typedef struct {
    long comparacoes;
    long trocas;
} SortStats;

void selectionSort(Item arr[], int n, SortStats *st) {
    st->comparacoes = 0;
    st->trocas = 0;
    for (int i = 0; i < n - 1; i++) {
        int min = i;
        for (int j = i + 1; j < n; j++) {
            st->comparacoes++;
            if (arr[j].prioridade < arr[min].prioridade) min = j;
        }
        if (min != i) {
            Item tmp = arr[i];
            arr[i] = arr[min];
            arr[min] = tmp;
            st->trocas++;
        }
    }
}

/* ----------------------- BUSCA BINÁRIA (iterativa e recursiva) ----------- */
int buscaBinariaIter(Item arr[], int n, int chave_prio) {
    int l = 0, r = n - 1;
    while (l <= r) {
        int m = l + (r - l) / 2;
        if (arr[m].prioridade == chave_prio) return m;
        if (arr[m].prioridade < chave_prio) l = m + 1;
        else r = m - 1;
    }
    return -1;
}

int buscaBinariaRec(Item arr[], int l, int r, int chave_prio) {
    if (l > r) return -1;
    int m = l + (r - l) / 2;
    if (arr[m].prioridade == chave_prio) return m;
    if (arr[m].prioridade < chave_prio) return buscaBinariaRec(arr, m+1, r, chave_prio);
    return buscaBinariaRec(arr, l, m-1, chave_prio);
}

/* ----------------------- FUNÇÕES AUXILIARES TEMA DOCE ---------------------- */
Item criaItem(const char *nome, int prio) {
    Item it;
    strncpy(it.nome, nome, NAME_LEN-1);
    it.nome[NAME_LEN-1] = '\0';
    it.prioridade = prio;
    return it;
}

void mostrarMenuPrincipal() {
    printf("\n=== CANDY ISLAND SURVIVAL ===\n");
    printf("Tema: ilha de doces 🍭🍬\n");
    printf("1) Testar inventário (vetor estático)\n");
    printf("2) Testar inventário (vetor dinâmico)\n");
    printf("3) Testar inventário (lista encadeada)\n");
    printf("4) Comparar vetor estático x lista (op counts)\n");
    printf("5) Ordenar inventário (Selection Sort) e testar busca binária\n");
    printf("6) Exemplos práticos (popula cenário doce)\n");
    printf("0) Sair\n");
    printf("Escolha: ");
}

/* ----------------------- MENU IMPLEMENTAÇÃO ------------------------------- */
void menuVetorEst(VetorEstatico *v) {
    int op;
    do {
        printf("\n--- Vetor Estático (cap %d) ---\n", MAX_STATIC);
        printf("1 Inserir item no fim\n2 Remover item por índice\n3 Exibir inventário\n4 Mostrar contadores (inserção/remoção)\n0 Voltar\nEscolha: ");
        scanf("%d", &op); getchar();
        if (op == 1) {
            char nome[NAME_LEN]; int pr;
            printf("Nome do item: "); fgets(nome, NAME_LEN, stdin); nome[strcspn(nome, "\n")] = 0;
            printf("Prioridade (int): "); scanf("%d", &pr); getchar();
            Item it = criaItem(nome, pr);
            if (!inserirVetor(v, it)) printf("Inventário cheio!\n");
        } else if (op == 2) {
            int idx; printf("Índice para remover: "); scanf("%d", &idx); getchar();
            if (!removerVetorAt(v, idx)) printf("Remoção inválida!\n");
        } else if (op == 3) exibirVetor(v);
        else if (op == 4) {
            printf("Operações inserção (estimadas): %ld\n", v->op_insercao);
            printf("Operações remoção (deslocamentos): %ld\n", v->op_remocao);
        }
    } while (op != 0);
}

void menuVetorDin(VetorDinamico *v) {
    int op;
    do {
        printf("\n--- Vetor Dinâmico ---\n");
        printf("1 Inserir item\n2 Remover item (índice)\n3 Exibir\n0 Voltar\nEscolha: ");
        scanf("%d", &op); getchar();
        if (op == 1) {
            char nome[NAME_LEN]; int pr;
            printf("Nome do item: "); fgets(nome, NAME_LEN, stdin); nome[strcspn(nome, "\n")] = 0;
            printf("Prioridade (int): "); scanf("%d", &pr); getchar();
            inserirVetorD(v, criaItem(nome, pr));
        } else if (op == 2) {
            int idx; printf("Índice para remover: "); scanf("%d", &idx); getchar();
            removerVetorDAt(v, idx);
        } else if (op == 3) exibirVetorD(v);
    } while (op != 0);
}

void menuLista(ListaEnc *L) {
    int op;
    do {
        printf("\n--- Lista Encadeada ---\n");
        printf("1 Inserir item no fim\n2 Remover por posição\n3 Exibir\n4 Mostrar contadores\n0 Voltar\nEscolha: ");
        scanf("%d", &op); getchar();
        if (op == 1) {
            char nome[NAME_LEN]; int pr;
            printf("Nome do item: "); fgets(nome, NAME_LEN, stdin); nome[strcspn(nome, "\n")] = 0;
            printf("Prioridade (int): "); scanf("%d", &pr); getchar();
            inserirListaFim(L, criaItem(nome, pr));
        } else if (op == 2) {
            int idx; printf("Índice para remover: "); scanf("%d", &idx); getchar();
            if (!removerListaPos(L, idx)) printf("Remoção inválida!\n");
        } else if (op == 3) exibirLista(L);
        else if (op == 4) {
            printf("Operações inserção (travessias estimadas): %ld\n", L->op_insercao);
            printf("Operações remoção (travessias estimadas): %ld\n", L->op_remocao);
        }
    } while (op != 0);
}

void compararVetorLista() {
    printf("\n--- Comparação simples: vetor estático vs lista encadeada ---\n");
    VetorEstatico v; inicializaVetor(&v);
    ListaEnc L; inicializaLista(&L);

    // vamos inserir 5 itens com custos
    Item exemplos[5] = {
        criaItem("Picolé de Metal", 5),
        criaItem("Biscoito de Cura", 2),
        criaItem("Pirulito Pesado", 4),
        criaItem("Goma de Aceleração", 3),
        criaItem("Balão Explosivo", 1)
    };

    // inserir no fim (vetor: 1 op por cópia; lista: travessias para inserir no fim)
    for (int i = 0; i < 5; i++) {
        inserirVetor(&v, exemplos[i]);
        inserirListaFim(&L, exemplos[i]);
    }

    printf("Inseridos 5 itens em ambos.\n");
    printf("Vetor - op_insercao: %ld | Lista - op_insercao: %ld\n", v.op_insercao, L.op_insercao);

    // Agora remova o 1º elemento (índice 0) várias vezes para medir deslocamentos
    removerVetorAt(&v, 0);
    removerListaPos(&L, 0);
    printf("Depois de remover índice 0 uma vez:\n");
    printf("Vetor - op_remocao (deslocamentos): %ld | Lista - op_remocao (travessias): %ld\n", v.op_remocao, L.op_remocao);

    exibirVetor(&v);
    exibirLista(&L);
}

void ordenarEBuscar() {
    // exemplo: cria vetor de itens desordenados, ordena com selection sort e testa buscas
    Item arr[8] = {
        criaItem("Bala Venenosa", 9),
        criaItem("Mel de Força", 2),
        criaItem("Docinho Curativo", 5),
        criaItem("Chocolate Placa", 7),
        criaItem("Caramelo Blindado", 1),
        criaItem("Jujuba Voadora", 4),
        criaItem("Macaron Ágil", 3),
        criaItem("Pirulito Explosivo", 6)
    };
    int n = 8;
    SortStats st;
    printf("\nInventário antes da ordenação (prioridade):\n");
    for (int i = 0; i < n; i++) printf(" %d) %s (p:%d)\n", i, arr[i].nome, arr[i].prioridade);

    selectionSort(arr, n, &st);
    printf("\nApós Selection Sort (ordenação por prioridade crescente):\n");
    for (int i = 0; i < n; i++) printf(" %d) %s (p:%d)\n", i, arr[i].nome, arr[i].prioridade);

    printf("\nStats: comparações=%ld, trocas=%ld\n", st.comparacoes, st.trocas);

    int chave;
    printf("Digite uma prioridade para buscar (ex: 4): ");
    scanf("%d", &chave); getchar();

    int idxIt = buscaBinariaIter(arr, n, chave);
    if (idxIt >= 0) printf("Busca iterativa: encontrado %s no índice %d\n", arr[idxIt].nome, idxIt);
    else printf("Busca iterativa: não encontrado.\n");

    int idxRec = buscaBinariaRec(arr, 0, n-1, chave);
    if (idxRec >= 0) printf("Busca recursiva: encontrado %s no índice %d\n", arr[idxRec].nome, idxRec);
    else printf("Busca recursiva: não encontrado.\n");
}

void popularCenario(VetorEstatico *v, VetorDinamico *vd, ListaEnc *L) {
    // adiciona itens temáticos doces
    Item a = criaItem("Picolé de Metal (arma)", 8);
    Item b = criaItem("Biscoito Curativo (comida)", 3);
    Item c = criaItem("Pirulito de Aço (arma)", 7);
    Item d = criaItem("Bala Explosiva (granada)", 1);
    Item e = criaItem("Goma Energética (boost)", 4);

    inserirVetor(v, a); inserirVetor(v, b); inserirVetor(v, c);
    inserirVetorD(vd, d); inserirVetorD(vd, e);
    inserirListaFim(L, criaItem("Macaron Reparador", 2));
    inserirListaFim(L, criaItem("Chocolate Blindado", 6));

    printf("Cenário populado: ilha doce com itens temáticos adicionados.\n");
}

/* ----------------------- MAIN --------------------------------------------- */
int main() {
    VetorEstatico v; inicializaVetor(&v);
    VetorDinamico vd; inicializaVetorD(&vd, 2);
    ListaEnc L; inicializaLista(&L);

    int opt;
    do {
        mostrarMenuPrincipal();
        scanf("%d", &opt); getchar();
        switch (opt) {
            case 1: menuVetorEst(&v); break;
            case 2: menuVetorDin(&vd); break;
            case 3: menuLista(&L); break;
            case 4: compararVetorLista(); break;
            case 5: ordenarEBuscar(); break;
            case 6: popularCenario(&v, &vd, &L); break;
            case 0: printf("Encerrando Candy Island. Boa sorte!\n"); break;
            default: printf("Opção inválida.\n");
        }
    } while (opt != 0);

    // limpeza
    free(vd.itens);
    // liberar lista
    Node *p = L.head;
    while (p) { Node *t = p->next; free(p); p = t; }

    return 0;
}
