#include "queue.h"
#include "tests.h"

#include <stddef.h>

// private global variable counts the amount of freeing done / objects destroyed safely
static size_t destroy_count = 0;

static void test_destroy_int(void *data){
    destroy_count++;
    free(data);
}


/* ============================================================
   Construction
   ============================================================ */

static void test_queue_create_functions_when_memory_is_available(void){
    Queue *queue = queue_create();
    bool isNonNull = (queue != NULL);
    queue_destroy(queue,NULL);
    print_test_result("test_queue_create_functions_when_memory_is_available",isNonNull);
}

static void test_queue_reserve_functions_intended(void){
    size_t capacity = 5;
    Queue *queue = queue_reserve(capacity);
    bool isNonNull = (queue != NULL);
    bool isCapacitySet = (queue_capacity(queue) == capacity);
    queue_destroy(queue,NULL);
    print_test_result("test_queue_reserve_functions_intended",isNonNull && isCapacitySet);
}

/* ============================================================
   Insertion
   ============================================================ */

static void test_queue_enqueue_works_as_intended(void){
    size_t capacity = 5; size_t size = 5;
    Queue *queue = queue_reserve(capacity);
    int *tempPtr = &(int){5};
    bool enqueued_right = true;
    for (size_t n = 0; n < size; n++){
        enqueued_right = queue_enqueue(queue,tempPtr);
    }
    bool isNonNull = (queue != NULL);
    bool isCapacitySet = (queue_capacity(queue) == capacity);
    bool isSizeVerified = (queue_size(queue) == size);
    queue_destroy(queue,NULL);
    print_test_result("test_queue_enqueue_works_as_intended",isNonNull && isCapacitySet && isSizeVerified && enqueued_right);
}

static void test_queue_enqueue_handles_overflows(void){
    size_t capacity = 5; size_t size = 10;
    Queue *queue = queue_reserve(capacity);
    bool enqueued_right = true;
    for (size_t n = 0; n < size; n++){
        int *tempPtr = malloc(sizeof(*tempPtr));
        *tempPtr = n;
        enqueued_right = queue_enqueue(queue,tempPtr);
    }
    bool isNonNull = (queue != NULL);
    bool isCapacitySet = (queue_capacity(queue) == capacity * 2);
    bool isSizeVerified = (queue_size(queue) == size);
    queue_destroy(queue,test_destroy_int);
    print_test_result("test_queue_enqueue_handles_overflows",isNonNull && isCapacitySet && isSizeVerified && enqueued_right);
}

static void test_queue_enqueue_handles_null_queue(void){
    int *temp = &(int){5};
    (queue_enqueue(NULL,temp)) ? print_test_result("test_queue_enqueue_handles_null_queue",false) : print_test_result("test_queue_enqueue_handles_null_queue",true); 
}

static void test_queue_enqueue_handles_invalid_data(void){
    (queue_enqueue(NULL,NULL)) ? print_test_result("test_queue_enqueue_handles_invalid_data",false) : print_test_result("test_queue_enqueue_handles_invalid_data",true);
}

/* ============================================================
   Access
   ============================================================ */

static void test_queue_peek_succeeds_when_intended(void){
    size_t capacity = 5; size_t size = 5;
    Queue *queue = queue_reserve(capacity);
    int values[] = {1,2,3,4,5};
    for (size_t n = 0; n < size; n++){
        queue_enqueue(queue,&values[n]);
    }
    const void *peekNonNullTempPtr = queue_peek(queue);
    print_test_result("test_queue_peek_succeeds_when_intended", peekNonNullTempPtr != NULL && peekNonNullTempPtr == &values[0] && *(const int*) peekNonNullTempPtr == values[0]);
    queue_destroy(queue,NULL);
}
static void test_queue_peek_handles_empty_queue(void){
    size_t capacity = 5;
    Queue *queue = queue_reserve(capacity);
    const void *peekNull = queue_peek(queue);
    print_test_result("test_queue_peek_handles_empty_queue",peekNull == NULL);
    queue_destroy(queue,NULL);
}
static void test_queue_peek_does_not_modify_queue(void){
    size_t capacity = 5; size_t size = 5;
    Queue *queue = queue_reserve(capacity);
    int *tempPtr = &(int){5};
    for (size_t n = 0; n < size; n++){
        queue_enqueue(queue,tempPtr);
    }
    (void) queue_peek(queue); 
    (void) queue_peek(queue); 
    (void) queue_peek(queue); 
    bool isSizeVerified = (queue_size(queue) == size);
    print_test_result("test_queue_peek_does_not_modify_queue",isSizeVerified);
    queue_destroy(queue,NULL);
}


