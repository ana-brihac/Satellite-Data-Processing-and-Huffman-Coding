/*BRIHAC Ana-Cristina - 312CC*/
#include "biblioteca.h"

int main(int argc, char **argv)
{
	// deschidem fisierele de input si output
	FILE *f_input = fopen(argv[2], "r");
	FILE *f_output = fopen(argv[3], "w");
	// alocam memorie pentru stiva noastra cu prioritati minHeap
	APrQueue q = (APrQueue)malloc(sizeof(PrQueue));

	int numar_sateliti, numar = 0, ok = 0;
	char linie[LINIEMAX];
	int frecventa, index = 0;
	char nume_satelit[SATELITMAX];
	int index_biti = 0, index_string = 0;
	char **vector_binar;
	char **vector_nume;
	char *cerinta;
	// extragem din fisierul numarul satelitiilor
	// acesta este primul caracter din fisierul input
	// il transformam din sir in int, pentru ca fgets scoate sub forma de sir
	fgets(linie, sizeof(linie), f_input);
	numar_sateliti = atoi(linie);
	// initiem coada in care vom pune satelitii
	PQInit(q, numar_sateliti);
	// pargurgem fisierul pana citim tot 
	// in fisier ne-au mai ramas doar satelitii si frecventele
	while(fgets(linie, sizeof(linie), f_input)) {
		index ++;
		linie[strcspn(linie, "\n")] = '\0';
		// verificam daca linia este formata doar dintr-un element si este cifra
		// daca da, este un numar ar urmatoarelor elemente care urmeaza
		// setam ok cu 1
		if (index == numar_sateliti + 1) {
			numar = atoi(linie);
			ok = 1;
			vector_binar = (char **)malloc(sizeof(char *) * numar);
			vector_nume = (char **)malloc(sizeof(char *) * numar);
			continue;
		} 
		// verificam daca am ajuns la acest contor
		// daca da, punem in vectorul cu numere binare
		// sau in vectorul cu nume de sateliti
		if (ok) {
			if (isdigit(linie[0])) {
				vector_binar[index_biti] = strdup(linie);
				index_biti ++;
			} else {
				vector_nume[index_string] = strdup(linie);
				index_string ++;
			}
			continue;
		}
		// pe fiecare rand noi avem frecventa si numele
		// le separam prin sscanf
		sscanf(linie, "%d %s", &frecventa, nume_satelit);
		// alocam memorie pentru noul satelit
		TTree satelit = (TTree)malloc(sizeof(TreeNode));
		// setam informatiile fiecarui satelit
        satelit->frecventa = frecventa;
        satelit->nume = strdup(nume_satelit);
		satelit->lt = satelit->rt = NULL;
		// le adaugam prin functia Insert
        Insert(q, satelit);
	}
	// extragem 2 minimuri pe rand pentru a forma nodurile
	while (q->size > 1) {
		// ne folosim de functia ExtractMin
		TreeNode *min1 = ExtractMin(q);
		TreeNode *min2 = ExtractMin(q);
		// alocam memorie pentru noul nod
		TTree nou = (TTree)malloc(sizeof(TreeNode));
		// setam valorile noului nod
		// frecventa, va fi formata din suma frecventelor minimurilor
		// iar numele reprezinta numele minimurilor concatenate
		nou->frecventa = min1->frecventa + min2->frecventa;
		nou->nume = (char*)malloc(strlen(min1->nume) + strlen(min2->nume) + 1);
		strcpy(nou->nume, min1->nume);
		strcat(nou->nume, min2->nume);
		// copiii acestui nod devin minimurile
		nou->lt = min1;
		nou->rt = min2;
		// inseram nodul in arbore
		Insert(q, nou);
	}
	// definim radacina, care va fi minimul, fiind un heapMin
	TTree root = ExtractMin(q);

	if (root) {
		cerinta = argv[1];
		if (!strcmp(cerinta, "-c1")) {
			ParcurgeNivel(root, f_output); // task1
		} else if (!strcmp(cerinta, "-c2")) {
			Descrifrare(vector_binar, numar, root, f_output); // task2
		} else if (!strcmp(cerinta, "-c3")) {
			Codificare(vector_nume, numar, root, f_output); // task3
		} else if (!strcmp(cerinta, "-c4")) {
			Identificare(vector_nume, numar, root, f_output); // task4
		} else if (!strcmp(cerinta, "-c5")) {
			// task5
			
		}
	
		freeTree(root);
	}
	// eliberam memorie
	free(q->elem);
	free(q); 
	// veirificam daca exista numar
	if (numar) {
		for (int i = 0; i < numar; i ++) {
			if (!strcmp(cerinta, "-c2")) {
				if (vector_binar[i]) {
					free(vector_binar[i]);
				}
			}

			if (!strcmp(cerinta, "-c3") || !strcmp(cerinta, "-c4")) {
				if (vector_nume[i]) {
					free(vector_nume[i]);
				}	
			}	
		}
		
		if (vector_binar) {
			free(vector_binar);
		}

		if (vector_nume) {
			free(vector_nume);
		}
	}
	fclose(f_input);
	fclose(f_output);
	return 0;
}