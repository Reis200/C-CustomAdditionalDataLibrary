#include "dynamicarray.h"
#include "tests.h"

// A failed test setup must not cause an invalid memory access.
static void require_test_setup(bool succeeded){
    if (!succeeded){
        fprintf(stderr, "Dynamic array test setup failed.\n");
        abort();
    }
}


// private global variable counts the amount of freeing done / objects destroyed safely
static size_t destroy_count = 0;

static void test_destroy_int(void *data){
    destroy_count++;
    free(data);
}

// static void test_destroy_bool(void *data){
//     destroy_count++;
//     free(data);
// }






/* ============================================================
   Construction
   ============================================================ */

// assumes you have sufficient space available when running this test.
static void test_dynamicarray_create_functions_when_memory_is_available(void){
    DynamicArray *dynamicArray = array_create();
    print_test_result("test_dynamicarray_create_functions_when_memory_is_available",dynamicArray != NULL);
    array_destroy(dynamicArray,NULL);
}

static void test_dynamicarray_reserve_functions_intended(void){
    size_t capacity = 5;
    DynamicArray *dynamicarray = array_reserve(capacity);
    bool isNonNull = (dynamicarray != NULL);
    bool isCapacitySet = (array_capacity(dynamicarray) == capacity);
    array_destroy(dynamicarray,NULL);
    print_test_result("test_dynamicarray_reserve_functions_intended",isNonNull && isCapacitySet);
}

/* ============================================================
   Insertion
   ============================================================ */

static void test_dynamicarray_append_works_as_intended(void){
    size_t capacity = 5; size_t size = 5;
    DynamicArray *dynarr = array_reserve(capacity);
    require_test_setup(dynarr != NULL);
    int *tempPtr = &(int){5};
    bool appended_right = true;
    for (size_t n = 0; n < size; n++){
        appended_right = array_append(dynarr,tempPtr) && appended_right;
    }
    bool isNonNull = (dynarr != NULL);
    bool isCapacitySet = (array_capacity(dynarr) == capacity);
    bool isSizeVerified = (array_size(dynarr) == size);
    array_destroy(dynarr,NULL);
    print_test_result("test_dynamicarray_append_works_as_intended",isNonNull && isCapacitySet && isSizeVerified && appended_right);
}

static void test_dynamicarray_append_handles_overflows(void){
    size_t capacity = 5; size_t size = 10;
    DynamicArray *dynarr = array_reserve(capacity);
    require_test_setup(dynarr != NULL);
    bool appended_right = true;
    for (size_t n = 0; n < size; n++){
        int *tempPtr = malloc(sizeof(*tempPtr));
        require_test_setup(tempPtr != NULL);
        *tempPtr = (int)n;
        if (!array_append(dynarr,tempPtr)){
            free(tempPtr);
            appended_right = false;
            break;
        }
    }
    bool isNonNull = (dynarr != NULL);
    bool isCapacitySet = (array_capacity(dynarr) == capacity * 2);
    bool isSizeVerified = (array_size(dynarr) == size);
    array_destroy(dynarr,test_destroy_int);
    print_test_result("test_dynamicarray_append_handles_overflows",isNonNull && isCapacitySet && isSizeVerified && appended_right);
}

static void test_dynamicarray_append_handles_null_array(void){
    int *temp = &(int){5};
    print_test_result("test_dynamicarray_append_handles_null_array",!array_append(NULL,temp));
}

static void test_dynamicarray_append_handles_invalid_data(void){
    DynamicArray *dynarr = array_reserve(5);
    require_test_setup(dynarr != NULL);
    print_test_result("test_dynamicarray_append_handles_invalid_data",!array_append(dynarr,NULL) && array_size(dynarr) == 0);
    array_destroy(dynarr,NULL);
}


static void test_dynamicarray_insert_inserts_at_0_index(void){
    size_t capacity = 5; size_t size = 10;
    DynamicArray *dynarr = array_reserve(capacity);
    require_test_setup(dynarr != NULL);
    bool appended_right = true;
    for (size_t n = 0; n < size; n++){
        int *tempPtr = malloc(sizeof(*tempPtr));
        require_test_setup(tempPtr != NULL);
        *tempPtr = (int)n;
        if (!array_insert(dynarr,0,tempPtr)){
            free(tempPtr);
            appended_right = false;
            break;
        }
    }
    bool isNonNull = (dynarr != NULL);
    bool isCapacitySet = (array_capacity(dynarr) == capacity * 2);
    bool isSizeVerified = (array_size(dynarr) == size);
    const int *first = array_get(dynarr,0);
    bool isInsertedAt0Correct = (first != NULL && *first == 9);
    array_destroy(dynarr,test_destroy_int);
    print_test_result("test_dynamicarray_insert_inserts_at_0_index",isNonNull && isCapacitySet && isSizeVerified && appended_right && isInsertedAt0Correct);
}

