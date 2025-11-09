#include <stdio.h>
#include <stdlib.h>

#define MAX_FILA 5
#define MAX_PILHA 3

typedef struct {
    int id;
    char tipo; // I, O, T, L
} Peca;

// ---------- FILA CIRCULAR ----------
typedef struct {
    Peca itens[MAX_FILA];
    int inicio;
    int fim;
    int total;
} Fila;

void inicializarFila(Fila *f) {
    f->inicio = 0;
    f->fim = 0;
    f->total = 0;
}

int filaVazia(Fila *f) { return f->total == 0; }
int filaCheia(Fila *f) { return f->total == MAX_FILA; }

void enqueue(Fila *f, Peca p) {
    if (filaCheia(f)) {
        printf("Fila cheia! Não é possível adicionar nova peça.\n");
        return;
    }
    f->itens[f->fim] = p;
    f->fim = (f->fim + 1) % MAX_FILA;
    f->total++;
    printf("Peça [%d - %c] adicionada à fila.\n", p.id, p.tipo);
}

Peca dequeue(Fila *f) {
    Peca removida = {-1, '?'};
    if (filaVazia(f)) {
        printf("Fila vazia! Nenhuma peça para jogar.\n");
        return removida;
    }
    removida = f->itens[f->inicio];
    f->inicio = (f->inicio + 1) % MAX_FILA;
    f->total--;
    printf("Peça jogada: [%d - %c]\n", removida.id, removida.tipo);
    return removida;
}

void mostrarFila(Fila *f) {
    printf("\n🎮 Fila (frente → fim): ");
    if (filaVazia(f)) { printf("[vazia]\n"); return; }
    for (int i = 0, idx = f->inicio; i < f->total; i++, idx = (idx + 1) % MAX_FILA)
        printf("[%d-%c] ", f->itens[idx].id, f->itens[idx].tipo);
    printf("\n");
}

// ---------- PILHA ----------
typedef struct {
    Peca itens[MAX_PILHA];
    int topo;
} Pilha;

void inicializarPilha(Pilha *p) { p->topo = -1; }
int pilhaVazia(Pilha *p) { return p->topo == -1; }
int pilhaCheia(Pilha *p) { return p->topo == MAX_PILHA - 1; }

void push(Pilha *p, Peca x) {
    if (pilhaCheia(p)) {
        printf("Pilha cheia! Não é possível reservar mais peças.\n");
        return;
    }
    p->itens[++p->topo] = x;
    printf("Peça [%d - %c] reservada.\n", x.id, x.tipo);
}

Peca pop(Pilha *p) {
    Peca removida = {-1, '?'};
    if (pilhaVazia(p)) {
        printf("Pilha vazia! Nenhuma peça para recuperar.\n");
        return removida;
    }
    removida = p->itens[p->topo--];
    printf("Peça [%d - %c] retirada da reserva.\n", removida.id, removida.tipo);
    return removida;
}

void mostrarPilha(Pilha *p) {
    printf("\nPilha (topo → base): ");
    if (pilhaVazia(p)) { printf("[vazia]\n"); return; }
    for (int i = p->topo; i >= 0; i--)
        printf("[%d-%c] ", p->itens[i].id, p->itens[i].tipo);
    printf("\n");
}

// ---------- TROCA EM BLOCO ----------
void trocaEmBloco(Fila *fila, Pilha *pilha) {
    if (filaVazia(fila) && pilhaVazia(pilha)) {
        printf("Nenhuma peça para trocar.\n");
        return;
    }

    printf("\n🔄 Realizando troca em bloco...\n");

    // 1️⃣ Mover todas as peças da pilha para o fim da fila
    while (!pilhaVazia(pilha) && !filaCheia(fila)) {
        Peca p = pop(pilha);
        enqueue(fila, p);
    }

    // 2️⃣ Mover todas as peças da fila para a pilha (até encher)
    while (!filaVazia(fila) && !pilhaCheia(pilha)) {
        Peca p = dequeue(fila);
        push(pilha, p);
    }

    printf("Troca em bloco concluída!\n");
}

// ---------- MAIN ----------
int main() {
    Fila fila;
    Pilha pilha;
    inicializarFila(&fila);
    inicializarPilha(&pilha);

    int opcao, contadorID = 1;

    do {
        printf("\n===== GERENCIADOR DE PEÇAS - TETRIS STACK =====\n");
        printf("1. Adicionar peça na fila (enqueue)\n");
        printf("2. Jogar peça da fila (dequeue)\n");
        printf("3. Reservar peça (push)\n");
        printf("4. Recuperar peça da reserva (pop)\n");
        printf("5. Mostrar fila e pilha\n");
        printf("6. Troca em bloco (fila ↔ pilha)\n");
        printf("0. Sair\n");
        printf("Escolha: ");
        scanf("%d", &opcao);
        getchar();

        switch (opcao) {
            case 1: {
                if (filaCheia(&fila)) {
                    printf("Fila cheia! Jogue ou troque peças.\n");
                    break;
                }
                char tipo;
                printf("Digite o tipo da peça (I, O, T, L): ");
                scanf(" %c", &tipo);
                Peca nova = {contadorID++, tipo};
                enqueue(&fila, nova);
                break;
            }
            case 2:
                dequeue(&fila);
                break;
            case 3: {
                if (filaVazia(&fila)) {
                    printf("Sem peças na fila para reservar!\n");
                    break;
                }
                Peca p = dequeue(&fila);
                push(&pilha, p);
                break;
            }
            case 4:
                pop(&pilha);
                break;
            case 5:
                mostrarFila(&fila);
                mostrarPilha(&pilha);
                break;
            case 6:
                trocaEmBloco(&fila, &pilha);
                break;
            case 0:
                printf("\nEncerrando o jogo. Até a próxima!\n");
                break;
            default:
                printf("Opção inválida!\n");
        }

    } while (opcao != 0);

    return 0;
}
