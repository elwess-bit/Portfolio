#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct date
{
    int j, m, a;
};
typedef struct date date;
struct mouvement
{
    int quant_mvt;
    date date_mvt;
    char type_mvt;
    struct mouvement *apres;
};
typedef struct mouvement *mouvement;
struct produit
{
    int code_p;
    char lib_p[30];
    int quant_disp;
    float prix_u;
    int seuil;
    struct mouvement *liste_mvt;
    struct produit *suiv;
};
typedef struct produit *produit;

//
produit creation_stock(produit p)
{
    produit nouv;
    char choix;
    do
    {
        nouv = (produit)malloc(sizeof(struct produit));

        if (!nouv) {
            printf("Erreur d'allocation memoire !!!!\n");
        } else {
            printf("Code de produit : ");
            scanf("%d", &nouv->code_p);
            printf("Libelle : ");
            scanf("%s", nouv->lib_p);
            printf("Quantite disponible : ");
            scanf("%d", &nouv->quant_disp);
            printf("Prix unitaire : ");
            scanf("%f", &nouv->prix_u);
            printf("Seuil : ");
            scanf("%d", &nouv->seuil);

            nouv->liste_mvt = NULL;
            nouv->suiv = p;
            p = nouv;
        }

        printf("Ajouter un autre produit ? (o/n) : ");
        scanf(" %c", &choix);
    } while (choix == 'o' || choix == 'O');

    return p;
}

produit ajouter_en_tete(produit p) {
    produit nouv = (produit)malloc(sizeof(struct produit));

    if (!nouv) {
        printf("Erreur d'allocation memoire !!!!\n");
        return p;
    }

    printf("Code de produit : ");
    scanf("%d", &nouv->code_p);

    printf("Libelle : ");
    scanf("%s",nouv->lib_p);

    printf("Quantite disponible : ");
    scanf("%d", &nouv->quant_disp);

    printf("Prix unitaire : ");
    scanf("%f", &nouv->prix_u);

    printf("Seuil : ");
    scanf("%d", &nouv->seuil);

    nouv->liste_mvt = NULL;
    nouv->suiv = p;
    p = nouv;

    printf("Produit ajouté avec succès !\n");

    return p;
}

produit ajouter_en_queue(produit p) {
    produit nouv = (produit)malloc(sizeof(struct produit));

    if (!nouv) {
        printf("Erreur d'allocation memoire !!!!\n");
        return p;
    }

    printf("Code de produit : ");
    scanf("%d", &nouv->code_p);

    printf("Libelle : ");
    scanf("%s", nouv->lib_p);

    printf("Quantite disponible : ");
    scanf("%d", &nouv->quant_disp);

    printf("Prix unitaire : ");
    scanf("%f", &nouv->prix_u);

    printf("Seuil : ");
    scanf("%d", &nouv->seuil);

    nouv->liste_mvt = NULL;
    nouv->suiv = NULL;

    if (p == NULL) {
        p = nouv;
    } else {
        produit temp = p;
        while (temp->suiv != NULL) {
            temp = temp->suiv;
        }
        temp->suiv = nouv;
    }

    printf("Produit ajouté en queue avec succès !\n");

    return p;
}

produit suppression_tete(produit p) {
    if (p == NULL) {
        printf("La liste est déjà vide.\n");
        return NULL;
    }

    produit supp = p;
    p = p->suiv;
    free(supp);
    printf("Produit en tête supprimé avec succès !\n");

    return p;
}

produit suppression_queue(produit p) {
    if (p == NULL) {
        printf("La liste est déjà vide.\n");
        return NULL;
    }

    if (p->suiv == NULL) {
        free(p);
        printf("Produit en queue supprimé avec succès !\n");
        return NULL;
    }

    produit supp = p;
    while (supp->suiv && supp->suiv->suiv != NULL) {
        supp = supp->suiv;
    }

    free(supp->suiv);
    supp->suiv = NULL;

    printf("Produit en queue supprimé avec succès !\n");

    return p;
}

produit supp_prod(produit p)
{
    int code;
    if(p==NULL)
    {
        printf("La liste est vide\n");
        return NULL;
    }
    printf("Code du produit à supprimer : ");
    scanf("%d",&code);
    if(p->code_p==code)
    {
        produit q=p;
        p=p->suiv;
        free(q);
    }
    else
    {
        printf("produit avec code %d n'éxiste pas",code);
    }
    return p;
}