static void test_dynamicarray_insert_inserts_at_mid_array(void){
    size_t capacity = 5; size_t size = 5;
    DynamicArray *dynarr = array_reserve(capacity);
    require_test_setup(dynarr != NULL);
    int *tempPtr = &(int){5};
    for (size_t n = 0; n < size; n++){
        require_test_setup(array_append(dynarr,tempPtr));
    }
    int *tempPtr2 = &(int){5000};
    bool inserted_right = array_insert(dynarr,2,tempPtr2);
    bool isNonNull = (dynarr != NULL);
    bool isCapacitySet = (array_capacity(dynarr) == capacity*2);
    bool isSizeVerified = (array_size(dynarr) == size+1);
    bool isInsertedAtMiddleCorrect = ((int*) array_get(dynarr,2) == tempPtr2);
    array_destroy(dynarr,NULL);
    print_test_result("test_dynamicarray_insert_inserts_at_mid_array",isNonNull && isCapacitySet && isSizeVerified && inserted_right && isInsertedAtMiddleCorrect);
}

static void test_dynamicarray_insert_inserts_at_last_index(void){
    size_t capacity = 5; size_t size = 5;
    DynamicArray *dynarr = array_reserve(capacity);
    require_test_setup(dynarr != NULL);
    int *tempPtr = &(int){5};
    for (size_t n = 0; n < size; n++){
        require_test_setup(array_append(dynarr,tempPtr));
    }
    int *tempPtr2 = &(int){5000};
    bool inserted_right = array_insert(dynarr,5,tempPtr2);
    bool isNonNull = (dynarr != NULL);
    bool isCapacitySet = (array_capacity(dynarr) == capacity*2);
    bool isSizeVerified = (array_size(dynarr) == size+1);
    bool isInsertedAtLastCorrect = ((int*) array_get(dynarr,5) == tempPtr2);
    array_destroy(dynarr,NULL);
    print_test_result("test_dynamicarray_insert_inserts_at_last_index",isNonNull && isCapacitySet && isSizeVerified && inserted_right && isInsertedAtLastCorrect);
}

static void test_dynamicarray_insert_handles_overflows(void){
    size_t capacity = 5; size_t size = 10;
    DynamicArray *dynarr = array_reserve(capacity);
    require_test_setup(dynarr != NULL);
    bool appended_right = true;
    for (size_t n = 0; n < size; n++){
        int *tempPtr = malloc(sizeof(*tempPtr));
        require_test_setup(tempPtr != NULL);
        *tempPtr = (int)n;
        if (!array_insert(dynarr,0,tempPtr)){
            free(tempPtr);
            appended_right = false;
            break;
        }
    }
    bool isNonNull = (dynarr != NULL);
    bool isCapacitySet = (array_capacity(dynarr) == capacity * 2);
    bool isSizeVerified = (array_size(dynarr) == size);
    array_destroy(dynarr,test_destroy_int);
    print_test_result("test_dynamicarray_insert_handles_overflows",isNonNull && isCapacitySet && isSizeVerified && appended_right);
}

static void test_dynamicarray_insert_handles_null_array(void){
    int *temp = &(int){5};
    print_test_result("test_dynamicarray_insert_handles_null_array",!array_insert(NULL,0,temp));
}

static void test_dynamicarray_insert_handles_invalid_data(void){
    DynamicArray *dynarr = array_reserve(5);
    require_test_setup(dynarr != NULL);
    print_test_result("test_dynamicarray_insert_handles_invalid_data",!array_insert(dynarr,0,NULL) && array_size(dynarr) == 0);
    array_destroy(dynarr,NULL);
}

