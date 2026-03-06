#include<iostream>
#include<time.h>
#include<stdlib.h>
#include<algorithm>
#include<iomanip>
using namespace std;

//初始化随机数
void initRand()
{
    srand((unsigned int)time(NULL));
}
//生成max和min之间的随机数
int randInt(int min, int max)
{
    return min + rand() % (max - min + 1);
}
struct BSTNode {
    int data;//存储数据
    BSTNode* left;//左子树
    BSTNode* right;//右子树
    BSTNode(int d) :data(d), left(nullptr), right(nullptr) {}
};
class BST
{
private:
    // 递归销毁BST节点
    void destroyBSTNode(BSTNode* node) {
        if (node) {
            destroyBSTNode(node->left);
            destroyBSTNode(node->right);
            delete node;
        }
    }
public:
    //根
    BSTNode* root;
    int* Arr;//存储元素用于升序输出
    int size;//元素个数
    //构造：
    BST() :root(nullptr), Arr(nullptr), size(0) {}
    //析构：
    ~BST() {
        destroyBSTNode(root); // 递归销毁所有节点
        if (Arr) delete[] Arr; // 释放数组
    }
    //创建空二叉树
    void Create() {
        root = nullptr;//初始化根节点为空
        size = 0;//空二叉树元素个数为0
        if (Arr) {
            delete[] Arr;
            Arr = nullptr;
        }
    }

    //查找关键值为k的元素，找到则将值存入e并返回true，否则返回false
    bool Search(int k, int& e) {
        BSTNode* p = root;//从根节点开始遍历
        while (p) {//节点非空时
            if (k < p->data) {
                p = p->left;//关键值比当前值小，去左子树找
            }
            else if (k > p->data) {
                p = p->right;//关键值比当前值大，去右子树找
            }
            else {
                e = p->data;//不大也不小，找到值存入e
                return true;//查找成功
            }
        }
        //p为空，没找到
        return false;
    }

    // 插入e
    void Insert(int e) {
        BSTNode* p = root;//当前节点初始化为根节点
        BSTNode* pp = nullptr; //父节点

        // 找到插入位置
        while (p) {
            pp = p;//存储父节点为当前值
            if (e < p->data) {
                p = p->left; //e比当前值小去左子树
            }
            else if (e > p->data) {
                p = p->right; //e比当前值大去右子树
            }
            else {
                return;// 重复值不插入
            }
        }

        BSTNode* newNode = new BSTNode(e);//创建新节点
        if (!root) {
            root = newNode; //空二叉树新节点为根
        }
        else {
            if (e < pp->data) {
                pp->left = newNode;//e比当前值小插到左子树
            }
            else {
                pp->right = newNode;//俄比当前值大插入右子树
            }
        }

        // 更新Arr数组和size
        size++;
        int* newArr = new int[size];
        for (int i = 0; i < size - 1; i++) {
            newArr[i] = Arr[i];
        }
        newArr[size - 1] = e;
        if (Arr) delete[] Arr;
        Arr = newArr;
    }

