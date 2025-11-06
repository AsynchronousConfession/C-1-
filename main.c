#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int* data;//指向动态分配数组的指针,本处指针的用处就是将数组存储区域独立出结构体，因此本处位置只存储了一串定长的地址
    int size;//当前数组中实际存储的元素个数
    int capacity;//数组的总容量（最多能存储的元素个数）
} DynamicArray;

// 创建动态数组//本代码中，调用该函数，先分配3个int大小的地址
DynamicArray* create_array(int initial_capacity) {
    DynamicArray* arr = (DynamicArray*)malloc(sizeof(DynamicArray));//先为结构体分配地址
    arr->data = (int*)calloc(initial_capacity, sizeof(int));//后为结构体成员arr->data分配地址
    arr->size = 0;
    arr->capacity = initial_capacity;
    return arr;
}

// 添加元素
void add_element(DynamicArray* arr, int value) {
    if (arr->size >= arr->capacity) {
        //当实际个数大于总容量时，要进行扩容
        int new_capacity = arr->capacity * 2;
        int* new_data = (int*)realloc(arr->data, new_capacity * sizeof(int));
        if (new_data == NULL) {
            printf("内存分配失败！\n");
            return;
        }
        arr->data = new_data;
        arr->capacity = new_capacity;
        printf("数组已扩容至 %d\n", new_capacity);
    }
    arr->data[arr->size] = value;//在数组末尾添加新元素
    arr->size++;// 增加元素计数
}

// 打印数组
void print_array(const DynamicArray* arr) {//其中const的用处是保护arr使其无法被修改
    printf("数组元素[大小=%d, 容量=%d]: ", arr->size, arr->capacity);
    for (int i = 0; i < arr->size; i++) {
        printf("%d ", arr->data[i]);
    }
    printf("\n");
}

// 销毁数组
void destroy_array(DynamicArray* arr) {
    //内存释放顺序：必须先释放data指向的内存，再释放结构体内存
    free(arr->data);
    free(arr);
}

int main() {
    DynamicArray* arr = create_array(3);  // 初始容量为3

    printf("动态数组演示\n");

    // 添加元素测试自动扩容
    for (int i = 1; i <= 10; i++) {
        add_element(arr, i * 10);
        print_array(arr);
    }

    destroy_array(arr);
    return 0;
}