static void test_dynamicarray_insert_out_of_range(void){
    size_t capacity = 5; size_t size = 10;
    DynamicArray *dynarr = array_reserve(capacity);
    require_test_setup(dynarr != NULL);
    bool handled_right = true;
    int values[10] = {0,1,2,3,4,5,6,7,8,9};
    for (size_t n = 0; n < size; n++){
        handled_right = !array_insert(dynarr,100,&values[n]) && handled_right;
    }
    int temp = 100;
    handled_right = !array_insert(dynarr,SIZE_MAX,&temp) && handled_right;
    bool isNonNull = (dynarr != NULL);
    bool isCapacitySet = (array_capacity(dynarr) == capacity);
    bool isSizeVerified = (array_size(dynarr) == 0);
    array_destroy(dynarr,NULL);
    print_test_result("test_dynamicarray_insert_out_of_range",isNonNull && isCapacitySet && isSizeVerified && handled_right);
}

/* ============================================================
   Access and Replacement
   ============================================================ */

void array_get_returns_valid_range_and_borrows_only(void){
    DynamicArray *dynr = array_reserve(10);
    require_test_setup(dynr != NULL);
    for (size_t n = 0; n < 10; n++){
        int *tempPtr = malloc(sizeof(*tempPtr));
        require_test_setup(tempPtr != NULL);
        *tempPtr = (int)n;
        require_test_setup(array_append(dynr,tempPtr));
    }
    bool isNonNull = (dynr != NULL);
    const int *first = array_get(dynr,0);
    bool isgetValid0 = (first != NULL && *first == 0);
    bool isDataOnlyBorrowed = (array_size(dynr) == 10);
    const int *last = array_get(dynr,9);
    bool isgetValidLast = (last != NULL && *last == 9);
    print_test_result("array_get_returns_valid_range_and_borrows_only",isNonNull && isgetValid0 && isDataOnlyBorrowed && isgetValidLast);
    array_destroy(dynr,test_destroy_int);
}

void array_get_returns_NULL_when_array_is_NULL(void){
    print_test_result("array_get_returns_NULL_when_array_is_NULL",array_get(NULL,0) == NULL);
}

void array_get_returns_NULL_when_index_out_of_valid_range(void){
    DynamicArray *dynr = array_create();
    require_test_setup(dynr != NULL);
    require_test_setup(array_append(dynr,"as"));
    print_test_result("array_get_returns_NULL_when_index_out_of_valid_range",array_get(dynr,1) == NULL && array_get(dynr,10) == NULL && array_get(dynr,SIZE_MAX) == NULL);
    array_destroy(dynr,NULL);
}


void array_set_succeeds(void){
    destroy_count = 0;
    size_t capacity = 5; size_t size = 5;
    DynamicArray *dynarr = array_reserve(capacity);
    require_test_setup(dynarr != NULL);
    for (size_t n = 0; n < size; n++){
        int *tempPtr = malloc(sizeof(*tempPtr));
        require_test_setup(tempPtr != NULL);
        *tempPtr = (int)n;
        require_test_setup(array_append(dynarr,tempPtr));
    }
    bool isNonNull = (dynarr != NULL);
    int *replacement0 = malloc(sizeof(*replacement0));
    int *replacement4 = malloc(sizeof(*replacement4));
    require_test_setup(replacement0 != NULL && replacement4 != NULL);
    *replacement0 = 100;
    *replacement4 = 400;
    bool isSetWorksAccordinglyWithNonNullArray = array_set(dynarr,0,replacement0,test_destroy_int);
    bool isSetWorksAccordinglyWithNonNullArray2 = array_set(dynarr,4,replacement4,test_destroy_int);
    bool arraySetDestroysOldObjectsWithNonNullDestructor = destroy_count == 2;
    bool verifications = array_get(dynarr,0) == replacement0 && array_get(dynarr,4) == replacement4 && array_size(dynarr) == size && array_capacity(dynarr) == capacity;
    
    bool isSetWorksAccordinglyWithAPIContractWhenSamePointerPassedIn = false;
    if (isSetWorksAccordinglyWithNonNullArray && array_get(dynarr,0) == replacement0){
        bool samePointerResult = array_set(dynarr,0,replacement0,test_destroy_int);
        isSetWorksAccordinglyWithAPIContractWhenSamePointerPassedIn = samePointerResult && destroy_count == 2 && array_get(dynarr,0) == replacement0;
    }
    if (!isSetWorksAccordinglyWithNonNullArray) free(replacement0);
    if (!isSetWorksAccordinglyWithNonNullArray2) free(replacement4);

    
    array_destroy(dynarr,test_destroy_int);
    print_test_result("array_set_succeeds",isNonNull 
        && isSetWorksAccordinglyWithNonNullArray 
        && arraySetDestroysOldObjectsWithNonNullDestructor
        && isSetWorksAccordinglyWithAPIContractWhenSamePointerPassedIn
        && isSetWorksAccordinglyWithNonNullArray2 && verifications);
    destroy_count = 0;
}

