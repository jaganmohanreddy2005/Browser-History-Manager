#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Node {
    char url[100];
    struct Node *prev, *next;
} Node;

Node *head = NULL, *tail = NULL, *current = NULL;
Node* createNode(char url[]) {
    Node *newNode = (Node*)malloc(sizeof(Node));
    if (newNode == NULL) {
        printf("Error: Memory allocation failed!\n");
        exit(1); 
    }
    strcpy(newNode->url, url);
    newNode->prev = newNode->next = NULL;
    return newNode;
}

void visitPage(char url[]) {
    Node *newNode = createNode(url);
    if (head == NULL) {
        head = tail = current = newNode;
    } else {
        tail->next = newNode;
        newNode->prev = tail;
        tail = newNode;
        current = tail;
    }
    printf("Visited: %s\n", url);
}

void displayHistory() {
    if (head == NULL) {
        printf("History is empty!\n");
        return;
    }
    Node *temp = head;
    printf("\n--- Browser History ---\n");
    while (temp != NULL) {
        printf("%s\n", temp->url);
        temp = temp->next;
    }
}

void deletePage(char url[]) {
    Node *temp = head;
    while (temp != NULL && strcmp(temp->url, url) != 0)
        temp = temp->next;

    if (temp == NULL) {
        printf("Page not found!\n");
        return;
    }

    if (temp == head) head = head->next;
    if (temp == tail) tail = tail->prev;
    if (temp->prev) temp->prev->next = temp->next;
    if (temp->next) temp->next->prev = temp->prev;

    if (current == temp) current = head; 
    free(temp);
    printf("Deleted: %s\n", url);
}

void linearSearch(char url[]) {
    Node *temp = head;
    int pos = 1;
    while (temp != NULL) {
        if (strcmp(temp->url, url) == 0) {
            printf("Website found at position %d\n", pos);
            return;
        }
        temp = temp->next;
        pos++;
    }
    printf("Website not found!\n");
}

void bubbleSort() {
    if (head == NULL) return;
    int swapped;
    Node *ptr1;
    Node *lptr = NULL;

    do {
        swapped = 0;
        ptr1 = head;

        while (ptr1->next != lptr) {
            if (strcmp(ptr1->url, ptr1->next->url) > 0) {
                char temp[100];
                strcpy(temp, ptr1->url);
                strcpy(ptr1->url, ptr1->next->url);
                strcpy(ptr1->next->url, temp);
                swapped = 1;
            }
            ptr1 = ptr1->next;
        }
        lptr = ptr1;
    } while (swapped);
    printf("History sorted alphabetically.\n");
}

void moveForward() {
    if (current && current->next) {
        current = current->next;
        printf("Moved Forward: %s\n", current->url);
    } else {
        printf("No forward history!\n");
    }
}

void moveBackward() {
    if (current && current->prev) {
        current = current->prev;
        printf("Moved Backward: %s\n", current->url);
    } else {
        printf("No backward history!\n");
    }
}

void clearHistory() {
    Node *temp = head;
    while (temp != NULL) {
        Node *next = temp->next;
        free(temp);
        temp = next;
    }
    head = tail = current = NULL;
    printf("All history cleared!\n");
}

void showCurrentPage() {
    if (current != NULL) {
        printf("Current Page: %s\n", current->url);
    } else {
        printf("No page is currently open!\n");
    }
}

int main() {
    int choice;
    char url[100];

    do {
        printf("\n====== Browser History Manager ======\n");
        printf("1. Visit Page\n");
        printf("2. Delete Page\n");
        printf("3. Display History\n");
        printf("4. Search Website (Linear)\n");
        printf("5. Sort History (Bubble Sort)\n");
        printf("6. Move Forward\n");
        printf("7. Move Backward\n");
        printf("8. Clear History\n");
        printf("9. Exit\n");
        printf("10. Show Current Page\n"); 
        printf("Enter your choice: ");

        if (scanf("%d", &choice) != 1) {
            printf("Invalid input! Please enter a number (1–10).\n");
            while (getchar() != '\n'); 
            choice = 0; 
            continue;
        }
        getchar(); 

        switch (choice) {
            case 1:
                printf("Enter URL: ");
                fgets(url, sizeof(url), stdin);
                url[strcspn(url, "\n")] = 0; 
                if (strlen(url) == 0) {
                    printf("URL cannot be empty!\n");
                    break;
                }
                visitPage(url);
                break;
            case 2:
                printf("Enter URL to delete: ");
                fgets(url, sizeof(url), stdin);
                url[strcspn(url, "\n")] = 0;
                if (strlen(url) == 0) {
                    printf("URL cannot be empty!\n");
                    break;
                }
                deletePage(url);
                break;
            case 3:
                displayHistory();
                break;
            case 4:
                printf("Enter URL to search: ");
                fgets(url, sizeof(url), stdin);
                url[strcspn(url, "\n")] = 0;
                if (strlen(url) == 0) {
                    printf("URL cannot be empty!\n");
                    break;
                }
                linearSearch(url);
                break;
            case 5:
                bubbleSort();
                break;
            case 6:
                moveForward();
                break;
            case 7:
                moveBackward();
                break;
            case 8:
                clearHistory();
                break;
            case 9:
                printf("Exiting...\n");
                break;
            case 10:
                showCurrentPage();  
                break;
            default:
                printf("Invalid choice! Try again.\n");
        }
    } while (choice != 9);

    return 0;
}
