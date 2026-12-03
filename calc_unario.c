
#include <stdio.h>    
#include <stdlib.h>   
#include <math.h>   

typedef struct No {                          
    double valor;                         
    char op;                                
    struct No *prox;                       
} No;

typedef struct Pilha {                    
    No *topo;                          
} Pilha;

void empilha(Pilha *p, double valor, char op) {
    No *novo = malloc(sizeof(No));           
    novo->valor = valor;                    
    novo->op = op;                          
    novo->prox = p->topo;                   
    p->topo = novo;                         
}

No desempilha(Pilha *p) {                    
    No *rem = p->topo;                       
    No copia = *rem;                        
    p->topo = rem->prox;                    
    return copia;                            
}

int prec(char op) {                         
    if (op == '+' || op == '-') return 1;   
    if (op == '*' || op == '/') return 2;   
    if (op == 'u') return 3;                
    return 4;                              
}

void aplicar(Pilha *nums, Pilha *ops) {   
    char op = desempilha(ops).op;           
    double b = desempilha(nums).valor;      
    if (op == 'u') {                      
        empilha(nums, -b, 0);               
        return;                            
    }
    double a = desempilha(nums).valor;     
    if (op == '+') empilha(nums, a + b, 0); 
    if (op == '-') empilha(nums, a - b, 0);  
    if (op == '*') empilha(nums, a * b, 0);
    if (op == '/') empilha(nums, a / b, 0);
    if (op == '^') empilha(nums, pow(a, b), 0); 
}

double avaliar(char *s) {
    Pilha nums = {NULL}, ops = {NULL};       
    int esperaNum = 1;                       

    for (int i = 0; s[i] != '\0'; i++) {     
        char c = s[i];                  

        if (c == ' ' || c == '\n') continue;

        //LER NUMERO:
        if ((c >= '0' && c <= '9') || c == '.') {   
            char *fim;                     
            double val = strtod(s + i, &fim);
            empilha(&nums, val, 0); 
            i = fim - s - 1;               
            esperaNum = 0;                   
        }
        //INICIO DE UM GRUPO:
        else if (c == '(') {                
            empilha(&ops, 0, '(');          
        }
        //FIM DO GRUPO
        else if (c == ')') {               
            while (ops.topo->op != '(')      
                aplicar(&nums, &ops);
            desempilha(&ops);               
            esperaNum = 0;                
        }
        //UNARIO
        else if (c == '-' && esperaNum) {   
            empilha(&ops, 0, 'u');          
        }
        //DEMAIS OPERAÇOES E PRECEDENCIA
        else {                               
            while (ops.topo != NULL && ops.topo->op != '(' &&
                   (prec(ops.topo->op) > prec(c) ||                     
                   (prec(ops.topo->op) == prec(c) && c != '^')))        
                aplicar(&nums, &ops);
            empilha(&ops, 0, c);            
            esperaNum = 1;                  
        }
    }

    while (ops.topo != NULL)                
        aplicar(&nums, &ops);

    return desempilha(&nums).valor;         
}

int main() {
    char linha[256];                        
    printf("Digite uma expressao (linha vazia encerra):\n"); 

    while (1) {                            
        printf("> ");                      
        if (fgets(linha, sizeof(linha), stdin) == NULL) break;   
        if (linha[0] == '\n') break;       
        printf("= %.6g\n", avaliar(linha)); 
    }
    return 0;                               
}