// Linked List
#include <stdio.h>
#include <stdlib.h>

struct Node
{
    int data;
    struct Node* next; // sonraki dugumu isaret edecek.
};

struct Node* newNode(int newData);
void inputHead(struct Node **head,int newData);
void inputAfter(struct Node **head,int key,int newData);
void inputTail(struct Node **head,int newData);
void deleteNode(struct Node **head,int key);
void displayList(const struct Node *head);
int menu();

struct Node* newNode(int newData){ // her fonksiyonda malloc kullanmaktan kurtarir.
    struct Node* node = (struct Node*)malloc(sizeof(struct Node));
    node->data = newData;
    node->next = NULL;
    return node;
}
void inputHead(struct Node** head, int newData){
    struct Node* n = newNode(newData);
    n->next = *head;
    *head = n;
}
void inputAfter(struct Node** head,int key,int newData)
{
    if(*head==NULL)
    {
        printf("Liste bos araya ekleme yapilamaz!\n");
        return;
    }
    struct Node* temp=*head;
    while(temp!=NULL && temp->data!=key)
    {
        temp=temp->next;
    }
    if(temp==NULL)
    {
        printf("Anahtar(%d)listede bulunamadi.Ekleme yapilamadi.\n",key);
        return;
    }
    struct Node* n=newNode(newData);
    n->next=temp->next; // yeni dugum(n) tempin bir sonrakini gosterir.
    temp->next=n; // temp artik yeni dugumu gosteriyor.
}
void inputTail(struct Node** head, int newData){
    struct Node* n = newNode(newData);

    // Liste boşsa
    if (*head == NULL) {
        *head = n;
        return;
        
    }
    struct Node* temp = *head;
    while (temp->next != NULL)
        temp = temp->next;

    temp->next = n;
}
void deleteNode(struct Node** head, int key){
    if (*head == NULL) return;

    // head silme
    if ((*head)->data == key){
        struct Node* del = *head;
        *head = (*head)->next;
        free(del);
        return;
    }

    // ortadan-sondan silme
    struct Node* prev = *head;
    struct Node* curr = (*head)->next;

    while (curr != NULL && curr->data != key){
        prev = curr;
        curr = curr->next;
    }
    if (curr == NULL) return;

    prev->next = curr->next;
    free(curr);
}
void displayList(const struct Node* head){
    printf("\nLinked list: ");
    const struct Node* temp = head;
    while (temp){
        printf("%d -> ", temp->data);
        temp = temp->next;
    }
    printf("NULL\n\n");
}
int menu(){
    int choice;
    printf("|~~~~~|~ Menu ~|~~~~~|\n");
    printf("1. Basa Ekle\n");
    printf("2. Sona Ekle\n");
    printf("3.Araya Ekle\n");
    printf("4. Dugum Sil\n");
    printf("5. Listeyi Goster\n");
    printf("6. Cikis\n");
    printf("Secim yapin: ");
    scanf("%d", &choice);
    return choice;
}
int main(){
    struct Node* head = NULL;

    for(;;){
        int m = menu();
        switch (m){
        case 1: {
            int x;
            printf("Eklenecek veri: ");
            scanf("%d", &x);
            inputHead(&head, x);
            break;
        }
        case 2: {
            int x;
            printf("Eklenecek veri: ");
            scanf("%d", &x);
            inputTail(&head, x);
            break;
        }
        case 3:{
            int x,k;
            printf("Hangi veriden sonra eklenecek?:");
            scanf("%d",&k);
            printf("Eklenecek yeni veri:");
            scanf("%d",&x);
            inputAfter(&head,k,x);
            break;
        }
        case 4: {
            int k;
            printf("Silinecek veri: ");
            scanf("%d", &k);
            deleteNode(&head, k);
            break;
        }
        case 5:
            displayList(head);
            break;
        case 6:
            printf("Cikis yapildi...\n");
            return 0;
        default:
            printf("Gecersiz secim.\n");
        }
    }
}