void array_set_fails_when_arrayIsNull_newDataIsInvalid_indexIsInvalid(void){
    size_t capacity = 5; size_t size = 5;
    DynamicArray *dynarr = array_reserve(capacity);
    require_test_setup(dynarr != NULL);
    for (size_t n = 0; n < size; n++){
        int *tempPtr = malloc(sizeof(*tempPtr));
        require_test_setup(tempPtr != NULL);
        *tempPtr = (int)n;
        require_test_setup(array_append(dynarr,tempPtr));
    }

    int nullTestValue = 10;
    bool nullTest = !array_set(NULL,0,&nullTestValue,NULL);

    bool invalidNewDataTest = array_set(dynarr,0,NULL,NULL) == false;

    int *tempPtr100 = malloc(sizeof(*tempPtr100));
    require_test_setup(tempPtr100 != NULL);
    *tempPtr100 = 1000;
    bool indexInvalidTest = array_set(dynarr,SIZE_MAX,tempPtr100,test_destroy_int) == false;
    bool indexInvalidTest2 = array_set(dynarr,1000,tempPtr100,test_destroy_int) == false;
    if (indexInvalidTest && indexInvalidTest2) free(tempPtr100);

    array_destroy(dynarr,test_destroy_int);

    print_test_result("array_set_fails_when_arrayIsNull_newDataIsInvalid_indexIsInvalid", nullTest
        && invalidNewDataTest 
        && indexInvalidTest
        && indexInvalidTest2);
}


/* ============================================================
   Removal
   ============================================================ */

void array_remove_last_succeeds_as_intended(void){
    DynamicArray *dynr = array_reserve(10);
    require_test_setup(dynr != NULL);
    int *tempPtr = malloc(sizeof(*tempPtr));
    require_test_setup(tempPtr != NULL);
    *tempPtr = 100;
    require_test_setup(array_append(dynr,tempPtr));
    void *tempData = array_remove_last(dynr);
    bool isDataRemovedCorrect1 = ((int*) tempData == tempPtr);
    free(tempData);
    bool doesSucceedsWhen1SizedArray = (array_size(dynr) == 0);
    for (size_t n = 0; n < 10; n++){
        int *tempPtr = malloc(sizeof(*tempPtr));
        require_test_setup(tempPtr != NULL);
        *tempPtr = (int)n;
        require_test_setup(array_append(dynr,tempPtr));
    }
    bool isNonNull = (dynr != NULL);
    void *data = array_remove_last(dynr);
    bool isDataRemovedCorrect2 = (data != NULL && *(const int*) data == 9);
    bool removeLastNElementsSucceed = (data != NULL && array_size(dynr) == 9);
    print_test_result("array_remove_last_succeeds_as_intended", 
        isNonNull
        && isDataRemovedCorrect1
        && isDataRemovedCorrect2
        && doesSucceedsWhen1SizedArray 
        && removeLastNElementsSucceed);
    free(data);
    array_destroy(dynr,test_destroy_int);
}

void array_remove_last_handles_NULL_empty_array_inputs(void){
    DynamicArray *dynarr = array_reserve(10);
    require_test_setup(dynarr != NULL);
    print_test_result("array_remove_last_handles_NULL_empty_array_inputs", array_remove_last(NULL) == NULL && array_remove_last(dynarr) == NULL);
    array_destroy(dynarr,NULL);
}

