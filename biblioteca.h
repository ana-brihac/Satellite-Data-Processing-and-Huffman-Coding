/*BRIHAC Ana-Cristina - 312CC*/
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#define LINIEMAX 256
#define SATELITMAX 16
#define SIZEMAX 100
#define SIZE_BINAR 100
// definim structurile in asa fel sa fie folosite si pentru minHeap
typedef struct m_node {
    char *nume;
    int frecventa;
    int nr_copii;
    struct m_node **copii;
} MNode, *MTree;

typedef struct node {
	char *nume;
	int frecventa;
	struct node *lt, *rt;
	struct node *arbore;
} TreeNode, *TTree;

typedef struct {
	long int maxHeapSize;
	long int size;
	TTree *elem;
} PrQueue, *APrQueue;
// definit functiile
void PQInit(APrQueue q, int maxSize);
void SiftUp(APrQueue q, int k);
void Insert(APrQueue q, TTree x);
void SiftDown(APrQueue q, int k, int N);
TTree ExtractMin(APrQueue q);
void Enqueue(APrQueue q, TTree nod);
TTree Dequeue(APrQueue q);
void ParcurgeNivel(TTree root, FILE* f_output);
void Descrifrare(char **cod, int numar_codificari, TTree root, FILE *f_output);
void Codificare(char **vector_nume, int numar_nume, TTree root, FILE *f_output);
void Identificare(char **vector_nume, int numar_nume, TTree root, FILE *f_output);

void freeTree(TTree root); 


