#include<iostream>
using namespace std;

typedef int ElemType;

//十字链表节点结构
typedef struct OLNode{
    int i,j;    //该元素的行、列下标
    ElemType e; //该元素的值
    struct OLNode *next,*cnext; //该非零元素所在行表和列表的后继链域 
}OLNode,*OLink;

//十字链表结构
/*指针通常可以当作动态数组使用，比如int *a;a=new int[5]，a既是指针也能当成数组来用，a[0]~a[4]
OLink就是定义指针，再加上*，那就是指针的指针，也就是说，rhead指向一个数组，
数组的每一个元素又是一个指针，指向一个数组，相当于rhead指向由所有行表头指针构成的数组*/
typedef struct{
    //OLink *rhead等价于struct OLNode **rhead;
    OLink *rhead,*chead;    //行和列链表表头指针向量基址在建立存储结构时分配
    int m,n,t;      //稀疏矩阵的行数、列数和非零元素个数
}CrossList; //十字链表类型