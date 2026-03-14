// Stack

#include <stdio.h>
#include <stdlib.h>

struct Node
{
    int data;
    struct Node* next; 
};

// --- Prototipler ---
struct Node* newNode(int newData);
void push(struct Node **top, int newData);
void pop(struct Node **top);
void displayStack(const struct Node *top);
int menu();

// Yeni düğüm oluşturan yardımcı fonksiyon
struct Node* newNode(int newData){
    struct Node* node = (struct Node*)malloc(sizeof(struct Node));
    node->data = newData;
    node->next = NULL;
    return node;
}
// Yığının tepesine (başına) eleman ekler
void push(struct Node** top, int newData){
    struct Node* n = newNode(newData);
    n->next = *top;
    *top = n;
    printf("\n>> %d yigina eklendi (push).\n", newData);
}

// Yığının tepesinden (başından) eleman çıkarır
void pop(struct Node** top){
    // Yığın boş mu?
    if (*top == NULL) {
        printf("\n>> Yigin bos (Stack Underflow).\n");
        return;
    }
    struct Node* temp = *top;
    int poppedData = temp->data;

    // 'top' pointer'ını bir sonrakine kaydır
    *top = (*top)->next;

    // Eski 'top' düğümünü sil
    free(temp);

    printf("\n>> %d yigindan cikarildi (pop).\n", poppedData);
}
// Yığının mevcut durumunu yazdırır
void displayStack(const struct Node* top){
    printf("\n--- YIGIN (Tepeden Dibe) ---\n");
    
    if (top == NULL) {
        printf("     (Bos)\n");
    }

    const struct Node* temp = top;
    while (temp){
        printf("     %d\n", temp->data);
        temp = temp->next;
    }
    printf("----------------------------\n\n");
}
// Stack menüsünü gösterir ve seçim alır
int menu(){
    int choice;
    printf("|~~~~~|~ Stack Menu ~|~~~~~|\n");
    printf("1. Push (Ekle)\n");
    printf("2. Pop (Cikar)\n");
    printf("3. Yigini Goster\n");
    printf("4. Cikis\n");
    printf("Secim yapin: ");
    
    scanf("%d", &choice);
    return choice;
}

int main(){
    struct Node* top = NULL; // Yığının tepesi (head)
    
    int operationCount = 0;
    const int MAX_OPERATIONS = 15;

    printf("Stack Programi (15 Push/Pop Limiti)\n");
    printf("----------------------------------\n");

    while (operationCount < MAX_OPERATIONS){
        
        printf("\n(Kalan islem hakki: %d)\n", MAX_OPERATIONS - operationCount);
        int m = menu();

        if (m == 4){
            printf("Cikis yapiliyor...\n");
            break; // while döngüsünü kır
        }

        switch (m){
        case 1: { // PUSH
            int x;
            printf("Yigina eklenecek veri: ");
            scanf("%d", &x);
            push(&top, x);
            operationCount++;
            break;
        }
        case 2: { // POP
            pop(&top);
            operationCount++;
            break;
        }
        case 3: // DISPLAY
            displayStack(top);
            break;
        default:
            printf("Gecersiz secim.\n");
        }
    }

    if (operationCount >= MAX_OPERATIONS) {
         printf("\nToplam 15 islem (push/pop) tamamlandi. Program sonlaniyor.\n");
    }

    // Program biterken hafızada kalan elemanlar işletim sistemi
    // tarafından temizlenir (bu basit örnek için).

    return 0;
}