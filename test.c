#include <stdio.h>
#include <stdlib.h>

typedef struct LinkedList LinkedList;
typedef struct LL_methods LL_methods;
struct LL_methods {
    int (*delete)(LinkedList* self, int index);
    int (*pop)(LinkedList* self);
    int (*init)(LinkedList* self);
    void (*print_all)(LinkedList* self);
    float (*get_last)(LinkedList* self);
    float (*get)(LinkedList* self, int index);
    int (*get_size)(LinkedList* self);
    int (*is_empty)(LinkedList* self);
    int (*insert)(LinkedList* self, int index, float value);
    int (*set)(LinkedList* self, int index, float value);
    int (*push)(LinkedList* self, float value);
    int (*free_mem)(LinkedList* self);
};

typedef struct Node Node;
struct Node {
    Node *next;
    float value;
};

struct LinkedList {
    Node *head;
    Node *tail;
    int size;
    LL_methods *methods;
};

int init(LinkedList* self){

    self->tail = NULL;
    self->head = NULL;
    self->size = 0;
    return 0;
}

int push(LinkedList* self, float value) {
    if (self->size == 0){

        self->head = malloc(sizeof(Node));
        self->head->value = value;
        self->head->next = NULL;

        self->size++;
        return self->size;
    }
    if (self->size == 1){
        self->tail = malloc(sizeof(Node));
        self->tail->value = value;
        self->head->next = self->tail;
        self->size++;
        return self->size;
    }
    Node *curr = malloc(sizeof(Node));
    self->tail->next = curr;
    self->tail = self->tail->next;
    self->tail->value = value;
    self->size++;
    return self->size;
}

void print_all(LinkedList* self){
    if (self->size == 0) { printf("Error: List is empty\n"); return; }
    if (self->size == 1) { printf("[%d] Value = %f\n", 0, self->head->value); return; }
    Node *curr = self->head;
    int cnt = 0;
    while (curr != NULL) {
        printf("[%d] Value = %f\n", cnt, curr->value);
        cnt++;
        curr = curr->next;
    }

}

float get_last(LinkedList* self){
    return self->tail->value;
}

float get(LinkedList* self, int index){
    if(index>=self->size){
        printf("Error list index out of range\n");
        return 0.0;
    }
    int cnt = 0;
    Node* curr = self->head;
    while(cnt < index){
        curr = curr->next;
        cnt++;
    }
    return curr->value;

}

int get_size(LinkedList* self){
    return self->size;
}


int is_empty(LinkedList* self){
    return (self->size == 0);
}

int insert(LinkedList* self, int index, float value){
    if(index>self->size){
        printf("Error list index out of range\n");
        return 0.0;
    }
    if(index == self->size){
        self->methods->push(self, value);
        return index;
    }
    if(index == 0){
        Node* new_head = malloc(sizeof(Node));
        new_head->value = value;
        new_head->next = self->head;
        self->head = new_head;
        self->size++;

        return index;
    }

    int cnt = 0;
    Node* curr = self->head;
    while(cnt < index-1){
        curr = curr->next;
        cnt++;
    }
    Node* new_node = malloc(sizeof(Node));
    new_node->value = value;
    new_node->next = curr->next;
    curr->next = new_node;
    self->size++;
    return index;
}

int set(LinkedList* self, int index, float value){
    if(index>=self->size){
        printf("Error list index out of range\n");
        return 0.0;
    }
    int cnt = 0;
    Node* curr = self->head;
    while(cnt != index){
        curr = curr->next;
        cnt++;
    }
    curr->value = value;
}

int delete(LinkedList* self, int index){
    if(index==0){
        Node* curr = self->head;
        self->head = self->head->next;
        free(curr);
        self->size--;
        return index;
    }
    int cnt = 0;
    Node* curr = self->head;
    while(cnt != index-1){
        curr = curr->next;
        cnt++;
    }
    Node* new_next_elem = curr->next->next;
    free(curr->next);
    curr->next = new_next_elem;
    self->size--;
    return self->size;
}

int pop(LinkedList* self){
    self->methods->delete(self, self->size-1);
    return self->size;
}


int free_mem(LinkedList* self){
    Node *first = self->head;
    Node *second;
    while(first->next != NULL){
        second = first;
        first = first->next;
        free(second);
    }
    free(first);
    return 0;
}


static LL_methods mthds = {
    .init = init,
    .push = push,
    .print_all = print_all,
    .free_mem = free_mem,
    .get_last = get_last,
    .get = get,
    .get_size = get_size,
    .is_empty = is_empty,
    .insert = insert,
    .set = set,
    .delete = delete,
    .pop = pop
};



int main() {
    LinkedList list = {
        .methods = &mthds
    };
    printf("Status Code Init: %d\n", list.methods->init(&list));
    printf("Status Code Push: %d\n", list.methods->push(&list, 5.0));
    printf("Status Code Push: %d\n", list.methods->push(&list, 7.0));
    printf("Status Code Push: %d\n", list.methods->push(&list, 9.0));
    printf("Status Code Push: %d\n", list.methods->push(&list, 5.0));
    printf("Status Code Push: %d\n", list.methods->push(&list, 56.0));
    printf("Status Code Push: %d\n", list.methods->push(&list, 12.0));
    list.methods->print_all(&list);



    printf("Last: %f\n", list.methods->get_last(&list));
    printf("[1] Value = %f\n", list.methods->get(&list, 3));
    printf("Size = %d\n", list.methods->get_size(&list));
    list.methods->insert(&list, 5, 99.0);
    list.methods->insert(&list, 7, 99.0);
    list.methods->insert(&list, 0, 99.0);
    list.methods->print_all(&list);
    list.methods->set(&list, 0, -100.0);
    list.methods->set(&list, 8, -100.0);
    list.methods->print_all(&list);
    list.methods->pop(&list);
    list.methods->pop(&list);
    list.methods->pop(&list);
    list.methods->pop(&list);
    list.methods->pop(&list);
    list.methods->delete(&list,2);
    list.methods->delete(&list,0);
    list.methods->print_all(&list);

    free_mem(&list);
    
    return 0;
}