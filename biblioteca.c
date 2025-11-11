/*BRIHAC Ana-Cristina - 312CC*/
#include "biblioteca.h"

// initializare coada
void PQInit(APrQueue q, int maxSize) 
{
	q->maxHeapSize = maxSize;
	q->size = 0;
	q->elem = (TTree *)malloc((q->maxHeapSize) * sizeof(TreeNode)); 
}
// modifica q prin efect lateral
void SiftUp(APrQueue q, int k) 
{
    TTree temp;
	// i / 2 = Parent(i)
	// comparam elementul curent cu parintele lui
	// facem asta pana ajungem la radacina
    while (k > 1) {
		// verificam daca sunt aranjate bine
		// mai intai comparam frecventa si dupa ,daca aceasta e egeala, comparam alfabetic 
        if (q->elem[k]->frecventa > q->elem[k/2]->frecventa) {
			break;
		} else if (q->elem[k]->frecventa == q->elem[k/2]->frecventa) {
			// luam primul element din fiecare nume si comparam valoarea ASCII 
			if (strcmp(q->elem[k]->nume, q->elem[k/2]->nume) > 0) {
				break;
			}
		}
        // daca ordinea e corecta, ok ramane 0
		// facem swap intre elementul curent cu cel mai mic
		
		temp = q->elem[k];
		q->elem[k] = q->elem[k/2];
		q->elem[k/2] = temp;
	
		// urmatorul element va fi parintele curent 
        k /= 2;
    }
}
// inseram in coada nodul definit in main
void Insert(APrQueue q, TTree x) 
{
	if (q->size == q->maxHeapSize) {
		return;
	}

	q->size ++;
	q->elem[q->size] = x;
	SiftUp(q, q->size);
}
// modifica q prin efect lateral
void SiftDown(APrQueue q, int k, int N) 
{
	int j; 
	TTree t;

	while (2 * k <= N) {
		j = 2 * k;
		// fiu stanga al elementului de pe pozitia k
		// verificam daca am left-ul mai mic decat size ul stivei
		// left = LeftChild(i) = 2 * k
		if ((j < N) && (q->elem[j]->frecventa > q->elem[j+1]->frecventa)) {
			j++;
		}
		// daca prioritatiile sunt egale ordonam dupa nume
		if ((j < N) && q->elem[j]->frecventa == q->elem[j+1]->frecventa) {
			if (strcmp(q->elem[j]->nume, q->elem[j+1]->nume) > 0) {
				j ++;
			}
		}
		// fiu dreapta daca este mai mare
		if ((q->elem[k]->frecventa < q->elem[j]->frecventa)) {
			break; // daca ordine corecta break
		} else if (q->elem[j]->frecventa == q->elem[k]->frecventa) {
			if (strcmp(q->elem[k]->nume, q->elem[j]->nume) < 0) {
				break; // daca ordine corecta break
			}
		}

		// facem swap intre elementul curent si cel mai mic
		t = q->elem[k]; 
		q->elem[k] = q->elem[j];
		q->elem[j] = t; 
		k = j;
	}
}
// modifica q prin efect lateral si intoarce elementul minim
TTree ExtractMin(APrQueue q) 
{
	TTree rezultat = q->elem[1];
    q->elem[1] = q->elem[q->size];
    q->size --;
    SiftDown(q, 1, q->size);
    return rezultat;
}
// aceasta este functia Insert fara SiftUp, pentru ca acesta nu ne ajuta pentru printare
void Enqueue(APrQueue q, TTree x) 
{
    q->elem[q->size] = x;
	q->size ++;
}
// aceasta seamana cu ExtractMin, dar noi extragem primul element
// dupa aceea rearanjam elementele, punandu-le cu un element in spate
TTree Dequeue(APrQueue q) 
{
	if (q->size == 0) {
		return NULL;
	}

    TTree rezultat = q->elem[0];

    for (int i = 1; i < q->size; i++) {
        q->elem[i - 1] = q->elem[i];
    }

    q->size --;

    return rezultat;
}
// adaugam in fisierul de output pargurgand nivel cu nivel
// adaugam in fisierul de output pargurgand nivel cu nivel
void ParcurgeNivel(TTree root, FILE* f_output) 
{
	// verificam daca root este null
    if (!root) {
		return;
	}
	
	long int level_dim;
	// initiem o coada q
    APrQueue q = (APrQueue)malloc(sizeof(PrQueue));
    PQInit(q, SIZEMAX);
	// adaugam root in coada
    Enqueue(q, root);
	// parcurgem q pana cand nu mai exista elemente in coada
    while (q->size > 0) {
		
		// calculam dimensiunea nivelului
        level_dim = q->size;
		// parcurgem elementele nivelului respectiv
		// le printim in fisierul de ouput
        for (int i = 0; i < level_dim; i++) {
			// in temp punem primul element curent din q
            TTree t = Dequeue(q);
			// printam in fisier frecventa si numele in ordinea ceruta
			fprintf(f_output, "%d-%s", t->frecventa, t->nume);
			// verificam daca e nevoie sa punem space sau nu
			if (i < level_dim - 1) {
				fprintf(f_output, " ");
			}
			// daca exista left, il adaugam in coada
			if (t->lt) {
				Enqueue(q, t->lt);
			}
			// daca exista rigth, il adaugam in coada
			if (t->rt) {
				Enqueue(q, t->rt);
			}
		}
		// la finalul fiecarui nivel punem new line
        fprintf(f_output, "\n");
    }
	// elibeream memoria cozii
	free(q->elem);
    free(q);
}