produit mod_lib(produit p,int code,char *nv_lib)
{
    if(p==NULL)
    {
        printf("La liste est vide\n");
        return NULL;
    }
    produit q=p;
    while(q !=NULL)
    {
        if(q->code_p==code)
        {
            strcpy(q->lib_p,nv_lib);
            printf("Libellé modifiée avec succès");
        }
        else
        {
            printf("produit avec code %d n'éxiste pas",code);
        }
    }
    return p;


}
produit mod_prix_unitaire(produit p,int code,float nv_prix)
{
    if(p==NULL)
    {
        printf("La liste est vide\n");
        return NULL;
    }
    produit q=p;
    while(q !=NULL)
    {
        if(q->code_p==code)
        {
            q->prix_u=nv_prix;
            printf("prix_unitaire modifiée avec succès");
        }
        else
        {
            printf("produit avec code %d n'éxiste pas",code);
        }
    }
    return p;
}

produit mod_seuil(produit p,int code,int nv_seuil)
{
    if(p==NULL)
    {
        printf("La liste est vide\n");
        return NULL;
    }
    produit q=p;
    while(q !=NULL)
    {
        if(q->code_p==code)
        {
            q->seuil=nv_seuil;
            printf("seuil modifiée avec succès");
        }
        else
        {
            printf("produit avec code %d n'éxiste pas",code);
        }
    }
    return p;
}

mouvement saisie_mvt(mouvement liste_mvt)
{
    mouvement nouv;
        nouv = (mouvement)malloc(sizeof(struct mouvement));

        if (!nouv) {
            printf("Erreur d'allocation memoire !!!!\n");
        }
        else
        {
            printf("Quantité de mouvement : ");
            scanf("%d", &nouv->quant_mvt);
            printf("Date : ");
            scanf("%d %d %d", &nouv->date_mvt.j,&nouv->date_mvt.m,&nouv->date_mvt.a);
            do
            {
                printf("Type de mouvement(E : entrée, S : sortie) : ");
                scanf("%c", &nouv->type_mvt);
            }while((nouv->type_mvt!='E' && nouv->type_mvt!='S')||(nouv->type_mvt!='e' && nouv->type_mvt!='s'));

            nouv->apres = liste_mvt;
            liste_mvt = nouv;
        }
    return liste_mvt;
}

produit ajouter_mouvement_produit(produit p, int code) {
    if (p == NULL) {
        printf("La liste des produits est vide.\n");
        return p;
    }

    produit temp = p;
    while (temp != NULL) {
        if (temp->code_p == code) {
            temp->liste_mvt = saisie_mvt(temp->liste_mvt);
            return p;
        }
        temp = temp->suiv;
    }

    printf("Produit avec code %d non trouvé.\n", code);
    return p;
}

void afficher_produits_et_mouvements(produit p)
{
    if (p == NULL)
    {
        printf("La liste des produits est vide.\n");
        return ;
    }

    produit temp = p;
    while (temp != NULL)
    {
        printf("========================================\n");
        printf("Code Produit       : %d\n", temp->code_p);
        printf("Libellé            : %s\n", temp->lib_p);
        printf("Quantité Disponible: %d\n", temp->quant_disp);
        printf("Prix Unitaire      : %.2f\n", temp->prix_u);
        printf("Seuil              : %d\n", temp->seuil);
        printf("----- Mouvements -----\n");

        mouvement mvt = temp->liste_mvt;
        if (mvt == NULL)
        {
            printf("Aucun mouvement pour ce produit.\n");
        }
        else
        {
            while (mvt != NULL)
            {
                printf("Quantité : %d | Date : %02d/%02d/%04d | Type : %c\n",mvt->quant_mvt, mvt->date_mvt.j, mvt->date_mvt.m, mvt->date_mvt.a, mvt->type_mvt);
                mvt = mvt->apres;
            }
        }

        temp = temp->suiv;
        printf("========================================\n");
    }
}

