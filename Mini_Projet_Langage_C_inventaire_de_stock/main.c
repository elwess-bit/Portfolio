#include <stdio.h>
#include <stdlib.h>

int main()
{
    int n,i,j,choix,s,aux,min,d,f,mil,val;
    float pu;
    int magasin[4][4];
    int quant,ray,prod;
    int Tsomme[4];
    float Tpu[4];
    float prixu[4];

    printf("n=");
    scanf("%d",&n);
    while(n<0 || n>4)
    {
        printf("n=");
        scanf("%d",&n);
    }

    do
    {
        printf("----Projet C----\n");
        printf("1/saisie des quantités des produits\n");
        printf("2/Mise à jour de la quantité donnée d'un rayon donné\n");
        printf("3/calcul et affichage de la quantité totale de chaque produit et les stockées dans un tableau\n");
        printf("4/Saisie de prix unitaire de chaque produit\n");
        printf("5/Calcule et stock dans un tableau à part du prix total des produits\n");
        printf("6/Supprimer du tableau des prix totaux toutes les cases ayant un prix égale à zéro avec le tri et recherche\n");
        printf("7/Quitter\n");
        printf("Tapez votre choix ");
        scanf("%d",&choix);
        switch(choix)
        {
        case 1:
            for(i=0;i<n;i++)
            {
                for(j=0;j<n;j++)
                {
                    printf("magasin[%d][%d]=",i,j);
                    scanf("%d",&magasin[i][j]);
                }
            }
            for(i=0;i<n;i++)
            {
                for(j=0;j<n;j++)
                {
                    printf("%d\t|",magasin[i][j]);
                }
                printf("\n");
            }
            break;
        case 2:
            printf("ray=");
            scanf("%d",&ray);
            printf("prod=");
            scanf("%d",&prod);
            if((ray>=0 && ray<=3)||(prod>=0 && prod<=3))
            {
                i=ray;
                j=prod;
                printf("quant=");
                scanf("%d",&quant);
                magasin[i][j]=quant;
            }
            for(i=0;i<n;i++)
            {
                for(j=0;j<n;j++)
                {
                    printf("\n%d\t|",magasin[i][j]);
                    printf("\n");
                }
            }
            break;
        case 3:
            for(j=0;j<n;j++)
            {
                s=0;
                for(i=0;i<n;i++)
                {
                    s=s+magasin[i][j];
                    Tsomme[j]=s;
                }
                printf("la somme de chaque produit = %d\n",s);
            }
            for(j=0;j<n;j++)
            {
                printf("\n%d\t|",Tsomme[j]);
            }
            break;
        case 4:
            for(i=0;i<n;i++)
            {
                printf("prixu=");
                scanf("%f",&prixu[i]);
            }
            for(i=0;i<n;i++)
            {
                printf("\n%f\t|",prixu[i]);
            }
            break;
        case 5:
            pu=0;
            for(i=0;i<n;i++)
            {
                pu=pu+prixu[i];
                Tpu[i]=pu;
            }
            printf("les prix totaux des produits = %f\n",pu);

            for(i=0;i<n;i++)
            {
                printf("\n%f\t|",Tpu[i]);
            }
            break;
        case 6:
            i=0;
            while(i<n)
            {
                if(Tpu[i]==0)
                {
                    for(j=i;j<n-1;j++)
                    {
                        Tpu[j]=Tpu[j+1];
                    }
                    n--;
                }
                else
                    i++;
            }
            for(i=0;i<n;i++)
            {
                printf("%f",Tpu[i]);
            }
            /*Tri du tableau des prix*/
            for(i=0;i<3;i++)
            {
                min=i;
                for(j=i+1;j<4;j++)
                {
                    if(Tpu[j]<Tpu[min])
                    {
                        min=j;
                    }
                }
                aux=Tpu[i];
                Tpu[i]=Tpu[min];
                Tpu[min]=aux;
            }
            for(i=0;i<n;i++)
            {
                printf("%f\t|",Tpu[i]);
            }

            /*Recherche dichotomique*/
            printf("val=");
            scanf("%d",&val);
            d=1;
            f=6;
            do
            {
                mil=(d+f)/2;
                if(val<Tpu[mil])
                {
                    f=mil-1;
                }
                else
                {
                    d=mil+1;
                }
            }while(!((val=Tpu[mil])||(d>f)));
            if(val==Tpu[mil])
            {
                printf("val existe\n");
            }
            else
                printf("val inexistant\n");
            break;
        case 7:
            printf("Vous avez quittez le menu\n");
            break;
        default:
            printf("erreur");
            break;
        }
    }while(!(choix>=7));
    return 0;
}
