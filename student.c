#include<stdio.h>
#include<stdlib.h>
#include<string.h>

#define FICHIER "student.txt"
#define CONFIG_FILE "config.dat"

typedef struct {
    int id;
    char nom[50];
    char prenom[50];
    float note;
}Etudiant;


//protoypes des fonctions
void menu(void);
int getNextId(void);
void saveLastId(int id);
void exporterEnTexte(void);
void ajouterEtudiants(void);


int main (){
    int choix;

    do{
        menu();
        printf("Entrez votre choix: ");
        scanf("%d", &choix);

        switch(choix){
            case 0:
                printf("aurevoir !\n");
            break;

            case 1:
                ajouterEtudiants();
            break;
            case 7: 
                exporterEnTexte(); 
            break;
            default:
                printf("choix invalide !\n");
        }
    }while(choix != 0);

    return 0;
}

void menu() {
    printf("\n=== SYSTEME DE GESTION DES ETUDIANTS ===\n");
    printf("1. Ajouter un etudiant\n");
    printf("2. Afficher tous les etudiants\n");
    printf("3. Rechercher un etudiant\n");
    printf("4. Modifier un etudiant\n");
    printf("5. Supprimer un etudiant\n");
    printf("6. Vider le fichier\n");
    printf("7. Exporter en fichier texte\n");
    printf("0. Quitter\n");
    printf("=======================================\n");
}

int getNextId(){
    FILE *config = fopen(CONFIG_FILE,"rb");
    int lastId = 0;

    if(config != NULL){
        fread(&lastId,sizeof(int),1,config);
        fclose(config);
    }

    FILE *f = fopen(FICHIER,"rb");
    if(f != NULL){
        Etudiant e;
        int maxId = 0;
        while(fread(&e,sizeof(Etudiant),1,f)){
            if(e.id > maxId) {
                maxId = e.id;
            }
        }

        if(maxId > lastId){
            lastId = maxId;

            config = fopen(CONFIG_FILE,"wb");
            if(config != NULL){
                fwrite(&lastId,sizeof(int),1,config);
                fclose(config);
            }
        }
    }

    return lastId + 1;
}

void saveLastId(int id) {
    FILE *config = fopen(CONFIG_FILE, "wb");
    if (config != NULL) {
        fwrite(&id, sizeof(int), 1, config);
        fclose(config);
    }
}

void ajouterEtudiants(){
    FILE *f = fopen(FICHIER, "ab");
    if(f == NULL){
        printf("Erreur d'ouverture du fichier !\n");
        return;
    }

    Etudiant e;

    printf("\n--- Ajouter un etudiant ---\n");
    e.id = getNextId();
    printf("Nom: ");
    scanf("%s", e.nom);
    printf("Prenom: ");
    scanf("%s", e.prenom);
    printf("Note: ");
    scanf("%f", &e.note);

    fwrite(&e, sizeof(Etudiant), 1, f);
    fclose(f);
    printf("Etudiant ajouter avec succes !\n");

}

void exporterEnTexte() {
    FILE *fichier = fopen(FICHIER, "rb");
    if (fichier == NULL) {
        printf("Aucun etudiant a exporter !\n");
        return;
    }
    
    FILE *texte = fopen("etudiants.txt", "w");
    if (texte == NULL) {
        printf("Erreur creation fichier texte !\n");
        fclose(fichier);
        return;
    }
    
    Etudiant e;
    int count = 0;
    
    // En-tête du fichier texte
    fprintf(texte, "========================================\n");
    fprintf(texte, "    LISTE DES ETUDIANTS\n");
    fprintf(texte, "========================================\n");
    fprintf(texte, "%-5s | %-20s | %-20s | %-10s\n", "ID", "NOM", "PRENOM", "NOTE");
    fprintf(texte, "----------------------------------------\n");
    
    while (fread(&e, sizeof(Etudiant), 1, fichier)) {
        fprintf(texte, "%-5d | %-20s | %-20s | %-10.2f\n", 
                e.id, e.nom, e.prenom, e.note);
        count++;
    }
    
    fprintf(texte, "========================================\n");
    fprintf(texte, "Total: %d etudiant(s)\n", count);
    
    fclose(fichier);
    fclose(texte);
    
    printf("Export termine ! Fichier 'etudiants.txt' cree.\n");
}