produit rechercher_produit_par_code(produit p, int code)
{
    if (p == NULL)
    {
        printf("La liste des produits est vide.\n");
        return NULL;
    }
    produit temp = p;
    while (temp != NULL)
    {
        if (temp->code_p == code)
        {
            printf("Produit trouvé avec succès !\n");
            printf("Code Produit       : %d\n", temp->code_p);
            printf("Libellé            : %s\n", temp->lib_p);
            printf("Quantité Disponible: %d\n", temp->quant_disp);
            printf("Prix Unitaire      : %.2f\n", temp->prix_u);
            printf("Seuil              : %d\n", temp->seuil);
            return temp;
        }
        temp = temp->suiv;
    }
    printf("Produit avec code %d non trouvé.\n", code);
    return NULL;
}

produit rechercher_produit_par_libelle(produit p, char* libelle)
{

    if (p == NULL)
    {
        printf("La liste des produits est vide.\n");
        return NULL;
    }
    produit temp = p;
    while (temp != NULL)
    {
        if (strcmp(temp->lib_p, libelle) == 0)
        {
            printf("Produit trouvé avec succès !\n");
            printf("Code Produit       : %d\n", temp->code_p);
            printf("Libellé            : %s\n", temp->lib_p);
            printf("Quantité Disponible: %d\n", temp->quant_disp);
            printf("Prix Unitaire      : %.2f\n", temp->prix_u);
            printf("Seuil              : %d\n", temp->seuil);
            return temp;
        }
        temp = temp->suiv;
    }
    printf("Produit avec libellé \"%s\" non trouvé.\n", libelle);
    return NULL;
}

void mettre_a_jour_quantites(produit p)
{

    if (p == NULL)
    {
        printf("La liste des produits est vide.\n");
        return;
    }


    produit temp = p;
    while (temp != NULL)
    {
        printf("Mise à jour pour le produit : %s (Code : %d)\n", temp->lib_p, temp->code_p);


        mouvement mvt = temp->liste_mvt;
        while (mvt != NULL)
        {

            if (mvt->type_mvt == 'E' || mvt->type_mvt == 'e')
            {
                temp->quant_disp += mvt->quant_mvt;
            }
            else if (mvt->type_mvt == 'S' || mvt->type_mvt == 's')
            {
                temp->quant_disp -= mvt->quant_mvt;
            }
            else
            {
                printf("Type de mouvement inconnu : %c\n", mvt->type_mvt);
            }


            mouvement temp_mvt = mvt;
            mvt = mvt->apres;
            free(temp_mvt);
        }


        temp->liste_mvt = NULL;
        printf("Nouvelle quantité disponible : %d\n", temp->quant_disp);


        temp = temp->suiv;
        printf("-------------------------------------------------\n");
    }

    printf("Mise à jour des quantités terminée.\n");
}
void generer_commande_produits(produit p, int seuil_minimal)
{

    if (p == NULL)
    {
        printf("La liste des produits est vide.\n");
        return;
    }

    int produit_trouve = 0;

    printf("Produits sous le seuil minimal (%d) :\n", seuil_minimal);
    printf("------------------------------------------------------------\n");


    produit temp = p;
    while (temp != NULL)
    {
        if (temp->quant_disp < seuil_minimal) {
            produit_trouve = 1;


            int quantite_a_commander = seuil_minimal - temp->quant_disp;


            printf("Code Produit       : %d\n", temp->code_p);
            printf("Libellé            : %s\n", temp->lib_p);
            printf("Quantité Disponible: %d\n", temp->quant_disp);
            printf("Seuil              : %d\n", temp->seuil);
            printf("Quantité à Commander: %d\n", quantite_a_commander);
            printf("------------------------------------------------------------\n");
        }
        temp = temp->suiv;
    }


    if (!produit_trouve)
    {
        printf("Aucun produit en dessous du seuil minimal.\n");
    }
}

