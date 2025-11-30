#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// ===============================
//      STRUCTS PRINCIPAIS
// ===============================

// Cada pista contém um texto e um nível de importância
typedef struct Clue {
    char description[100];
    int importance;
    struct Clue* next;
} Clue;

// Lista encadeada de suspeitos
typedef struct Suspect {
    char name[50];
    int dangerLevel;
    struct Suspect* next;
} Suspect;

// Fila de casos pendentes
typedef struct Case {
    int id;
    char title[60];
    struct Case* next;
} Case;

// Árvore binária para arquivar casos resolvidos
typedef struct SolvedCase {
    int id;
    char result[80];
    struct SolvedCase* left;
    struct SolvedCase* right;
} SolvedCase;

// Estrutura principal do jogo
typedef struct {
    Clue* clues;
    Suspect* suspects;
    Case* pending;
    SolvedCase* solved;
} Game;

// ===============================
//         FUNÇÕES DE LISTA
// ===============================

void addClue(Game* g, char* text, int importance) {
    Clue* c = (Clue*)malloc(sizeof(Clue));
    strcpy(c->description, text);
    c->importance = importance;
    c->next = g->clues;
    g->clues = c;
}

void addSuspect(Game* g, char* name, int danger) {
    Suspect* s = (Suspect*)malloc(sizeof(Suspect));
    strcpy(s->name, name);
    s->dangerLevel = danger;
    s->next = g->suspects;
    g->suspects = s;
}

void printClues(Game* g) {
    Clue* p = g->clues;
    printf("\n--- Pistas ---\n");
    while (p) {
        printf("Pista: %s | Importância: %d\n", p->description, p->importance);
        p = p->next;
    }
}

void printSuspects(Game* g) {
    Suspect* s = g->suspects;
    printf("\n--- Suspeitos ---\n");
    while (s) {
        printf("Nome: %s | Periculosidade: %d\n", s->name, s->dangerLevel);
        s = s->next;
    }
}

// ===============================
//            FILA
// ===============================

void enqueueCase(Game* g, int id, char* title) {
    Case* c = (Case*)malloc(sizeof(Case));
    c->id = id;
    strcpy(c->title, title);
    c->next = NULL;

    if (!g->pending) {
        g->pending = c;
        return;
    }

    Case* p = g->pending;
    while (p->next)
        p = p->next;
    p->next = c;
}

Case* dequeueCase(Game* g) {
    if (!g->pending) return NULL;
    Case* c = g->pending;
    g->pending = g->pending->next;
    return c;
}

// ===============================
//        ÁRVORE BINÁRIA
// ===============================

SolvedCase* insertSolved(SolvedCase* root, int id, char* result) {
    if (!root) {
        SolvedCase* n = (SolvedCase*)malloc(sizeof(SolvedCase));
        n->id = id;
        strcpy(n->result, result);
        n->left = n->right = NULL;
        return n;
    }
    if (id < root->id)
        root->left = insertSolved(root->left, id, result);
    else
        root->right = insertSolved(root->right, id, result);

    return root;
}

void printSolved(SolvedCase* root) {
    if (!root) return;
    printSolved(root->left);
    printf("Caso %d resolvido: %s\n", root->id, root->result);
    printSolved(root->right);
}

// ===============================
//        INICIALIZAÇÃO
// ===============================

void initGame(Game* g) {
    g->clues = NULL;
    g->suspects = NULL;
    g->pending = NULL;
    g->solved = NULL;
}

// ===============================
//        JOGO DEMONSTRATIVO
// ===============================

int main() {
    Game game;
    initGame(&game);

    // Adicionando pistas
    addClue(&game, "Pegadas próximas ao local.", 2);
    addClue(&game, "Documento rasgado encontrado.", 3);

    // Adicionando suspeitos
    addSuspect(&game, "Carlos Silva", 4);
    addSuspect(&game, "Marina Torres", 2);

    // Casos pendentes (fila)
    enqueueCase(&game, 1, "Roubo no Armazém");
    enqueueCase(&game, 2, "Desaparecimento misterioso");

    // Resolver um caso
    Case* c = dequeueCase(&game);
    if (c) {
        game.solved = insertSolved(game.solved, c->id, "Caso solucionado com sucesso.");
        free(c);
    }

    // Impressão geral
    printClues(&game);
    printSuspects(&game);

    printf("\n--- Casos Resolvidos ---\n");
    printSolved(game.solved);

    return 0;
}
