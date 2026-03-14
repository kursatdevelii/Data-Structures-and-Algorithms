// Binary Search Tree

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct node
{
    int data;
    struct node* left;
    struct node* right;
}node;


node* ekle(node* agac,int x)
{
    if(agac==NULL)
    {
        node* new = (node*)malloc(sizeof(node));
        new->data=x;
        new->left=NULL;
        new->right=NULL;
        return new;
    }
    else if(agac->data < x)
    {
        agac->right=ekle(agac->right,x);
    }
    else
    {
        agac->left=ekle(agac->left,x);
    }
    return agac;
}
void aritmetikOrt(node* agac,int* toplam,int* adet)
{
    if(agac==NULL)
    {
        return;
    }
    *toplam=*toplam+agac->data;
    (*adet)++;
    aritmetikOrt(agac->left,toplam,adet);
    aritmetikOrt(agac->right,toplam,adet);
}
void tekCift(node* agac, int* tek,int* cift)
{
    if(agac==NULL)
    {
        return;
    }
    else if(agac->data%2==0)
    {
        (*cift)++;
    }
    else
    {
        (*tek)++;
    }
    tekCift(agac->left,tek,cift);
    tekCift(agac->right,tek,cift);

}
void yaprakDugumAdedi(node* agac,int* yaprakDugum)
{
    if(agac==NULL)
    {
        return;
    }
    if(agac->left == NULL && agac->right == NULL)
    {
        (*yaprakDugum)++;
    }
    yaprakDugumAdedi(agac->left,yaprakDugum);
    yaprakDugumAdedi(agac->right,yaprakDugum);
}

int main(){
    node* agac=NULL;
    srand(time(NULL));
    int i;
    printf("~~~~~~ Eklenen Sayilar ~~~~~~~\n\n");
    for(i=0;i<40;i++)
    {
        int sayi=(rand()%20)+1;
        printf("%d",sayi);
        if(i<39) printf(" - ");
        agac=ekle(agac,sayi);
        
    }
    printf("\n\n~~~~~~ Cevaplar ~~~~~~\n");
    int toplam=0;
    int adet=0;
    aritmetikOrt(agac,&toplam,&adet);
    double ortalama=0;
    if(adet>0)
    {
          ortalama=(double)toplam/adet;
    }
    int tek=0;
    int cift=0;
    tekCift(agac,&tek,&cift);

    int yaprakDugum=0;
    yaprakDugumAdedi(agac,&yaprakDugum);
    
    printf("\nToplam Dugum Sayisi:%d\n",adet);
    printf("Aritmetik Ortalama:%.2f\n",ortalama);
    printf("Cift Sayi Adedi:%d\n",cift);
    printf("Tek Sayi Adedi:%d\n",tek);
    printf("Yaprak Dugum Adedi:%d",yaprakDugum);
  
    
    return 0;
}