void array_remove_first_succeeds_as_intended(void){
    DynamicArray *dynr = array_reserve(10);
    require_test_setup(dynr != NULL);
    int *tempPtr = malloc(sizeof(*tempPtr));
    require_test_setup(tempPtr != NULL);
    *tempPtr = 100;
    require_test_setup(array_append(dynr,tempPtr));
    void *tempData = array_remove_first(dynr);
    bool isDataRemovedCorrect1 = ((int*) tempData == tempPtr);
    free(tempData);
    bool doesSucceedsWhen1SizedArray = (array_size(dynr) == 0);
    for (size_t n = 0; n < 10; n++){
        int *tempPtr = malloc(sizeof(*tempPtr));
        require_test_setup(tempPtr != NULL);
        *tempPtr = (int)n;
        require_test_setup(array_append(dynr,tempPtr));
    }
    bool isNonNull = (dynr != NULL);
    void *data = array_remove_first(dynr);
    bool isDataRemovedCorrect2 = (data != NULL && *(const int*) data == 0);
    const int *shifted = array_get(dynr,0);
    bool isShiftingWorked = (shifted != NULL && *shifted == 1);
    bool removeLastNElementsSucceed = (data != NULL && array_size(dynr) == 9);
    print_test_result("array_remove_first_succeeds_as_intended", 
        isNonNull
        && isDataRemovedCorrect1
        && isDataRemovedCorrect2
        && isShiftingWorked
        && doesSucceedsWhen1SizedArray 
        && removeLastNElementsSucceed);
    free(data);
    array_destroy(dynr,test_destroy_int);
}

void array_remove_first_handles_NULL_empty_array_inputs(void){
    DynamicArray *dynarr = array_reserve(10);
    require_test_setup(dynarr != NULL);
    print_test_result("array_remove_first_handles_NULL_empty_array_inputs", array_remove_first(NULL) == NULL && array_remove_first(dynarr) == NULL);
    array_destroy(dynarr,NULL);
}


void array_remove_at_succeeds_at_valid_ranges(void){
    DynamicArray *dynr = array_reserve(10);
    require_test_setup(dynr != NULL);
    int *tempPtr = malloc(sizeof(*tempPtr));
    require_test_setup(tempPtr != NULL);
    *tempPtr = 100;
    require_test_setup(array_append(dynr,tempPtr));
    void *tempData = array_remove_at(dynr,0);
    bool isDataRemovedCorrectlyMimicAsIfRemoveAtFirstIndex = ((int*) tempData == tempPtr);
    free(tempData);
    bool doesSucceedsWhen1SizedArray = (array_size(dynr) == 0);
    for (size_t n = 0; n < 10; n++){
        int *tempPtr = malloc(sizeof(*tempPtr));
        require_test_setup(tempPtr != NULL);
        *tempPtr = (int)n;
        require_test_setup(array_append(dynr,tempPtr));
    }
    bool isNonNull = (dynr != NULL);
    void *data = array_remove_at(dynr,9);
    bool isDataRemovedCorrectlyMimicAsIfRemoveAtLastIndex = (data != NULL && *(const int*) data == 9);
    void *data2 = array_remove_at(dynr,5);
    bool isDataRemovedCorrectlyMimicAsIfRemoveAtNthIndex = (data2 != NULL && *(const int*) data2 == 5);
    const int *shifted = array_get(dynr,5);
    bool isShiftingWorked = (shifted != NULL && *shifted == 6);
    bool removeLastNElementsSucceed = (data != NULL && data2 != NULL && array_size(dynr) == 8);
    print_test_result("array_remove_at_succeeds_at_valid_ranges", 
        isNonNull
        && isDataRemovedCorrectlyMimicAsIfRemoveAtFirstIndex
        && isDataRemovedCorrectlyMimicAsIfRemoveAtLastIndex
        && isDataRemovedCorrectlyMimicAsIfRemoveAtNthIndex
        && isShiftingWorked
        && doesSucceedsWhen1SizedArray 
        && removeLastNElementsSucceed);
    free(data);
    free(data2);
    array_destroy(dynr,test_destroy_int);
}


void array_remove_at_handles_invalid_ranges(void){
    size_t capacity = 10; size_t size = 5;
    DynamicArray *dynarr = array_reserve(capacity);
    require_test_setup(dynarr != NULL);
    int values[] = {1,2,3,4,5};
    for (size_t n = 0; n < size; n++){
        require_test_setup(array_append(dynarr,&values[n]));
    }

    size_t invalidIndices[] = {size, size + 1, capacity - 1, capacity, SIZE_MAX};
    bool handled_right = true;
    for (size_t n = 0; n < sizeof(invalidIndices) / sizeof(invalidIndices[0]); n++){
        void *data = array_remove_at(dynarr,invalidIndices[n]);
        bool isUnchanged = array_size(dynarr) == size && array_capacity(dynarr) == capacity;
        for (size_t i = 0; i < size; i++){
            isUnchanged = (array_get(dynarr,i) == &values[i]) && isUnchanged;
        }
        handled_right = (data == NULL) && isUnchanged && handled_right;
    }

    print_test_result("array_remove_at_handles_invalid_ranges",handled_right);
    array_destroy(dynarr,NULL);
}


