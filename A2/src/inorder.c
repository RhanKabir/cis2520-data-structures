#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

typedef struct Node{
    char variable[8];
    struct Node *left;
    struct Node *right;
}Node;

Node* new_node(const char *t){
    Node *n = malloc(sizeof(Node));
    strcpy(n->variable, t);
    n->left = NULL;
    n->right = NULL;
    return n;
}

#define MAX 256

Node* nodeStack[MAX];
int nodeTop = -1;

char opStack[MAX];
int opTop = -1;

void pushNode(Node *n){
    nodeStack[++nodeTop] = n;
}

Node* popNode(){
    return nodeStack[nodeTop--];
}

void pushOp(char c){
    opStack[++opTop] = c;
}

char popOp(){
    return opStack[opTop--];
}

void inorder(Node *r){
    if (!r) return;
    if(r == NULL){
        return;
    }
    if(r->left != NULL || r->right != NULL){
        printf("(");
    }
    inorder(r->left);
    printf("%s", r->variable);
    inorder(r->right);
    if(r->left != NULL || r->right != NULL){
        printf(")");
    }
}

int main(int argc, char **argv) {
    if (argc < 2) return 0;
    const char *s = argv[1];
    int i = 0;
    int balance = 0;

    while(s[i]){
        char c = s[i];

        if (!(isdigit(c) || c == 'x' || c == '(' || c == ')' ||
        c == '+' || c == '-' || c == '*' || c == '/')) {
            fprintf(stderr, "Error: syntax error.\n");
            return 1;
        }

        if(c == '('){
            balance++;
            i++;
        }
        else if(c == 'x'){
            char tok[8];
            tok[0] = s[i];
            tok[1] = s[i + 1];
            tok[2] = '\0';
            pushNode(new_node(tok));
            i += 2; 
        }
        else if(isdigit(c)){
            char tok[8];
            tok[0] = s[i];
            tok[1] = s[i + 1];
            tok[2] = s[i + 2];
            tok[3] = s[i + 3];
            i += 4;
            pushNode(new_node(tok));
        }
        else if(c == '+' || c == '-' || c == '*' || c == '/') {
            pushOp(c);
            i++;
        }
        else if(c == ')'){
            balance--;
            if (balance < 0) {
                fprintf(stderr, "Error: syntax error.\n");
                return 1;
            }
            char op = popOp();
            Node *right = popNode();
            Node *left = popNode();
            char tok[2] = {op, '\0'};
            Node *p = new_node(tok);
            p->left = left;
            p->right = right;
            pushNode(p);
            i++;
        } 
    }

    if (balance != 0) {
        fprintf(stderr, "Error: syntax error.\n");
        return 1;
    }

    Node *root = popNode();
    inorder(root);
    printf("\n");
}

