#include <stdio.h>
#include <stdlib.h>

typedef enum {
    TYPE_INT,
    TYPE_FLOAT,
    TYPE_CHAR
} Typetag;


typedef struct {
    void *data;
    int capacity;
    int size;
    Typetag type;
} DynamicArray ;


size_t get_type_size(DynamicArray *arr) {
    Typetag type = arr->type;
    switch(type) {
        case TYPE_INT:
            return sizeof(int);
            break;
        case TYPE_FLOAT:
            return sizeof(float);
            break;
        case TYPE_CHAR:
            return sizeof(char);
            break;
        default:
            return 0;
            break;
    }
}

DynamicArray create_array(int capacity, Typetag type) {
    DynamicArray arr;
    switch(type) {
        case TYPE_INT:
            arr.data =  (int *)malloc(capacity * sizeof(int));
            break;
        case TYPE_FLOAT:
            arr.data =  (float *)malloc(capacity * sizeof(float));
            break;
        case TYPE_CHAR:
            arr.data =  (char *)malloc(capacity * sizeof(char));
            break;
        default:
            printf("Unsupported type\n");
            exit(1);
    }
    arr.size = 0;
    arr.capacity = capacity;
    arr.type = type;
    return arr;
}

void push(DynamicArray *arr, void *value) {
   
    size_t type_size = get_type_size(arr);
    Typetag type = arr -> type;

    if(arr -> size == arr -> capacity) {
        arr->capacity *= 2;
        arr->data = (int *)realloc(arr->data, sizeof(type_size) * arr->capacity);
        printf("Resized to capacity %d\n", arr->capacity);
    }

    if(type == TYPE_INT) {
         printf("Pushing value %d\n", *(int *)value);
        ((int *)arr->data)[arr->size++] = *(int *)value;
    } else if(type == TYPE_FLOAT) {
         printf("Pushing value %f\n", *(float *)value);
        ((float *)arr->data)[arr->size++] = *(float *)value;
    } else if(type == TYPE_CHAR) {
         printf("Pushing value %c\n", *(char *)value);
        ((char *)arr->data)[arr->size++] = *(char *)value;
    }

    // arr->data[arr->size++] = value;
}


void *get(DynamicArray *arr, int index) {
    Typetag type = arr -> type;
    if(index < 0 || index >= arr->size) {
        printf("Index out of bounds\n");
        exit(1);
    }
     if(type == TYPE_INT) {
       return &((int *)arr->data)[index];
    } else if(type == TYPE_FLOAT) {
        return &((int *)arr->data)[index];
    } else if(type == TYPE_CHAR) {
        return &((char *)arr->data)[index];
    }else{
        return NULL;
    }
}

void *pop(DynamicArray *arr) {
    Typetag type = arr -> type;
    if(arr->size == 0){
        printf("Array is empty\n");
        return NULL;
    }
     if(type == TYPE_INT) {
        ((int *)arr->data)[arr->size] = 0;
        void* removedElement =  &((int *)arr->data)[--arr->size];
        printf("Removing element ===> %d\n",*((int*)removedElement));
        printf("New Array Size ===>  %d\n",arr->size);
        return removedElement;
    } else if(type == TYPE_FLOAT) {
        ((float *)arr->data)[arr->size] = 0;
       void* removedElement =  &((float *)arr->data)[--arr->size];
        printf("Removing element ===> %f\n",*((float*)removedElement));
        printf("New Array Size ===>  %d\n",arr->size);
        return removedElement;
    } else if(type == TYPE_CHAR) {
        ((char *)arr->data)[arr->size] = 0;
       void* removedElement =  &((char *)arr->data)[--arr->size];
        printf("Removing element ===> %c\n",*((int*)removedElement));
        printf("New Array Size ===>  %d\n",arr->size);
        return removedElement;
    }else{
        return NULL;
    }
    
}

void free_array(DynamicArray *arr) {
    free(arr->data);
    arr->data = NULL;
    arr->size = 0;
    arr->capacity = 0;
    arr->type = 0;
}

void print_array(DynamicArray *arr) {
    Typetag type = arr -> type;
    printf("[");
    for (int i = 0; i < arr->size; i++) {
        
        if(type == TYPE_INT) {
        printf("%d", *((int*)get(arr, i)));
         } else if(type == TYPE_FLOAT) {
        printf("%f", *((float*)get(arr, i)));
        } else if(type == TYPE_CHAR) {
        printf("%c", *((char*)get(arr, i)));
        }

        if(i+1 != arr->size){
            printf(",");
        }
    }
     printf("]");
}
int main() {

    DynamicArray arr = create_array(2, TYPE_INT);
    int val1 = 1;
    int val2 = 2;
    // int val3 = 30;
    push(&arr, &val1);
    push(&arr, &val2);
    // push(&arr, &val3);
    pop(&arr);
    print_array(&arr);
   
    printf("\n");
    // printf("%d", ((char *)arr.data)[2]);

    free_array(&arr);
    return 0;

}