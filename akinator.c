#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAXQ 15 /* nombre maximal de questions (niveaux de l'arbre) */

/* ---------- Arbre binaire ---------- */
/* Un noeud = une question + fils gauche (non) + fils droit (oui) */
typedef struct Noeud
{
    char question[100];
    struct Noeud *gauche;
    struct Noeud *droite; 
} Noeud;


typedef struct Element
{
    char val;
    struct Element *suivant;
} Element;

typedef struct
{
    Element *tete, *queue;
} File;

char questions[MAXQ][100];
int nbQ = 0;


void enfiler(File *f, char v)
{
    Element *e = malloc(sizeof(Element));
    if (e == NULL)
        exit(1);
    e->val = v;
    e->suivant = NULL;
    if (f->queue == NULL)
        f->tete = e;
    else
        f->queue->suivant = e;
    f->queue = e;
}


char defiler(File *f)
{
    Element *e = f->tete;
    char v;
    if (e == NULL)
        return '\0';
    v = e->val;
    f->tete = e->suivant;
    if (f->tete == NULL)
        f->queue = NULL;
    free(e);
    return v;
}


int lireQuestions(void)
{
    FILE *f = fopen("questions.txt", "r");
    if (f == NULL)
        return 0;
    while (nbQ < MAXQ && fscanf(f, " %99[^\n]", questions[nbQ]) == 1)
        nbQ++;
    fclose(f);
    return nbQ > 0;
}


Noeud *creerArbre(int niveau)
{
    Noeud *n;
    if (niveau == nbQ)
        return NULL;
    n = malloc(sizeof(Noeud));
    if (n == NULL)
        exit(1);
    strcpy(n->question, questions[niveau]); 
    n->gauche = creerArbre(niveau + 1);
    n->droite = creerArbre(niveau + 1);
    return n;
}


int jouer(Noeud *p, File *f)
{
    char r;
    while (p != NULL)
    {
        printf("%s (1 = oui, 0 = non) : ", p->question);
        if (scanf(" %c", &r) != 1)
            return 0;
        if (r != '0' && r != '1')
            continue; 
        enfiler(f, r);
        p = (r == '1') ? p->droite : p->gauche;
    }
    return 1;
}


void chercher(File *f)
{
    char code[MAXQ + 1], ligne[MAXQ + 1], nom[50], c;
    int i = 0, trouve = 0;
    FILE *fic;

    while ((c = defiler(f)) != '\0')
        code[i++] = c;
    code[i] = '\0';

    fic = fopen("mots.txt", "r");
    if (fic == NULL)
    {
        printf("Impossible d'ouvrir mots.txt\n");
        return;
    }
    while (fscanf(fic, "%15s %49[^\n]", ligne, nom) == 2)
    {
        if (strcmp(code, ligne) == 0)
        {
            printf("Le mot est : %s\n", nom);
            trouve = 1;
        }
    }
    if (!trouve)
        printf("Aucun mot ne correspond au code %s\n", code);
    fclose(fic);
}


void liberer(Noeud *n)
{
    if (n == NULL)
        return;
    liberer(n->gauche);
    liberer(n->droite);
    free(n);
}

int main(void)
{
    File f = {NULL, NULL};
    Noeud *racine;

    if (!lireQuestions())
    {
        printf("Impossible de lire questions.txt\n");
        return 1;
    }
    racine = creerArbre(0);
    if (jouer(racine, &f))
        chercher(&f);
    liberer(racine);
    return 0;
}
