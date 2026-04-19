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

double getVarValue(char *name, const char *vars);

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

double calculate(Node *r, const char *vars){
    double leftVal;
    double rightVal;

    if(strcmp(r->variable, "/") == 0){
        leftVal = calculate(r->left, vars);
        rightVal = calculate(r->right, vars);
        if(rightVal == 0){
            printf("Error: cannot divide by 0");
            return 0.0;
        }
        return leftVal / rightVal;
    }
    if(strcmp(r->variable, "*") == 0){
        leftVal = calculate(r->left, vars);
        rightVal = calculate(r->right, vars);
        return leftVal * rightVal;
    }
    if(strcmp(r->variable, "+") == 0){
        leftVal = calculate(r->left, vars);
        rightVal = calculate(r->right, vars);
        return leftVal + rightVal;
    }
    if(strcmp(r->variable, "-") == 0){
        leftVal = calculate(r->left, vars);
        rightVal = calculate(r->right, vars);
        return leftVal - rightVal;
    }

    if (r->variable[0] == 'x') {
        return getVarValue(r->variable, vars);
    }

    char *end;
    double val = strtod(r->variable, &end);
    return val;

}

double getVarValue(char *name, const char *vars){
    int i = 0;
    
    while(vars[i] != '\0'){
        if(vars[i] == 'x' && vars[i + 1] == name[1]){
            break;
        }
        i++;
    }

    i += 3;

    char tok[8];
    tok[0] = vars[i];
    tok[1] = vars[i + 1];
    tok[2] = vars[i + 2];
    tok[3] = vars[i + 3];
    tok[4] = '\0';

    char *end;
    double value = strtod(tok, &end);

    return value;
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
    double answer = calculate(root, argv[2]);
    printf("%f\n", answer);
}