/* ============================================================
   Removal
   ============================================================ */

static void test_queue_dequeue_succeeds_when_intended(void){
    size_t capacity = 5; size_t size = 5;
    Queue *queue = queue_reserve(capacity);
    int values[] = {1,2,3,4,5};
    for (size_t n = 0; n < size; n++){
        queue_enqueue(queue,&values[n]);
    }
    void *queueElements[size];
    size_t queueSizesAtEachStage[size];
    for (size_t n = 0; n < size; n++){
        queueElements[n] = queue_dequeue(queue);
        queueSizesAtEachStage[n] = queue_size(queue);
    }
    print_test_result("test_queue_dequeue_succeeds_when_intended", 
        queueElements[0] == &values[0] && 
        *(const int*) queueElements[0] == values[0] &&
        queueElements[1] == &values[1] && 
        *(const int*) queueElements[1] == values[1] &&
        queueElements[2] == &values[2] && 
        *(const int*) queueElements[2] == values[2] &&
        queueElements[3] == &values[3] && 
        *(const int*) queueElements[3] == values[3] &&
        queueElements[4] == &values[4] && 
        *(const int*) queueElements[4] == values[4] &&
        queueSizesAtEachStage[0] == 4 && queueSizesAtEachStage[1] == 3 && 
        queueSizesAtEachStage[2] == 2 && queueSizesAtEachStage[3] == 1 && 
        queueSizesAtEachStage[4] == 0    
    );
    queue_destroy(queue,NULL);
}
static void test_queue_dequeue_handles_empty_queue(void){
    size_t capacity = 5;
    Queue *queue = queue_reserve(capacity);
    void *dequeueNull = queue_dequeue(queue);
    print_test_result("test_queue_dequeue_handles_empty_queue",dequeueNull == NULL);
    queue_destroy(queue,NULL);
}

static void test_queue_dequeue_handles_null_queue(void){
    print_test_result("test_queue_dequeue_handles_NULL_queue",queue_dequeue(NULL) == NULL);
}


/* ============================================================
   Observation
   ============================================================ */

static void test_queue_size(void){
    size_t capacity = 5; size_t size = 10;
    Queue *queue = queue_reserve(capacity);
    bool isSizeVerified0 = (queue_size(queue) == 0);
    for (size_t n = 0; n < size; n++){
        int *tempPtr = malloc(sizeof(*tempPtr));
        *tempPtr = n;
        queue_enqueue(queue,tempPtr);
    }
    bool isSizeVerified1 = (queue_size(queue) == size);
    queue_destroy(queue,test_destroy_int);
    print_test_result("test_queue_size",isSizeVerified0 & isSizeVerified1);
}
static void test_queue_capacity(void){
    Queue *queue = queue_create();
    bool isCapacityVerified0 = (queue_capacity(queue) == 0);
    queue_destroy(queue,NULL);
    Queue *queue1 = queue_reserve(10);
    bool isCapacityVerified1 = (queue_capacity(queue1) == 10);
    queue_destroy(queue1,NULL);
    print_test_result("test_queue_capacity",isCapacityVerified0 & isCapacityVerified1);
}

static void test_queue_is_empty(void){
    print_test_result("test_queue_is_empty",queue_is_empty(queue_create()) && queue_is_empty(NULL));
}


/* ============================================================
   Lifetime Management
   ============================================================ */