void array_remove_at_handles_invalid_array(void){
    DynamicArray *dynarr = array_reserve(10);
    require_test_setup(dynarr != NULL);
    print_test_result("array_remove_at_handles_invalid_array", array_remove_at(NULL,0) == NULL && array_remove_at(dynarr,0) == NULL);
    array_destroy(dynarr,NULL);
}

/* ============================================================
   Observation
   ============================================================ */

static void test_dynamicarray_size(void){
    size_t capacity = 5; size_t size = 10;
    DynamicArray *dynr = array_reserve(capacity);
    require_test_setup(dynr != NULL);
    bool isSizeVerified0 = (array_size(dynr) == 0);
    for (size_t n = 0; n < size; n++){
        int *tempPtr = malloc(sizeof(*tempPtr));
        require_test_setup(tempPtr != NULL);
        *tempPtr = (int)n;
        require_test_setup(array_append(dynr,tempPtr));
    }
    bool isSizeVerified1 = (array_size(dynr) == size);
    array_destroy(dynr,test_destroy_int);
    print_test_result("test_dynamicarray_size",isSizeVerified0 && isSizeVerified1);
}

static void test_dynamicarray_capacity(void){
    DynamicArray *dynr = array_create();
    require_test_setup(dynr != NULL);
    bool isCapacityVerified0 = (array_capacity(dynr) == 0);
    array_destroy(dynr,NULL);
    DynamicArray *dynr1 = array_reserve(10);
    require_test_setup(dynr1 != NULL);
    bool isCapacityVerified1 = (array_capacity(dynr1) == 10);
    array_destroy(dynr1,NULL);
    print_test_result("test_dynamicarray_capacity",isCapacityVerified0 && isCapacityVerified1);
}

static void test_dynamicarray_is_empty(void){
    DynamicArray *dynr = array_create();
    require_test_setup(dynr != NULL);
    print_test_result("test_dynamicarray_is_empty",array_is_empty(dynr) && array_is_empty(NULL));
    array_destroy(dynr,NULL);
}


/* ============================================================
   Lifetime Management
   ============================================================ */

static void test_dynamicarray_destroy_functions_as_intended(void){
    DynamicArray *dynr = array_reserve(5);
    require_test_setup(dynr != NULL);
    int *a = malloc(sizeof(*a));
    require_test_setup(a != NULL);
    int *b = malloc(sizeof(*b));
    require_test_setup(b != NULL);
    int *c = malloc(sizeof(*c));
    require_test_setup(c != NULL);
    *a = 5;*b = 10;*c = 15;
    require_test_setup(array_append(dynr,a));
    require_test_setup(array_append(dynr,b));
    require_test_setup(array_append(dynr,c));

    destroy_count = 0;
    array_destroy(dynr,test_destroy_int);
    print_test_result("test_dynamicarray_destroy_functions_as_intended",destroy_count == 3);
    // reset destroy count for future use
    destroy_count = 0;
}

static void test_dynamicarray_destroy_handles_null_array(void){
    array_destroy(NULL,NULL);
    print_test_result("test_dynamicarray_destroy_handles_null_array",true);
}

static void test_dynamicarray_destroy_handles_non_freeable_memory(void){
    DynamicArray *dynr = array_reserve(5);    
    require_test_setup(dynr != NULL);
    char *a = "123";
    char *b = "name";
    char *c = "c is good";
    
    require_test_setup(array_append(dynr,a));
    require_test_setup(array_append(dynr,b));
    require_test_setup(array_append(dynr,c));

    array_destroy(dynr,NULL);// (array,NULL) as string literals have static storage duration.
    // reset destroy count for future use
    destroy_count = 0;

    print_test_result("test_dynamicarray_destroy_handles_non_freeable_memory",true);
} 

