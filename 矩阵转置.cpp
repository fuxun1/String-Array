#include <iostream>
using namespace std;

#define MAX 10   //定义最大行列数

typedef int ElemType;

//矩阵转置函数：将m×n矩阵M转置为n×m矩阵T
//先遍历行数还是列数都一样
void transpose(ElemType M[MAX][MAX], ElemType T[MAX][MAX], int m, int n) {
    for (int col = 0; col < n; col++) {
        for (int row = 0; row < m; row++) {
            T[col][row] = M[row][col];
        }
    }
}

int main() {
    ElemType M[MAX][MAX], T[MAX][MAX];
    int m, n;

    cout<<"请输入矩阵的行数m和列数n: ";
    cin>>m>>n;

    cout<<"请输入矩阵M("<<m<<"x"<<n<<")的元素："<< endl;
    for (int i = 0; i < m; i++) {
        for (int j = 0; j < n; j++) {
            cin>>M[i][j];
        }
    }

    //调用转置函数
    transpose(M, T, m, n);

    cout <<"转置后的矩阵T("<<n<<"x"<<m<<")：" <<endl;
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            cout << T[i][j] << " ";
        }
        cout<<endl;
    }

    return 0;
}