static void test_queue_destroy_functions_as_intended(void){
    Queue *queue = queue_reserve(5);
    int *a = malloc(sizeof(*a));
    int *b = malloc(sizeof(*b));
    int *c = malloc(sizeof(*c));
    *a = 5;*b = 10;*c = 15;
    queue_enqueue(queue,a);
    queue_enqueue(queue,b);
    queue_enqueue(queue,c);

    destroy_count = 0;
    queue_destroy(queue,test_destroy_int);
    print_test_result("test_queue_destroy_functions_as_intended",destroy_count == 3);
    // reset destroy count for future use
    destroy_count = 0;
}
static void test_queue_destroy_handles_null_queue(void){
    queue_destroy(NULL,NULL);
    print_test_result("test_queue_destroy_handles_null_queue",true);
}
static void test_queue_destroy_handles_non_freeable_memory(void){
    Queue *queue = queue_reserve(5);
    char *a = "123";
    char *b = "name";
    char *c = "c is good";
    
    queue_enqueue(queue,(void *)a);
    queue_enqueue(queue,(void *)b);
    queue_enqueue(queue,(void *)c);

    queue_destroy(queue,NULL);// (queue,NULL) as string literals have static storage duration.
    // reset destroy count for future use
    destroy_count = 0;

    print_test_result("test_queue_destroy_handles_non_freeable_memory",true);
} 

static void test_queue_clear_destroys_elements_and_preserves_queue(void){
    Queue *queue = queue_reserve(5);
    int *a = malloc(sizeof(*a));
    int *b = malloc(sizeof(*b));
    int *c = malloc(sizeof(*c));
    *a = 5;*b = 10;*c = 15;
    queue_enqueue(queue,a);
    queue_enqueue(queue,b);
    queue_enqueue(queue,c);

    queue_clear(queue,test_destroy_int);
    print_test_result("test_queue_clear_destroys_elements_and_preserves_queue",destroy_count == 3 && queue_capacity(queue) == 5 && queue_size(queue) == 0 && queue_is_empty(queue));
    queue_destroy(queue,NULL); // as empty queue dont forget to free memory allocated
    // reset destroy count for future use
    destroy_count = 0;
}
static void test_queue_clear_keeps_queue_capacity(void){
    Queue *queue = queue_reserve(5);
    int *a = malloc(sizeof(*a));
    int *b = malloc(sizeof(*b));
    int *c = malloc(sizeof(*c));
    *a = 5;*b = 10;*c = 15;
    queue_enqueue(queue,a);
    queue_enqueue(queue,b);
    queue_enqueue(queue,c);

    queue_clear(queue,test_destroy_int);
    print_test_result("test_queue_clear_keeps_queue_capacity",queue_capacity(queue) == 5 && queue_size(queue) == 0 && queue_is_empty(queue));
    queue_destroy(queue,NULL); // as empty queue dont forget to free memory allocated
    // reset destroy count for future use
    destroy_count = 0;
    
}

static void test_queue_clear_handles_non_freeable_memory(void){
    Queue *queue = queue_reserve(5);
    char *a = "test1";
    char *b = "test2";
    char *c = "test3";
    queue_enqueue(queue,a);
    queue_enqueue(queue,b);
    queue_enqueue(queue,c);

    queue_clear(queue,NULL); // as string literals have static storage duration.
    print_test_result("test_queue_clear_handles_non_freeable_memory",queue_capacity(queue) == 5 && queue_size(queue) == 0 && queue_is_empty(queue));
    queue_destroy(queue,NULL); // as empty queue dont forget to free memory allocated
    // reset destroy count for future use
    destroy_count = 0;
}


/* ============================================================
   Debugging
   ============================================================ */
static size_t print_count = 0;
static void test_print_int(const void *data){
    printf("%d",*(int *)data);
    print_count++;
}

static void test_queue_print_populated_queue(void){
    size_t size = 5;
    Queue *queue = queue_reserve(size);
    int values[] = {1,2,3,4,5};
    for (size_t n = 0; n < 5;n++){
        queue_enqueue(queue,&values[n]);
    }
    printf("Expected: FRONT -> [1, 2, 3, 4, 5] <- BACK\n");
    printf("Actual: ");

    print_count = 0;

    queue_print(queue,test_print_int);

    queue_destroy(queue, NULL);

    print_test_result("test_queue_print_populated_queue",print_count == 5);
}

