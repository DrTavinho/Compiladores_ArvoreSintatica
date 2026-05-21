#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <windows.h>
#include <conio.h>

// -------------------------------------------------------
// TIPOS DE NÓS DA ÁRVORE
// -------------------------------------------------------
typedef enum {
    NODE_OP,      // operadores +, -, *, /
    NODE_ID,      // identificadores
    NODE_INT      // literais inteiros
} NodeType;

// -------------------------------------------------------
// ESTRUTURA DO NÓ DA ÁRVORE
// -------------------------------------------------------
typedef struct TreeNode {
    NodeType type;        // tipo do nó
    char op;              // operador (+, -, *, /) se for NODE_OP
    int intValue;         // valor inteiro, se for NODE_INT
    char idName[99];      // nome do identificador, se for NODE_ID

    struct TreeNode *left, *right;   //ponteiro para filho esquerdo e direito
} TreeNode;

// -------------------------------------------------------
// FUNÇÕES DE CRIAÇÃO DOS NÓS
// -------------------------------------------------------

TreeNode* newNode(char operador, TreeNode* left, TreeNode* right) {
    TreeNode* p = (TreeNode*)malloc(sizeof(TreeNode));
    p->type = NODE_OP;
    p->op = operador;
    p->left = left;
    p->right = right;
    return p;
}

TreeNode* newIdLeaf(const char* id) {
    TreeNode* p = (TreeNode*)malloc(sizeof(TreeNode));
    p->type = NODE_ID;
    strcpy_s(p->idName, id);
    p->left = p->right = NULL;
    return p;
}

TreeNode* newIntLeaf(int valor) {
    TreeNode* p = (TreeNode*)malloc(sizeof(TreeNode));
    p->type = NODE_INT;
    p->intValue = valor;
    p->left = p->right = NULL;
    return p;
}

// -------------------------------------------------------
// IMPRESSÃO DA ÁRVORE (Modelo estilizado feito com ajuda de AI)
// -------------------------------------------------------

static void nodeToString(TreeNode* node, char* out, size_t outSize) {
    if (!node) {
        strncpy(out, "NULL", outSize - 1); out[outSize - 1] = '\0'; return;
    }
    if (node->type == NODE_OP) {
        snprintf(out, outSize, "%c", node->op);
    }
    else if (node->type == NODE_INT) {
        snprintf(out, outSize, "%d", node->intValue);
    }
    else { // NODE_ID
        snprintf(out, outSize, "%s", node->idName);
    }
}

static void printTreeRecursive(TreeNode* node, const char* prefix, int isLeft) {
    if (!node) return;

    char buf[128];
    nodeToString(node, buf, sizeof(buf));

    // print prefix + branch symbol + value
    if (isLeft == 1) {
        // filho "esquerdo" (ou filho antes do último)
        printf("%s├── %s\n", prefix, buf);
    }
    else if (isLeft == 0) {
        // filho "direito" (último filho)
        printf("%s└── %s\n", prefix, buf);
    }
    else {
        // caso particular (não usado aqui) -> imprimir sem marcador
        printf("%s%s\n", prefix, buf);
    }

    // preparar novo prefixo para os filhos
    char newPrefix[512];
    strcpy(newPrefix, prefix);
    if (isLeft == 1) {
        strcat(newPrefix, "│   ");
    }
    else if (isLeft == 0) {
        strcat(newPrefix, "    ");
    }
    else {
        // para o root (isLeft == -1), não adicionamos nada ao prefixo inicial
    }

    // em árvore binária, imprimimos left então right (se existirem)
    if (node->left || node->right) {
        if (node->left)
            printTreeRecursive(node->left, newPrefix, 1);
        if (node->right)
            printTreeRecursive(node->right, newPrefix, 0);
    }
}

// wrapper para imprimir a árvore com raiz sem marcador
void printTreeStyled(TreeNode* root) {
    if (!root) return;
    // imprimir raiz (sem prefixo)
    char buf[128];
    nodeToString(root, buf, sizeof(buf));
    printf("%s\n", buf);

    // imprimir filhos da raiz
    if (root->left)
        printTreeRecursive(root->left, "", 1);
    if (root->right)
        printTreeRecursive(root->right, "", 0);
}

// -------------------------------------------------------
// PARSER RECURSIVO 
// -------------------------------------------------------
TreeNode* parseExpr();
TreeNode* parseTerm();
TreeNode* parseFactor();

char input[999];
int pos = 0;

// Pula espaços
void skipSpaces() {
    while (input[pos] == ' ' || input[pos] == '\t' || input[pos] == '\r' || input[pos] == '\n') pos++;
}

// Lê número
int readNumber() {
    int value = 0;
    while (isdigit(input[pos])) {
        value = value * 10 + (input[pos] - '0');
        pos++;
    }
    return value;
}

// Lê identificador
void readIdentifier(char* buffer) {
    int i = 0;
    while (isalpha(input[pos])) {
        buffer[i++] = input[pos++];
    }
    buffer[i] = '\0';
}

// Factor -> INT | ID | '(' Expr ')'
TreeNode* parseFactor() {
    skipSpaces();

    // número
    if (isdigit(input[pos])) {
        int n = readNumber();
        return newIntLeaf(n);
    }

    // identificador
    if (isalpha(input[pos])) {
        char id[32];
        readIdentifier(id);
        return newIdLeaf(id);
    }

    // '(' Expr ')'
    if (input[pos] == '(') {
        pos++;
        TreeNode* e = parseExpr();
        skipSpaces();
        if (input[pos] == ')')
            pos++;
        return e;
    }

    return NULL;
}

// Term -> Factor {(*|/) Factor}
TreeNode* parseTerm() {
    TreeNode* left = parseFactor();
    skipSpaces();

    while (input[pos] == '*' || input[pos] == '/') {
        char op = input[pos++];
        TreeNode* right = parseFactor();
        left = newNode(op, left, right);
        skipSpaces();
    }

    return left;
}

// Expr -> Term {(+|-) Term}
TreeNode* parseExpr() {
    TreeNode* left = parseTerm();
    skipSpaces();

    while (input[pos] == '+' || input[pos] == '-') {
        char op = input[pos++];
        TreeNode* right = parseTerm();
        left = newNode(op, left, right);
        skipSpaces();
    }

    return left;
}

// --------------------------------------------
// MAIN
// --------------------------------------------

int main() {

    SetConsoleOutputCP(CP_UTF8);

    while (true) {
        system("cls");

        printf("Digite uma expressão aritmética:  (Ex: 67 + c * a)\n> ");
        fgets(input, 999, stdin);

        pos = 0;
        TreeNode* root = parseExpr();

        printf("\nÁrvore Sintática:\n\n");
        printTreeStyled(root);

        printf("\nAperte qualquer tecla para continuar...\n");
        _getch(); // pausa execução
    }
    
    return 0;
}
