#include<iostream>
using namespace std;

const int MAXSIZE=1000;
typedef int ElemType;

//非零元素存储结构
typedef struct{
    int i,j;    //非零元素的行标和列下标
    ElemType e; //非零元素的值
}Triple;

//三元组顺序表存储结构
//每一个data[i]（除data[0]之外）是含三个元素的自定义类型Triple
typedef struct{
    Triple data[MAXSIZE+1]; //data[0]未用
    int mu,nu,tu;   //矩阵的行数、列数和非零元个数
}TsMatrix;