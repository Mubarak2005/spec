#include<stdio.h>
#include<stdlib.h>
struct Node {
    int data;
    struct Node* next;
};

struct Node* last = NULL;


void insertAtEnd(int value) {
    struct Node* newNode = (struct Node*)malloc(sizeof(struct Node));
    newNode->data = value;
    if (last == NULL) {
        newNode->next = newNode;
        last = newNode;
    } else {
        newNode->next = last->next;
        last->next = newNode;
        last = newNode;
    }
}


void insertBeforePosition(int value, int position) {
    if (last == NULL || position <= 1) {
        printf("Invalid position or empty list.\n");
        return;
    }
    struct Node* newNode = (struct Node*)malloc(sizeof(struct Node));
    newNode->data = value;
    struct Node* temp = last->next;
    for (int i = 1; i < position - 1 && temp->next != last->next; i++) {
        temp = temp->next;
    }
    newNode->next = temp->next;
    temp->next = newNode;
    if (temp == last) {
        last = newNode;
    }
}


void deleteFirstNode() {
    if (last == NULL) {
        printf("List is empty.\n");
        return;
    }
    struct Node* temp = last->next;
    if (last->next == last) {
        last = NULL;
    } else {
        last->next = temp->next;
    }
    free(temp);
}


void deleteAfterPosition(int position) {
    if (last == NULL) {
        printf("List is empty.\n");
        return;
    }
    struct Node* temp = last->next;
    for (int i = 1; i < position && temp->next != last->next; i++) {
        temp = temp->next;
    }
    if (temp->next == last->next) {
        printf("Invalid position.\n");
        return;
    }
    struct Node* delNode = temp->next;
    temp->next = delNode->next;
    if (delNode == last) {
        last = temp;
    }
    free(delNode);
}

// Function to display the circular linked list
void displayList() {
    if (last == NULL) {
        printf("List is empty.\n");
        return;
    }
    struct Node* temp = last->next;
    do {
        printf("%d -> ", temp->data);
        temp = temp->next;
    } while (temp != last->next);
    printf("(circular)\n");
}

int main() {
    int choice, value, position;
    while (1) {
        printf("\nCircular Linked List Operations:\n");
        printf("1. Insert at end\n");
        printf("2. Insert before position\n");
        printf("3. Delete first node\n");
        printf("4. Delete after position\n");
        printf("5. Display list\n");
        printf("6. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        switch (choice) {
            case 1:
                printf("Enter value to insert: ");
                scanf("%d", &value);
                insertAtEnd(value);
                break;
            case 2:
                printf("Enter value to insert: ");
                scanf("%d", &value);
                printf("Enter position: ");
                scanf("%d", &position);
                insertBeforePosition(value, position);
                break;
            case 3:
                deleteFirstNode();
                break;
            case 4:
                printf("Enter position: ");
                scanf("%d", &position);
                deleteAfterPosition(position);
                break;
            case 5:
                displayList();
                break;
            case 6:
                exit(0);
            default:
                printf("Invalid choice. Try again.\n");
        }
    }
    return 0;
}