static void test_queue_print_empty_queue(void){
    Queue *queue = queue_create();
    printf("Expected: FRONT -> [] <- BACK\n");
    printf("Actual: ");

    print_count = 0;

    queue_print(queue,test_print_int);

    queue_destroy(queue, NULL);

    print_test_result("test_queue_print_empty_queue",print_count == 0);
}

static void test_queue_print_handles_null_queue(void){
    printf("Expected: NULL QUEUE\n");
    printf("Actual: ");

    print_count = 0;

    queue_print(NULL,test_print_int);

    print_test_result("test_queue_print_handles_null_queue",print_count == 0);
}

static void test_queue_print_handles_null_callback(void){
    size_t size = 5;
    Queue *queue = queue_reserve(size);
    int values[] = {1,2,3,4,5};
    for (size_t n = 0; n < 5;n++){
        queue_enqueue(queue,&values[n]);
    }
    printf("Expected: INVALID/NULL CALLBACK\n");
    printf("Actual: ");

    print_count = 0;

    queue_print(queue,NULL);

    queue_destroy(queue, NULL);

    print_test_result("test_queue_print_handles_null_callback",print_count == 0);
}

static void test_queue_print_preserves_queue(void){
    size_t size = 5;
    Queue *queue = queue_reserve(size);
    int values[] = {1,2,3,4,5};
    for (size_t n = 0; n < 5;n++){
        queue_enqueue(queue,&values[n]);
    }
    printf("Expected: FRONT -> [1, 2, 3, 4, 5] <- BACK\n");
    printf("Actual: ");

    print_count = 0;

    queue_print(queue,test_print_int);

    print_test_result("test_queue_print_preserves_queue",print_count == 5 && queue_size(queue) == 5 && queue_capacity(queue) == 5);

    queue_destroy(queue, NULL);
}

static void test_queue_print_single_element(void){
    size_t size = 5;
    Queue *queue = queue_reserve(size);
    int value = 1;
    queue_enqueue(queue,&value);
    printf("Expected: FRONT -> [1] <- BACK\n");
    printf("Actual: ");

    print_count = 0;

    queue_print(queue,test_print_int);

    print_test_result("test_queue_print_single_element",print_count == 1 && queue_size(queue) == 1 && queue_capacity(queue) == 5);

    queue_destroy(queue, NULL);
}

void queue_main(void){
    printf("\n========================================\n");
    printf("           STARTING QUEUE TESTS\n");
    printf("========================================\n\n");

    test_queue_create_functions_when_memory_is_available();
    test_queue_reserve_functions_intended();

    test_queue_enqueue_works_as_intended();
    test_queue_enqueue_handles_overflows();
    test_queue_enqueue_handles_null_queue();
    test_queue_enqueue_handles_invalid_data();

    test_queue_peek_succeeds_when_intended();
    test_queue_peek_handles_empty_queue();
    test_queue_peek_does_not_modify_queue();

    test_queue_dequeue_succeeds_when_intended();
    test_queue_dequeue_handles_empty_queue();
    test_queue_dequeue_handles_null_queue();
    

    test_queue_size();
    test_queue_capacity();
    test_queue_is_empty();


    test_queue_destroy_functions_as_intended();
    test_queue_destroy_handles_null_queue();
    test_queue_destroy_handles_non_freeable_memory(); // stack pointers (non-heap)

    test_queue_clear_destroys_elements_and_preserves_queue();
    test_queue_clear_keeps_queue_capacity();
    test_queue_clear_handles_non_freeable_memory(); // stack pointers (non-heap)

    test_queue_print_populated_queue();
    test_queue_print_empty_queue();
    test_queue_print_handles_null_queue();
    test_queue_print_handles_null_callback();
    test_queue_print_preserves_queue();
    test_queue_print_single_element();

    printf("\n========================================\n");
    printf("            QUEUE TESTS FINISHED\n");
    printf("========================================\n\n");
}