    //删除关键值为k的元素，找到则存入e并返回1，否则返回0
    int Delete(int k, int& e) {
        BSTNode* p = root; //初始化当前节点为根节点
        BSTNode* pp = nullptr; //父节点

        //找到删除位置
        while (p && p->data != k) {
            pp = p;//存储父节点为当前值
            if (k < p->data) {
                p = p->left; //k比当前值小去左子树
            }
            else {
                p = p->right; //k比当前值大去右子树
            }
        }

        if (!p) {
            return 0; //未找到目标节点，返回0
        }

        e = p->data; //记录删除的值

        //目标节点有两个孩子，找左子树最大节点
        if (p->left && p->right) {
            BSTNode* s = p->left;// 左子树
            BSTNode* ps = p;// s的父节点
            // 找左子树中最右的节点
            while (s->right) {
                ps = s;
                s = s->right;
            }
            p->data = s->data; // 用s的值替换p的值
            p = s;//转为删除s
            pp = ps;//更新父节点
        }

        //目标节点最多有一个孩子
        BSTNode* child = nullptr;
        if (p->left) {
            child = p->left;//左孩子非空
        }
        else {
            child = p->right;//右孩子非空
        }

        // 连接父节点与孩子节点
        if (!pp) {
            root = child;//目标节点是根节点
        }
        else if (p == pp->left) {
            pp->left = child;//目标节点是左孩子
        }
        else {
            pp->right = child;//目标节点是右孩子
        }

        //size为0的情况
        if (size == 0) {
            delete p;
            return 1;
        }

        int* newArr = new int[size - 1]; // 新数组
        int idx = 0;
        for (int i = 0; i < size; i++) {
            if (Arr[i] != k)
            {
                newArr[idx++] = Arr[i]; // 跳过要删除的值
            }
        }
        delete[] Arr;
        Arr = newArr;
        size--;
        delete p; // 释放目标节点内存
        return 1; // 删除成功，返回1
    }

    //升序输出所有元素
    void Ascend() {
        if (size == 0) { // 空树
            cout << "空树" << endl;
            return;
        }
        // 对临时数组升序排序
        sort(Arr, Arr + size);

        // 正常遍历数组输出
        for (int i = 0; i < size; i++) {
            cout << Arr[i] << " ";
        }
        cout << endl;
    }
};
struct AVLNode {
    int data;
    AVLNode* left;
    AVLNode* right;
    int h;
    AVLNode(int d) :data(d), left(nullptr), right(nullptr), h(1) {}
};
class AVL
{
private:
    // 递归销毁AVL节点
    void destroyAVLNode(AVLNode* node) {
        if (node) {
            destroyAVLNode(node->left);
            destroyAVLNode(node->right);
            delete node;
        }
    }

    //平衡调整函数
    void rebalance(AVLNode** node, AVLNode* parent, bool isLeftChild) {
        if (!*node) return;

        uph(*node);
        int b = balance(*node);

        if (b > 1) {
            if (balance((*node)->left) >= 0) {
                // LL
                LL(node);
            }
            else {
                // LR
                LR(node);
            }
        }
        else if (b < -1) {
            if (balance((*node)->right) <= 0) {
                // RR
                RR(node);
            }
            else {
                // RL
                RL(node);
            }
        }
    }

public:
    AVLNode* root;//根
    int* Arr;  // 临时数组：存储AVL所有元素
    int size;   // 临时数组大小
    //构造：
    AVL() :root(nullptr), Arr(nullptr), size(0) {}
    // 析构：
    ~AVL() {
        destroyAVLNode(root); // 递归销毁所有节点
        if (Arr) delete[] Arr; // 释放数组
    }
    // 创建空AVL树同BST
    void Create() {
        root = nullptr;
        size = 0;
        if (Arr) {
            delete[] Arr;
            Arr = nullptr;
        }
    }

    // 查找同BST
    bool Search(int k, int& e) {
        AVLNode* p = root;
        while (p) {
            if (k < p->data) {
                p = p->left;
            }
            else if (k > p->data) {
                p = p->right;
            }
            else {
                e = p->data;
                return true;
            }
        }
        return false;
    }
    //节点高度
    int geth(AVLNode* node)
    {
        return node ? node->h : 0;
    }
    //更新节点高度
    void uph(AVLNode* node)
    {
        if (node) {
            node->h = 1 + max(geth(node->left), geth(node->right));
        }
    }
    //平衡因子
    int balance(AVLNode* node)
    {
        return node ? (geth(node->left) - geth(node->right)) : 0;
    }