int main()
{
    produit p = NULL;
    int choix, choixMAJ ,choixAJOUT ,choixSUPP ,choixMOD,choixcons;
    char nv_lib[30];
    int code;
    int nv_seuil;
    float nv_prix;

    do
    {
        printf("----Menu général----\n");
        printf("1/Création du stock\n");
        printf("2/Mise à jour de la liste des produits du stock\n");
        printf("3/Mouvements\n");
        printf("4/Consultation des produits\n");
        printf("5/Mise à jour du stock\n");
        printf("6/Générer commande de produits\n");
        printf("7/Quitter\n");
        printf("Donner votre choix SVP : \n\n");
        scanf("%d",&choix);
        switch(choix)
        {
        case 1:
            p=creation_stock(p);
            break;
        case 2:
            do
            {
                printf("----Menu MAJ----\n");
                printf("1/Ajouter un nouveau produit\n");
                printf("2/Supprimer un produit\n");
                printf("3/Modifier les données d’un produit\n");
                printf("4/Quitter\n");
                printf("Donner votre choix SVP : \n\n");
                scanf("%d",&choixMAJ);
                switch(choixMAJ)
                {
                case 1:
                    do
                    {
                        printf("----Menu Ajouter----\n");
                        printf("1/Ajout en tête\n");
                        printf("2/Ajout en queue\n");
                        printf("3/Quitter\n");
                        printf("Donner votre choix SVP : \n\n");
                        scanf("%d",&choixAJOUT);
                        switch(choixAJOUT)
                        {
                        case 1:
                            p=ajouter_en_tete(p);
                            break;
                        case 2:
                            p = ajouter_en_queue(p);
                            break;
                        default:
                            printf("choix invalide");
                            break;
                        }

                    }while(!(choixAJOUT>=3));
                case 2:
                    do
                    {
                        printf("----Menu Suppression----\n");
                        printf("1/Suppression en tête\n");
                        printf("2/Suppression en queue\n");
                        printf("3/Suppression d’un produit donné\n");
                        printf("4/Quitter\n");
                        printf("Donner votre choix SVP : \n\n");
                        scanf("%d",&choixSUPP);
                        switch(choixSUPP)
                        {
                        case 1:
                            p = suppression_tete(p);
                            break;

                        case 2:
                            p = suppression_queue(p);
                            break;
                        case 3:
                            p=supp_prod(p);
                            printf("suppression achevée avec succès");
                            break;
                        default:
                            printf("choix invalide");
                            break;
                        }
                    }while(!(choixSUPP>=4));
                case 3:
                    do
                    {
                        printf("----Menu Modification----\n");
                        printf("1/Libellé\n");
                        printf("2/Prix unitaire\n");
                        printf("3/le seuil\n");
                        printf("4/Quitter\n");
                        printf("Donner votre choix SVP : \n\n");
                        scanf("%d",&choixMOD);
                        switch(choixMOD)
                        {
                        case 1:
                            printf("code du produit à modifier : ");
                            scanf("%d",&code);
                            printf("nv_lib=");
                            scanf("%s",nv_lib);
                            p=mod_lib(p,code,nv_lib);
                            break;
                        case 2:
                            printf("code du produit à modifier : ");
                            scanf("%d",&code);
                            printf("nv_prix=");
                            scanf("%f",&nv_prix);
                            p=mod_prix_unitaire(p,code,nv_prix);
                            break;
                        case 3:
                            printf("code du produit à modifier : ");
                            scanf("%d",&code);
                            printf("nv_seuil=");
                            scanf("%d",&nv_seuil);
                            p=mod_seuil(p,code,nv_seuil);
                            break;
                        default:
                            printf("erreur");
                            break;
                        }

                    }while(!(choixMOD>=4));
                }

            }while(!(choixMAJ>=4));
        case 3:
            printf("code=");
            scanf("%d",&code);
            p=ajouter_mouvement_produit(p,code);
            printf("mouvement ajouté avec succès");
            break;

        case 4:
            do
            {
                printf("----Menu Consultation----\n");
                printf("1/Liste des produits avec ses mouvements\n");
                printf("2/Rechercher un produit par code\n");
                printf("3/Rechercher un produit par libellé\n");
                printf("4/Quitter\n");
                printf("Donner votre choix SVP : \n\n");
                scanf("%d",&choixcons);
                switch(choixcons)
                {
                case 1:
                    afficher_produits_et_mouvements(p);
                    break;
                case 2:
                    rechercher_produit_par_code(p, code);
                    break;
                case 3:
                    rechercher_produit_par_libelle(p, nv_lib);
                    break;
                default:
                    printf("erreur");
                    break;
                }
            }while(!(choixcons>=4));
        case 5:
                mettre_a_jour_quantites(p);
                break;
        case 6:
            generer_commande_produits(p, nv_seuil);
            break;
        case 7:
            printf("Au revoir !\n");
            break;
        default:
            printf("erreur");
            break;
        }
    }while(!(choix>=7));



    return 0;
}