// functie pentru task2

void Descrifrare(char **cod, int numar_codificari, TTree root, FILE *f_output)
{
	TTree temp; // creem o copie a root ului nostru
	int ok = 0;
	for (int i = 0; i < numar_codificari; i ++) {
		// reinitializam cu t la fiecare codificare
		temp = root;
		ok = 0;
		// trecem prin fiecare element al codificarii
		for (int j = 0; j < strlen(cod[i]); j ++) {
			// daca este 1, atunci o luam la dreapta
			if (cod[i][j] == '1') {  // dreapta 
				// verificam daca avem unde sa mergem la dreapta
				// daca da, atunci temp devine vecinu din dreapta
				if (temp->rt) {
					temp = temp->rt;
				}
				// verificam iar daca exista vecinul din dreapta
				// daca nu, inseamna ca este o frunza
				if (!temp->rt){
					// daca este frunza, trebuie sa afisam numele
					if (ok) {
						fprintf(f_output, " ");
					} else {
						ok = 1;
					}
					fprintf(f_output, "%s", temp->nume);
					// reinitializam, trecem din nou la root
					temp = root;
				}
			// aceleasi lucruri le facem si pentru stanga
			} else if (cod[i][j] == '0') { // stanga
				if (temp->lt) {
					temp = temp->lt;
				} 

				if (!temp->lt) {
					// punem space
					if (ok) {
						fprintf(f_output, " ");
					} else {
						ok = 1;
					}

					fprintf(f_output, "%s", temp->nume);
					temp = root;
				}
			}	
		}
		// la final de codificare punem new line
		if (i != numar_codificari - 1) {
			fprintf(f_output, "\n");
		}
	}
}
// functie pentru task3
// functia pentru a verifica dacă un subarbore conține satelitul
int verificare_satelit(TTree node, char *nume) {
	// daca am ajuns la frunza returnam 0
    if (!node) {
		return 0;
	}
    // daca nu avem dreapta si stanga am ajuns la frunza
	// verificam daca frunza este sau nu ce cautam
    if (!node->lt && !node->rt) {
        if (!strcmp(node->nume, nume)) {
            return 1; // am găsit satelitul
        } else {
            return 0; // nu este ce căutăm
        }
    }
	// daca exista stanga si dreapta vedem daca mergem pe dreapta sau stanga
	// verificam pe ce parte exista satelitul
    int stanga = verificare_satelit(node->lt, nume);
    int dreapta = verificare_satelit(node->rt, nume);
	// prin acest return verificam daca este se gaseste in cel putin una din parti satelitul
    return stanga || dreapta;
}

void Codificare(char **vector_nume, int numar_nume, TTree root, FILE *f_output) 
{
	TTree temp = root;
	int binar[SIZE_BINAR];
	int index = 0;
    for (int i = 0; i < numar_nume; i++) {
        temp = root;
		// cautam prin arbore
        while (temp) {
            // verificăm dacă am ajuns la frunza
			// daca da, verificam daca este frunza cautata
			// daca este, incheiem cautarea, dand break
            if (!temp->lt && !temp->rt) {
                if (!strcmp(temp->nume, vector_nume[i])) {
                    break;
                }
            }
            
            // verificăm subarborele stâng
            if (temp->lt && verificare_satelit(temp->lt, vector_nume[i])) {
                binar[index] = 0;
				index ++;
                temp = temp->lt;
                continue;
            }
            
            // verificăm subarborele drept
            if (temp->rt && verificare_satelit(temp->rt, vector_nume[i])) {
                binar[index] = 1;
				index ++;
                temp = temp->rt;
                continue;
            }
        }
    }
	// afisam codificarea in fisierul de output
	for (int j = 0; j < index; j++) {
        fprintf(f_output, "%d", binar[j]);
    }
}

// functia task 4

void Identificare(char **vector_nume, int numar_nume, TTree root, FILE *f_output) 
{
	TTree temp; // creem o copie a root ului nostru
	int ok = 1;
	// in index vom pune ultimul nume care se potriveste
	char *index;
	index = NULL;
	temp = root;
	// cat timp temp nu este null
	while (temp) {
		ok = 1;
		// verificam daca numele este null sau nu
		if (temp->nume) {
			// verificam daca primul nume de satelit este in numele curent
			// daca da, verificam daca si celelalte nume apartin
			// daca toate apartin, index devine acel nume
			// daca nu, ok devine 0
			if (strstr(temp->nume, vector_nume[0])) {
				for (int i = 1; i < numar_nume; i ++) {
					if (!strstr(temp->nume, vector_nume[i])) {
						ok = 0;
					}
				}
				if (ok == 1) {
					if (index) {
                        free(index);  
                    }
					index = strdup(temp->nume);
				}
			} 
			// cautam daca in right sau left se gaseste primul element
			// si o luam in directia aia
			if (temp->rt) {
				if (strstr(temp->rt->nume, vector_nume[0])) {
					temp = temp->rt;
					continue;
				} 
			}

			if (temp->lt) {
				if (strstr(temp->lt->nume, vector_nume[0])) {
					temp = temp->lt;
					continue;
				} 
			}

			break; // ce cautam nu exista de fapt in arborele nostru
		}
	}
	// la final printam ultimul index setat
	fprintf(f_output, "%s\n", index);
	free(index);
}

// elibeream memoria pe care am alocat-o
void freeTree(TTree root) 
{
	if (!root) {
		return;
	}
    freeTree(root->lt);
    freeTree(root->rt);
    free(root->nume);
    free(root);
}