    //LL
    void LL(AVLNode** node)
    {
        AVLNode* x = *node;//x不平衡
        AVLNode* y = x->left;//y是x的左孩子
        AVLNode* z = y->right;//z是y的右子树

        y->right = x;//x成为y的右孩子
        x->left = z;//z成为x的左孩子
        uph(x);
        uph(y);

        *node = y;//更新根节点为y
    }
    //RR
    void RR(AVLNode** node)
    {
        AVLNode* x = *node;//x不平衡
        AVLNode* y = x->right;//y是x的右孩子
        AVLNode* z = y->left;//z是y的左子树
        y->left = x;//x成为y的左孩子
        x->right = z;//z成为x的右子树
        uph(x);
        uph(y);
        *node = y;//更新根节点为y
    }
    //LR
    void LR(AVLNode** node) {
        RR(&((*node)->left));//不平衡节点左子树LL
        LL(node);//RR
    }
    //RL
    void RL(AVLNode** node) {
        LL(&((*node)->right));//不平衡节点右子树RR
        RR(node);//LL
    }
    //插入
    void Insert(int e)
    {
        if (!root) //空树
        {
            root = new AVLNode(e);//e就是根
            size = 1;//一个元素
            Arr = new int[1];
            Arr[0] = e;
            return;
        }
        //不是空的
        AVLNode* p = root;//当前节点初始化为根节点
        AVLNode* pp = nullptr;//父节点
        // 使用动态数组替代固定大小数组
        AVLNode** path = new AVLNode * [size + 10]; // 分配足够大的空间
        int count = 0;//节点个数
        //寻找插入位置
        while (p)
        {
            path[count++] = p;//存储当前节点
            pp = p;//存储父节点为当前值
            if (e < p->data) {
                p = p->left; //e比当前值小去左子树
            }
            else if (e > p->data) {
                p = p->right; //e比当前值大去右子树
            }
            else {
                delete[] path; // 释放临时数组
                return;//重复值不插入
            }
        }
        //创建新节点
        AVLNode* node = new AVLNode(e);
        if (e < pp->data)
        {
            pp->left = node;//e比当前值小插入左子树
        }
        else {
            pp->right = node;//e比当前直大插入右子树
        }
        path[count++] = node;//存储新节点

        size++;//元素个数增加

        //更新Arr数组
        int* newArr = new int[size];
        for (int i = 0; i < size - 1; i++) {
            newArr[i] = Arr[i];
        }
        newArr[size - 1] = e;
        if (Arr) delete[] Arr;
        Arr = newArr;

        //调整平衡,从插入节点的父节点开始
        for (int i = count - 2; i >= 0; i--)
        {
            AVLNode* current = path[i];
            uph(current);
            int b = balance(current);

            if (b > 1) {
                if (e < current->left->data) {
                    // LL
                    if (i == 0) {
                        LL(&root);
                    }
                    else {
                        if (path[i - 1]->left == current) {
                            LL(&(path[i - 1]->left));
                        }
                        else {
                            LL(&(path[i - 1]->right));
                        }
                    }
                }
                else {
                    // LR
                    if (i == 0) {
                        LR(&root);
                    }
                    else {
                        if (path[i - 1]->left == current) {
                            LR(&(path[i - 1]->left));
                        }
                        else {
                            LR(&(path[i - 1]->right));
                        }
                    }
                }
            }
            else if (b < -1) {
                if (e > current->right->data) {
                    // RR
                    if (i == 0) {
                        RR(&root);
                    }
                    else {
                        if (path[i - 1]->left == current) {
                            RR(&(path[i - 1]->left));
                        }
                        else {
                            RR(&(path[i - 1]->right));
                        }
                    }
                }
                else {
                    // RL
                    if (i == 0) {
                        RL(&root);
                    }
                    else {
                        if (path[i - 1]->left == current) {
                            RL(&(path[i - 1]->left));
                        }
                        else {
                            RL(&(path[i - 1]->right));
                        }
                    }
                }
            }
        }

        delete[] path; // 释放临时数组
    }
    //删除
    int Delete(int k, int& e)
    {
        if (!root) return 0;//空树删不了

        //先找到节点，记录路径，然后重建树
        AVLNode* p = root;
        AVLNode* pp = nullptr;

        // 找到要删除的节点
        while (p && p->data != k) {
            pp = p;
            if (k < p->data) {
                p = p->left;
            }
            else {
                p = p->right;
            }
        }

        if (!p) return 0; // 没找到

        e = p->data;

        //重建Arr数组
        int* newArr = new int[size - 1];
        int idx = 0;
        bool found = false;
        for (int i = 0; i < size; i++) {
            if (!found && Arr[i] == k) {
                found = true;
                continue;
            }
            newArr[idx++] = Arr[i];
        }

        delete[] Arr;
        Arr = newArr;
        size--;

        // 重建AVL树
        AVLNode* oldRoot = root;
        root = nullptr;

        //重新插入所有元素
        for (int i = 0; i < size; i++) {
            Insert(Arr[i]);
        }

        // 销毁旧树
        destroyAVLNode(oldRoot);

        return 1;
    }
    // 升序输出
    void Ascend()
    {
        if (size == 0)
        {
            cout << "空树" << endl;
            return;
        }
        sort(Arr, Arr + size);
        for (int i = 0; i < size; i++)
        {
            cout << Arr[i] << " ";
        }
        cout << endl;
    }
};
//生成递增数组
void genIncrArray(int* arr, int N) {
    for (int i = 0; i < N; i++)
    {
        arr[i] = i;
    }
}
//生成随机顺序
void shuffleArray(int* arr, int N) {
    for (int i = N - 1; i > 0; i--)
    {
        int j = randInt(0, i); // 生成[0, i]的随机索引
        swap(arr[i], arr[j]);  // 交换arr[i]和arr[j]
    }
}
//生成 1000 个查找键
void genSearchKeys(int* keys, int* arr, int N) {
    for (int i = 0; i < 1000; i++)
    {
        keys[i] = arr[randInt(0, N - 1)];
    }
}
//测试 BST 的时间（插入 + 查找 + 删除）
void testBSTime(BST& tree, int* insertArr, int* searchKeys, int* deleteArr, int N,
    double& insertT, double& searchT, double& deleteT)
{
    int e; // 用于接收查找/删除的值（占位）

    // 测试插入时间
    clock_t start = clock(); // 记录开始时间
    for (int i = 0; i < N; i++)
    {
        tree.Insert(insertArr[i]);
    }
    insertT = (double)(clock() - start) / CLOCKS_PER_SEC; // 耗时（秒）

    // 测试查找时间（1000次查找）
    start = clock();
    for (int i = 0; i < 1000; i++)
    {
        tree.Search(searchKeys[i], e);
    }
    searchT = (double)(clock() - start) / CLOCKS_PER_SEC;

    // 测试删除时间
    start = clock();
    for (int i = 0; i < N; i++)
    {
        tree.Delete(deleteArr[i], e);
    }
    deleteT = (double)(clock() - start) / CLOCKS_PER_SEC;
}
//测试 AVL 的时间（插入 + 查找 + 删除）
void testAVLTime(AVL& tree, int* insertArr, int* searchKeys, int* deleteArr, int N,
    double& insertT, double& searchT, double& deleteT)
{
    int e;
    clock_t start = clock();
    for (int i = 0; i < N; i++)
    {
        tree.Insert(insertArr[i]);
    }
    insertT = (double)(clock() - start) / CLOCKS_PER_SEC;

    start = clock();
    for (int i = 0; i < 1000; i++)
    {
        tree.Search(searchKeys[i], e);
    }
    searchT = (double)(clock() - start) / CLOCKS_PER_SEC;

    start = clock();
    for (int i = 0; i < N; i++)
    {
        tree.Delete(deleteArr[i], e);
    }
    deleteT = (double)(clock() - start) / CLOCKS_PER_SEC;
}

