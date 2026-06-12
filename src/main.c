#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

struct TreeNode {
    int val;
    struct TreeNode* left;
    struct TreeNode* right;
};

typedef struct {
    int *vet;
    int tamanho;
    int indice;
} BSTIterator;

struct TreeNode* Inserir(struct TreeNode* root, int val) {
    if(root==NULL) {
        struct TreeNode *aux = (struct TreeNode*)malloc(sizeof(struct TreeNode));
        aux->val = val;
        aux->left = NULL;
        aux->right = NULL;
        return aux;
    } else {
        if(val < root->val) {
            root->left = Inserir(root->left, val);
        } else {
            root->right = Inserir(root->right, val);
        }
        return root;
    }
}

int QtdNos(struct TreeNode* root) {
    if(root  == NULL) {
        return 0;
    } else {
        return 1 + QtdNos(root->left) + QtdNos(root->right);
    }
}

void Inorder(struct TreeNode* root, int vet[], int* i) {
   if(root!=NULL) {
    Inorder(root->left, vet, i);
    vet[*i] = root->val;
    (*i)++;
    Inorder(root->right, vet, i);
   }
}

BSTIterator* bSTIteratorCreate(struct TreeNode* root) {
    BSTIterator *obj = malloc(sizeof(BSTIterator));
    obj->tamanho = QtdNos(root);
    obj->vet = malloc(sizeof(int) * obj->tamanho);
    obj->indice = 0;
    int i = 0;
    Inorder(root, obj->vet, &i);
    return obj;
}

int bSTIteratorNext(BSTIterator* obj) {
    return obj->vet[obj->indice++];
}

bool bSTIteratorHasNext(BSTIterator* obj) {
    return (obj->indice < obj->tamanho);
}

void bSTIteratorFree(BSTIterator* obj) {
    free(obj->vet);
    free(obj);
}

int main() {
    
    struct TreeNode *root = NULL;

    root = Inserir(root, 7);
    root = Inserir(root, 3);
    root = Inserir(root, 15);
    root = Inserir(root, 9);
    root = Inserir(root, 20);

    BSTIterator *iterador = bSTIteratorCreate(root);

    printf("Elementos em ordem: ");

    while(bSTIteratorHasNext(iterador)) {
        printf("%d ", bSTIteratorNext(iterador));
    }

    printf("\n");

    bSTIteratorFree(iterador);

    return 0;
}

    

