#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Transaction {
    int id;
    char type[20];   // "deposit" or "withdraw"
    float amount;
} Transaction;

typedef struct Node {
    Transaction data;
    struct Node* next;
} Node;

// Create a new node
Node* create_node(int id, const char* type, float amount) {
    Node* n = (Node*)malloc(sizeof(Node));
    if (!n) {
        perror("malloc");
        exit(1);
    }
    n->data.id = id;
    strncpy(n->data.type, type, sizeof(n->data.type)-1);
    n->data.type[sizeof(n->data.type)-1] = '\\0';
    n->data.amount = amount;
    n->next = NULL;
    return n;
}

// Add transaction to end of list
Node* append(Node* head, Node* node) {
    if (!head) return node;
    Node* cur = head;
    while (cur->next) cur = cur->next;
    cur->next = node;
    return head;
}

// Display all transactions
void display(Node* head) {
    printf("\n---- Transaction List ----\n");
    if (!head) {
        printf("No transactions found.\n");
        return;
    }
    Node* cur = head;
    while (cur) {
        printf("ID: %d | Type: %s | Amount: %.2f\n",
               cur->data.id, cur->data.type, cur->data.amount);
        cur = cur->next;
    }
}

// Delete a transaction by ID
Node* delete_by_id(Node* head, int id) {
    if (!head) return NULL;

    Node* cur = head;
    Node* prev = NULL;

    while (cur) {
        if (cur->data.id == id) {
            if (prev) prev->next = cur->next;
            else head = cur->next;
            free(cur);
            return head;
        }
        prev = cur;
        cur = cur->next;
    }
    return head;
}

// Free memory
void free_list(Node* head) {
    Node* cur = head;
    while (cur) {
        Node* next = cur->next;
        free(cur);
        cur = next;
    }
}

int main() {
    Node* head = NULL;
    int choice;
    int id;
    char type[20];
    float amount;

    while (1) {
        printf("\n===== Transaction Application =====\n");
        printf("1. Add Transaction\n");
        printf("2. View Transactions\n");
        printf("3. Delete Transaction\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
        case 1:
            printf("Enter Transaction ID: ");
            scanf("%d", &id);
            printf("Enter Type (deposit/withdraw): ");
            scanf("%s", type);
            printf("Enter Amount: ");
            scanf("%f", &amount);
            head = append(head, create_node(id, type, amount));
            printf("Transaction added successfully!\n");
            break;

        case 2:
            display(head);
            break;

        case 3:
            printf("Enter Transaction ID to delete: ");
            scanf("%d", &id);
            head = delete_by_id(head, id);
            printf("Transaction deleted (if found).\n");
            break;

        case 4:
            free_list(head);
            return 0;

        default:
            printf("Invalid choice! Try again.\n");
        }
    }
}