static void test_dynamicarray_clear_destroys_elements_and_preserves_array(void){
    DynamicArray *dynr = array_reserve(5);    
    require_test_setup(dynr != NULL);
    int *a = malloc(sizeof(*a));
    require_test_setup(a != NULL);
    int *b = malloc(sizeof(*b));
    require_test_setup(b != NULL);
    int *c = malloc(sizeof(*c));
    require_test_setup(c != NULL);
    *a = 5;*b = 10;*c = 15;
    require_test_setup(array_append(dynr,a));
    require_test_setup(array_append(dynr,b));
    require_test_setup(array_append(dynr,c));

    destroy_count = 0;
    array_clear(dynr,test_destroy_int);
    print_test_result("test_dynamicarray_clear_destroys_elements_and_preserves_array",destroy_count == 3 && array_capacity(dynr) == 5 && array_size(dynr) == 0 && array_is_empty(dynr));
    array_destroy(dynr,NULL); // as empty array dont forget to free memory allocated
    // reset destroy count for future use
    destroy_count = 0;
}

static void test_dynamicarray_clear_keeps_array_capacity(void){
    DynamicArray *dynr = array_reserve(5);    
    require_test_setup(dynr != NULL);
    int *a = malloc(sizeof(*a));
    require_test_setup(a != NULL);
    int *b = malloc(sizeof(*b));
    require_test_setup(b != NULL);
    int *c = malloc(sizeof(*c));
    require_test_setup(c != NULL);
    *a = 5;*b = 10;*c = 15;
    require_test_setup(array_append(dynr,a));
    require_test_setup(array_append(dynr,b));
    require_test_setup(array_append(dynr,c));

    array_clear(dynr,test_destroy_int);
    print_test_result("test_dynamicarray_clear_keeps_array_capacity",array_capacity(dynr) == 5 && array_size(dynr) == 0 && array_is_empty(dynr));
    array_destroy(dynr,NULL); // as empty array dont forget to free memory allocated
    // reset destroy count for future use
    destroy_count = 0;
    
}

static void test_dynamicarray_clear_handles_non_freeable_memory(void){
    DynamicArray *dynr = array_reserve(5);    
    require_test_setup(dynr != NULL);
    char *a = "test1";
    char *b = "test2";
    char *c = "test3";
    require_test_setup(array_append(dynr,a));
    require_test_setup(array_append(dynr,b));
    require_test_setup(array_append(dynr,c));

    array_clear(dynr,NULL); // as string literals have static storage duration.
    print_test_result("test_dynamicarray_clear_handles_non_freeable_memory",array_capacity(dynr) == 5 && array_size(dynr) == 0 && array_is_empty(dynr));
    array_destroy(dynr,NULL); // as empty array dont forget to free memory allocated
    // reset destroy count for future use
    destroy_count = 0;
}


/* ============================================================
   Debugging
   ============================================================ */
static size_t print_count = 0;
static void test_print_int(const void *data){
    printf("%d",*(const int *)data);
    print_count++;
}

static void test_dynamicarray_print_populated_array(void){
    size_t size = 5;
    DynamicArray *dynarr = array_reserve(size);
    require_test_setup(dynarr != NULL);
    int values[] = {1,2,3,4,5};
    for (size_t n = 0; n < 5;n++){
        require_test_setup(array_append(dynarr,&values[n]));
    }
    printf("Expected: [1, 2, 3, 4, 5]\n");
    printf("Actual: ");

    print_count = 0;

    array_print(dynarr,test_print_int);

    array_destroy(dynarr, NULL);

    print_test_result("test_dynamicarray_print_populated_array",print_count == 5);
}

static void test_dynamicarray_print_empty_array(void){
    DynamicArray *dynarr = array_create();
    require_test_setup(dynarr != NULL);
    printf("Expected: []\n");
    printf("Actual: ");

    print_count = 0;

    array_print(dynarr,test_print_int);

    array_destroy(dynarr, NULL);

    print_test_result("test_dynamicarray_print_empty_array",print_count == 0);
}

static void test_dynamicarray_print_handles_null_array(void){
    printf("Expected: [NULL ARRAY]\n");
    printf("Actual: ");

    print_count = 0;

    array_print(NULL,test_print_int);

    print_test_result("test_dynamicarray_print_handles_null_array",print_count == 0);
}