int main() {
    initRand(); // 初始化随机数种子
    cout << "=== BST与AVL树效率对比实验 ===" << endl;
    cout << "数据规模N：10000 ~ 100000，间隔20000" << endl << endl;

    // 减小数据规模以避免内存和性能问题
    for (int N = 10000; N <= 250000; N += 20000) {
        // 分配内存：存储递增数组、随机数组、查找键
        int* incArr = new int[N];
        int* randArr = new int[N];
        int* searchKeys = new int[1000];

        // 生成测试数据
        genIncrArray(incArr, N);    // 递增数组（用于场景1/2的插入）
        genIncrArray(randArr, N);   // 先生成递增数组，再打乱
        shuffleArray(randArr, N);   // 随机数组（用于场景3的插入）
        genSearchKeys(searchKeys, incArr, N); // 生成1000个查找键

        cout << "----- N = " << N << " -----" << endl;
        double bstI, bstS, bstD; // BST的插入/查找/删除时间
        double avlI, avlS, avlD; // AVL的插入/查找/删除时间

        // 场景1：递增序列插入 + 同序删除（BST最劣情况，会退化为链表）
        cout << "场景1（递增插+同序删）：" << endl;
        BST bst1; AVL avl1;
        testBSTime(bst1, incArr, searchKeys, incArr, N, bstI, bstS, bstD);
        testAVLTime(avl1, incArr, searchKeys, incArr, N, avlI, avlS, avlD);
        cout << "BST：插入=" << fixed << setprecision(4) << bstI << "s 查找=" << fixed << setprecision(4) << bstS << "s 删除=" << fixed << setprecision(4) << bstD << "s" << endl;
        cout << "AVL：插入=" << fixed << setprecision(4) << avlI << "s 查找=" << fixed << setprecision(4) << avlS << "s 删除=" << fixed << setprecision(4) << avlD << "s" << endl;

        // 场景2：递增序列插入 + 反序删除（BST另一劣化场景）
        cout << "场景2（递增插+反序删）：" << endl;
        int* revArr = new int[N];
        for (int i = 0; i < N; i++) revArr[i] = incArr[N - 1 - i]; // 生成反序数组
        BST bst2; AVL avl2;
        testBSTime(bst2, incArr, searchKeys, revArr, N, bstI, bstS, bstD);
        testAVLTime(avl2, incArr, searchKeys, revArr, N, avlI, avlS, avlD);
        cout << "BST：插入=" << fixed << setprecision(4) << bstI << "s 查找=" << fixed << setprecision(4) << bstS << "s 删除=" << fixed << setprecision(4) << bstD << "s" << endl;
        cout << "AVL：插入=" << fixed << setprecision(4) << avlI << "s 查找=" << fixed << setprecision(4) << avlS << "s 删除=" << fixed << setprecision(4) << avlD << "s" << endl;
        delete[] revArr; // 释放反序数组内存

        // 场景3：随机序列插入 + 随机删除（BST较优情况，AVL仍保持平衡）
        cout << "场景3（随机插+随机删）：" << endl;
        BST bst3; AVL avl3;
        testBSTime(bst3, randArr, searchKeys, randArr, N, bstI, bstS, bstD);
        testAVLTime(avl3, randArr, searchKeys, randArr, N, avlI, avlS, avlD);
        cout << "BST：插入=" << fixed << setprecision(4) << bstI << "s 查找=" << fixed << setprecision(4) << bstS << "s 删除=" << fixed << setprecision(4) << bstD << "s" << endl;
        cout << "AVL：插入=" << fixed << setprecision(4) << avlI << "s 查找=" << fixed << setprecision(4) << avlS << "s 删除=" << fixed << setprecision(4) << avlD << "s" << endl << endl;

        // 释放当前N对应的内存
        delete[] incArr;
        delete[] randArr;
        delete[] searchKeys;
    }

    return 0;
}