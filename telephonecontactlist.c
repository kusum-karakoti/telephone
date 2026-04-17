#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct node {
    char name[20], phone[15];
    struct node *prev, *next;
} *head = NULL, *temp;

void add() {
    struct node *n = malloc(sizeof(struct node));
    printf("Name: "); scanf(" %[^\n]", n->name);
    printf("Phone: "); scanf("%s", n->phone);
    n->next = NULL;

    if(!head) head = n, n->prev = NULL;
    else {
        temp = head;
        while(temp->next) temp = temp->next;
        temp->next = n;
        n->prev = temp;
    }
}

void display(int rev) {
    if(!head) return;
    temp = head;

    if(rev) while(temp->next) temp = temp->next;

    while(temp) {
        printf("%s - %s\n", temp->name, temp->phone);
        temp = rev ? temp->prev : temp->next;
    }
}

void modify(int mode) {
    char name[20];
    printf("Enter name: "); scanf(" %[^\n]", name);

    for(temp = head; temp; temp = temp->next) {
        if(!strcmp(temp->name, name)) {
            if(mode == 1) {
                printf("New Phone: ");
                scanf("%s", temp->phone);
            } else {
                if(temp == head) head = temp->next;
                if(temp->prev) temp->prev->next = temp->next;
                if(temp->next) temp->next->prev = temp->prev;
                free(temp);
            }
            return;
        }
    }
}

int main() {
    int ch;
    do {
        printf("\n1 Add 2 Show 3 Search 4 Delete 5 Update 6 Backward 7 Exit\n");
        scanf("%d", &ch);

        if(ch == 1) add();
        else if(ch == 2) display(0);
        else if(ch == 3) modify(2);   // search reuse (prints nothing if not found)
        else if(ch == 4) modify(0);   // delete
        else if(ch == 5) modify(1);   // update
        else if(ch == 6) display(1);

    } while(ch != 7);
}