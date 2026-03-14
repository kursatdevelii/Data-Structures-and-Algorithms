// Sorts

#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#define N 1000
#include <string.h>
void insertionSort(int dizi[],int n)
{
    int key;
    int i , j ;
    for(i = 1;i<n;i++)
    {
        key=dizi[i];
        j=i-1;
        while(j>=0 && dizi[j]>key)
        {
            dizi[j+1]=dizi[j];
            j=j-1;
        }
        dizi[j+1]=key;
    }
}

void swap(int *p1,int *p2)
{
    int temp= *p1;
    *p1=*p2;
    *p2=temp;
}

void selectionSort(int dizi[],int n)
{
    int i,j;
    int minimumIndex;
    for(i = 0 ;i<n-1;i++)
    {
        minimumIndex=i;
        for(j=i+1;j<n;j++)
        {
            if(dizi[j]<dizi[minimumIndex])
            {
                minimumIndex=j;
            }
        }
        swap(&dizi[minimumIndex],&dizi[i]);
    }
}
void quickSort(int dizi[],int low,int high)
{
    int pivot,i,j,t;
    if(low<high)
    {
        pivot=dizi[low];
        i=low+1;
        j=high;
        while(1)
        {
            while(i<=high && dizi[i]<pivot )
            {
                i++;
            }
            while(j>=low && dizi[j]>pivot )
            {
                j--;
            }
            if(i<j)
            {
                t=dizi[i];
                dizi[i]=dizi[j];
                dizi[j]=t;

                i++;
                j--;
            }
            else break;
        }
        dizi[low]=dizi[j];
        dizi[j]=pivot;
        quickSort(dizi,low,j-1);
        quickSort(dizi,j+1,high);

    }
}

void findTime(int dizi[],int islem)
{
    clock_t start,end;
    double time_used;
    char* algoritmaAdi;
    start=clock();
    if(islem == 1)
    {
        algoritmaAdi="Insertion Sort";
        insertionSort(dizi,N);
    }
     else if(islem == 2)
    {
        algoritmaAdi="Selection Sort";
        selectionSort(dizi,N);
    }
    else if(islem == 3)
    {
        algoritmaAdi="Quick Sort";
        quickSort(dizi,0,N-1);
    }
    else
    {
        printf("Gecersiz algoritma tipi!");
        
    }
    end=clock();
    time_used=((double)(end-start))/CLOCKS_PER_SEC;
    printf("\n %s Calisma suresi:%f saniye\n",algoritmaAdi,time_used);
}

int main(){

    int dizi_orijinal[N];
    int dizi_kopya[N];
    int i,low,high;
    
    

    srand(time(NULL));

    for(i = 0 ; i < N; i++)
    {
        dizi_orijinal[i]=(rand()%10000)+1;
    }

    printf("Dizinin elemanlari:\n");
    for(i = 0;i<N;i++)
    {
        printf("%d ",dizi_orijinal[i]);
    }
    memcpy(dizi_kopya,dizi_orijinal,N*sizeof(int));
    findTime(dizi_kopya,1);
    memcpy(dizi_kopya,dizi_orijinal,N*sizeof(int));
    findTime(dizi_kopya,2);
    memcpy(dizi_kopya,dizi_orijinal,N*sizeof(int));
    findTime(dizi_kopya,3);
    
    

    
    
    
    return 0;
}

