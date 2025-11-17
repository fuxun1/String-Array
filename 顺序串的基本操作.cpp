#include<iostream>
#include<string.h>

using namespace std;
#define MAXLEN 255
#define OK 1
#define ERROR 0

//顺序串的数据结构
typedef struct {
    char ch[MAXLEN+1];  //存储字符串的一维数组
    int length;     //串的当前长度(数据元素个数)
}SString;

//操作1：求串长
int StrLength(SString S) {
    return S.length;
}

//操作2：
//将普通的C字符串chars（以\0结束的字符数组）赋值给串T，使T成为与chars内容相同的串
int StrAssign(SString &T, char chars[]) {
    int i = 0;
    T.length = 0;
    // 若 chars 是空串
    if (chars[0] == '\0') {
        T.length = 0;
        return 1;
    }
    while (chars[i] != '\0') {
        T.ch[i + 1] = chars[i];  // SString从1开始存字符！
        i++;
    }
    T.length = i; // 设置长度
    return 1;
}

//操作3：串复制(由串S复制得串T)
int StrCopy(SString &T, SString S) {
    for (int i = 1; i <= S.length; i++) {
        T.ch[i] = S.ch[i];
    }
    T.length = S.length;
    return 1;
}

//操作4：判断空串
bool StrEmpty(SString S) {
    if (S.length == 0)
        return true;   // 空串
    else
        return false;   // 非空
}

//操作5：串比较大小(返回值>0则S>T...)
int StrCompare(SString S, SString T) {
    int i;
    for (i = 1; i <= S.length && i <= T.length; i++) {
        if (S.ch[i] != T.ch[i])
            return S.ch[i] - T.ch[i];  // 字符ASCII差值
    }
    return S.length - T.length;  // 前面都相同，长度决定大小
}

//操作6：连接两个串(用T返回)
int Concat(SString &T, SString S1, SString S2) {
    int i;
    // 情况1：未超长
    if (S1.length + S2.length <= MAXLEN) {
        for (i = 1; i <= S1.length; i++)
            T.ch[i] = S1.ch[i];

        for (i = 1; i <= S2.length; ++i)
            T.ch[S1.length + i] = S2.ch[i];
        T.length = S1.length + S2.length;
        return 1;   //表示未截断
    }
    // 情况2：超长，需要截断
    for (i = 1; i <= S1.length; i++)
        T.ch[i] = S1.ch[i];
    int rest = MAXLEN - S1.length;  //S2能复制的字符数
    for (i = 1; i <= rest; i++)
        T.ch[S1.length + i] = S2.ch[i];
    T.length = MAXLEN;
    return 0;  // 表示截断
}

//操作7：
//求子串(用Sub返回串S从第pos个字符开始长度为len的子串)
int SubString(SString &Sub, SString S, int pos, int len) {
    //从第pos个字符开始取len个(第pos个也包含在内)，所以取到第pos+len-1个字符
    if (pos + len - 1 > S.length) return 0; //条件判断
    for (int i = 1; i <= len; i++)
        Sub.ch[i] = S.ch[pos + i - 1];
    Sub.length = len;
    return 1;
}

//操作8：串的模式匹配算法--BF算法
//从第pos个字符开始，在主串S中查找子串T并返回其首元素的位置
int Index_BF(SString S,SString T,int pos){
    int i=pos,j=1;
    while(i<=S.length&&j<=T.length){
        if(S.ch[i]==T.ch[j]){
            i++;
            j++;
        }else if(S.ch[i]!=T.ch[j]){
            //回溯（关键步骤）
            i=i-j+2;    //i和j都走了(j-1)步，i先返回起点再+1，从下一个字符开始重新和T匹配，i-(j-1)+1=i-j+2
            j=1;
        }

    }
    //匹配成功的结束条件
    //因为匹配失败j就会重新从1开始，所以如果j能一直走下去到达T.length+1，则一定匹配成功了
    if(j>T.length){
        return (i-T.length);
    }else{
        return 0;   //意味着匹配失败
    }
}

//操作9：删除串S的第pos个字符起长度为len的子串
int StrDelete(SString &S,int pos,int len){
    if(pos<1||pos>S.length-len+1||len<0||pos>S.length)return ERROR;
    //关键是要理清下标间的关系，待删除子串之后的第一个元素位置为pos+len;
    //要删len个元素，就是把后面的所有元素前移覆盖住待删除元素
    for(int i=pos+len;i<=S.length;i++){
        S.ch[i-len]=S.ch[i];
    }
    S.length-=len;
    return OK;
}

//操作10：在串S的第pos个字符之前插入串T
//利用C中的字符串相关函数(包含在string.h中)
int StrInsert(SString &S,int pos,SString &T){
    if(pos<1||pos>S.length+1)return ERROR;  //插入位置不合法
    if(S.length+T.length>MAXLEN)return ERROR;   //字符串长度不够
    //因为要在S的第pos个字符之前插入T,所以先把第pos个字符及其后面的字符后移T.length位，腾出空间
    for(int i=S.length;i>=pos;i--){
        S.ch[i+T.length]=S.ch[i];
    }
    //插入子串T
    for(int i=1;i<=T.length;i++){
        S.ch[pos+i-1]=T.ch[i];   //为什么是pos+i-1自己要多在脑海里想象一下
    }
    S.length+=T.length; //更新S的长度
    return OK;
}

//操作11：在主串S中，将所有与T相等的不重叠子串全部用V替换
int Replace(SString &S, SString T, SString V)
{
    int i = 1;
    //若T为空串则不替换
    if (T.length == 0) return 0;
    //不断查找T
    while (i <= S.length-T.length+1)    //这里也要多想想while循环条件为什么是这个
    {
        int pos = Index_BF(S, T, i);    //从S的第i个字符开始查找子串T并返回其首元素的位置
        if (pos == 0)     // 不再找到，结束，因为BF算法中匹配失败写的是return 0;
            return 1;
        //先删除找到的T
        StrDelete(S, pos, T.length);
        //再在pos插入V
        StrInsert(S, pos, V);
        //从新插入部分的后面继续查找
        i = pos + V.length; //错开一位，到新插入部分后面的第一个元素
    }
    return 1;
}

//操作12：初始化串S
void InitString(SString &S){
    S.length=0;
}

//操作13：销毁串S
void DestroyString(SString &S){
    S.length=0;
}
/*由于用的是静态数组不是new/malloc出来的，所以不需要释放内存，
故初始化和销毁代码一样，就是长度置零标记为无效*/
    
int main(){
    SString S;
    SString T;
    //C和C++中数组名表示数组元素首地址，所以ch表示ch[0]的地址，因为要从ch[1]开始存，所以ch+1即ch[1]的地址
    cout<<"请输入串S："<<endl;
    cin>>(S.ch+1);
    S.length=0; //初始化数组长度的值
    //数长度,ch[0]留空，不计入长度，所以要从ch[1]开始数，而且存的时候也是从ch[1]开始存的
    while(S.ch[S.length+1]!='\0'){
        S.length++;
    }
    cout<<"请输入子串T："<<endl;
    cin>>(T.ch+1);
    T.length=0;
    while(T.ch[T.length+1]!='\0'){
        T.length++;
    }
    int pos=Index_BF(S,T,4);
    cout<<"S:";
    int i=1,j=1;
    while(i<=S.length){
        cout<<S.ch[i]<<" ";
        i++;
    }
    cout<<endl;
    cout<<"T:";
    while(j<=T.length){
        cout<<T.ch[j]<<" ";
        j++;
    }
    cout<<endl;
    cout<<"子串的位置在"<<pos<<endl;

    return 0;

}