static void test_dynamicarray_print_handles_null_callback(void){
    size_t size = 5;
    DynamicArray *dynarr = array_reserve(size);
    require_test_setup(dynarr != NULL);
    int values[] = {1,2,3,4,5};
    for (size_t n = 0; n < 5;n++){
        require_test_setup(array_append(dynarr,&values[n]));
    }
    printf("Expected: INVALID/NULL PRINTFUNC\n");
    printf("Actual: ");

    print_count = 0;

    array_print(dynarr,NULL);

    array_destroy(dynarr, NULL);

    print_test_result("test_dynamicarray_print_handles_null_callback",print_count == 0);
}

static void test_dynamicarray_print_preserves_array(void){
    size_t size = 5;
    DynamicArray *dynarr = array_reserve(size);
    require_test_setup(dynarr != NULL);
    int values[] = {1,2,3,4,5};
    for (size_t n = 0; n < 5;n++){
        require_test_setup(array_append(dynarr,&values[n]));
    }
    printf("Expected: [1, 2, 3, 4, 5]\n");
    printf("Actual: ");

    print_count = 0;

    array_print(dynarr,test_print_int);

    print_test_result("test_dynamicarray_print_preserves_array",print_count == 5 && array_size(dynarr) == 5 && array_capacity(dynarr) == 5);

    array_destroy(dynarr, NULL);
}

static void test_dynamicarray_print_single_element(void){
    size_t capacity = 5;
    DynamicArray *dynarr = array_reserve(capacity);
    require_test_setup(dynarr != NULL);
    int value = 1;
    require_test_setup(array_append(dynarr,&value));
    printf("Expected: [1]\n");
    printf("Actual: ");

    print_count = 0;

    array_print(dynarr,test_print_int);

    print_test_result("test_dynamicarray_print_single_element",print_count == 1 && array_size(dynarr) == 1 && array_capacity(dynarr) == 5);

    array_destroy(dynarr, NULL);
}

void dynamicarray_main(void){
    printf("\n========================================\n");
    printf("           STARTING DYNAMICARRAY TESTS\n");
    printf("========================================\n\n");

    test_dynamicarray_create_functions_when_memory_is_available();
    test_dynamicarray_reserve_functions_intended();

    test_dynamicarray_append_works_as_intended();
    test_dynamicarray_append_handles_overflows();
    test_dynamicarray_append_handles_null_array();
    test_dynamicarray_append_handles_invalid_data();


    test_dynamicarray_insert_inserts_at_0_index();
    test_dynamicarray_insert_inserts_at_mid_array();
    test_dynamicarray_insert_inserts_at_last_index();
    test_dynamicarray_insert_handles_overflows();
    test_dynamicarray_insert_handles_null_array();
    test_dynamicarray_insert_handles_invalid_data();
    test_dynamicarray_insert_out_of_range();


    array_get_returns_valid_range_and_borrows_only();
    array_get_returns_NULL_when_array_is_NULL();
    array_get_returns_NULL_when_index_out_of_valid_range();

    array_set_succeeds();
    array_set_fails_when_arrayIsNull_newDataIsInvalid_indexIsInvalid();

    array_remove_last_succeeds_as_intended();
    array_remove_last_handles_NULL_empty_array_inputs();
    array_remove_first_succeeds_as_intended();
    array_remove_first_handles_NULL_empty_array_inputs();
    array_remove_at_succeeds_at_valid_ranges();
    array_remove_at_handles_invalid_ranges();
    array_remove_at_handles_invalid_array();


    test_dynamicarray_size();
    test_dynamicarray_capacity();
    test_dynamicarray_is_empty();

    test_dynamicarray_destroy_functions_as_intended();
    test_dynamicarray_destroy_handles_null_array();
    test_dynamicarray_destroy_handles_non_freeable_memory();
    test_dynamicarray_clear_destroys_elements_and_preserves_array();
    test_dynamicarray_clear_keeps_array_capacity();
    test_dynamicarray_clear_handles_non_freeable_memory();


    test_dynamicarray_print_populated_array();
    test_dynamicarray_print_empty_array();
    test_dynamicarray_print_handles_null_array();
    test_dynamicarray_print_handles_null_callback();
    test_dynamicarray_print_preserves_array();
    test_dynamicarray_print_single_element();

    
    printf("\n========================================\n");
    printf("            DYNAMICARRAY TESTS FINISHED\n");
    printf("========================================\n\n");
}