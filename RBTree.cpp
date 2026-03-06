#include<iostream>
#include<time.h>
#include<stdlib.h>
#include<algorithm>
#include<iomanip>
using namespace std;

void initRand()
{
    srand((unsigned int)time(NULL));
}
int randInt(int min, int max)
{
    return min + rand() % (max - min + 1); // 生成 [min, max] 闭区间的整数随机数
}
struct RBTreeNode {
    int key;//关键值
    bool isRed;//检查颜色
    RBTreeNode* left;//左孩子
    RBTreeNode* right;//右孩子
    RBTreeNode* parent;//父节点

    //构造
    RBTreeNode(int k, bool red) :key(k), isRed(red) {
        left = right = parent = nullptr;
    }
};

class RBTree
{
private:
    RBTreeNode* root;//根节点
    int* RB;//存储所有元素
    int size;//元素数

    //左旋
    void leftRotate(RBTreeNode* x) {
        if (x == nullptr || x->right == nullptr)
        {
            return;
        }
        RBTreeNode* y = x->right;//y是x右孩子
        x->right = y->left; //y左子树变成x右子树
        if (y->left != nullptr)
        {
            y->left->parent = x;//y左子树非空，变成x的左子树
        }
        y->parent = x->parent;//y替换x的位置
        if (x->parent == nullptr)
        {
            root = y;//如果x原来是根，y也成为根
        }
        //y根据原来x是父节点的左还是右孩子，成为对应的孩子，替换x位置
        else if (x == x->parent->left)
        {
            x->parent->left = y;
        }
        else {
            x->parent->right = y;
        }
        y->left = x;//x成为y左孩子
        x->parent = y;//y成为x父亲，二者彻底交换
    }
    //右旋
    void rightRotate(RBTreeNode* x) {
        if (x == nullptr || x->left == nullptr)
        {
            return;
        }
        RBTreeNode* y = x->left;//y是x左孩子
        x->left = y->right; //y右子树变成x左子树
        if (y->right != nullptr)
        {
            y->right->parent = x;//y右子树非空，变成x的右子树
        }
        y->parent = x->parent;//y替换x的位置
        if (x->parent == nullptr)
        {
            root = y;//如果x原来是根，y也成为根
        }
        //y根据原来x是父节点的左还是右孩子，成为对应的孩子，替换x位置
        else if (x == x->parent->left)
        {
            x->parent->left = y;
        }
        else {
            x->parent->right = y;
        }
        y->right = x;//x成为y右孩子
        x->parent = y;//y成为x父亲，二者彻底交换
    }
    //插入调整
    void insertChange(RBTreeNode* z)
    {
        //插入节点父节点也是红色需要调整
        while (z != root && z->parent != nullptr && z->parent->isRed)
        {
            RBTreeNode* grandparent = z->parent->parent;//祖父节点
            if (grandparent == nullptr)
            {
                break;
            }
            //根据父节点是左右孩子创建兄弟节点
            if (z->parent == grandparent->left) {
                RBTreeNode* uncle = grandparent->right;
                //祖父另一个孩子是红的，祖父变红，父节点和兄弟变黑
                if (uncle != nullptr && uncle->isRed)
                {
                    grandparent->isRed = true;
                    z->parent->isRed = false;
                    uncle->isRed = false;
                    z = grandparent;//继续向上检查
                }
                //如果父亲的兄弟是黑的就旋转
                else {
                    if (z == z->parent->left)//LL
                    {
                        z->parent->isRed = false;
                        grandparent->isRed = true;
                        rightRotate(grandparent);
                        z = z->parent;
                    }
                    else {//LR
                        z = z->parent;
                        leftRotate(z);
                        grandparent = z->parent;
                        z->isRed = false;
                        grandparent->isRed = true;
                        rightRotate(grandparent);
                        z = z->parent;
                    }
                }
            }
            else {
                RBTreeNode* uncle = grandparent->left;
                //祖父另一个孩子是红的，祖父变红，父节点和兄弟变黑
                if (uncle != nullptr && uncle->isRed)
                {
                    grandparent->isRed = true;
                    z->parent->isRed = false;
                    uncle->isRed = false;
                    z = grandparent;//继续向上检查
                }
                //如果父亲的兄弟是黑的就旋转
                else {
                    if (z == z->parent->right)//RR
                    {
                        z->parent->isRed = false;
                        grandparent->isRed = true;
                        leftRotate(grandparent);
                        z = z->parent;
                    }
                    else {//RL
                        z = z->parent;
                        rightRotate(z);
                        grandparent = z->parent;
                        z->isRed = false;
                        grandparent->isRed = true;
                        leftRotate(grandparent);
                        z = z->parent;
                    }
                }
            }
        }
        if (root != nullptr) {
            root->isRed = false;//根节点始终是黑
        }
    }
    //节点查找
    RBTreeNode* findNode(int k)
    {
        RBTreeNode* current = root;//从根节点开始查找
        //小去左大去右
        while (current != nullptr) {
            if (k == current->key) {
                return current;
            }
            else if (k < current->key) {
                current = current->left;
            }
            else {
                current = current->right;
            }
        }
        return nullptr;//没找到返回空
    }

    //查找后继节点
    RBTreeNode* getSuccessor(RBTreeNode* x) {
        if (x == nullptr) {
            return nullptr;
        }
        //找右子树最左边的
        if (x->right != nullptr) {
            x = x->right;
            while (x->left != nullptr) {
                x = x->left;
            }
            return x;
        }
        //没右子树向上找第一个父节点是左孩子的
        else {
            RBTreeNode* p = x->parent;
            while (p != nullptr && x == p->right)
            {
                x = p;
                p = p->parent;
            }
            return p;
        }
    }
    //删除有两个孩子的节点时用于替换
    void replaceNode(RBTreeNode* u, RBTreeNode* v) {
        if (u == nullptr)
        {
            return;
        }
        if (u->parent == nullptr) {
            root = v;//u是根，v成为新的根
        }
        //根据左右替换
        else if (u == u->parent->left)
        {
            u->parent->left = v;
        }
        else {
            u->parent->right = v;
        }
        if (v != nullptr) {
            v->parent = u->parent;
        }
    }
    //删除调整函数
    void deleteChange(RBTreeNode* x) {
        //如果删除节点时黑色且子树不是红色是需要调整
        while (x != root && (x == nullptr || !x->isRed)) {
            if (x == nullptr) {
                // 双黑节点为外部节点,指向根
                x = root;
                break;
            }
            RBTreeNode* parent = x->parent;
            if (parent == nullptr) {
                // 父节点为空，无需调整
                break;
            }
            if (x == parent->left) {
                RBTreeNode* brother = parent->right; // 兄弟节点
                // Lr型,兄弟是红色，兄弟变黑、父亲变红，父亲左旋为Lb
                if (brother != nullptr && brother->isRed) {
                    brother->isRed = false;
                    parent->isRed = true;
                    leftRotate(parent);
                    brother = parent->right; // 更新兄弟节点
                }
                else {
                    // 判断兄弟的左右孩子是否为黑色
                    bool leftBlack = (brother == nullptr) ? true : (brother->left == nullptr || !brother->left->isRed);
                    bool rightBlack = (brother == nullptr) ? true : (brother->right == nullptr || !brother->right->isRed);
                    // Lb0型,兄弟无红色孩子，兄弟变红，双黑上移到父节点
                    if (leftBlack && rightBlack) {
                        if (brother != nullptr) {
                            brother->isRed = true;
                        }
                        x = parent;
                    }
                    else {
                        // Lb1/Lb2,兄弟有红色孩子，旋转变色
                        if (brother == nullptr) {
                            break;
                        }
                        // Lb1(i),兄弟右孩子黑、左孩子红，兄弟左孩子变黑、兄弟变红，兄弟右旋
                        if (rightBlack) {
                            if (brother->left != nullptr) {
                                brother->left->isRed = false;
                                brother->isRed = true;
                                rightRotate(brother);
                                brother = parent->right; // 更新兄弟节点
                            }
                        }
                        // Lb1(ii)/Lb2,兄弟右孩子红，兄弟继承父色、父亲变黑、兄弟右孩子变黑，父亲左旋
                        brother->isRed = parent->isRed;
                        parent->isRed = false;
                        if (brother->right != nullptr) {
                            brother->right->isRed = false;
                        }
                        leftRotate(parent);
                        x = root;
                    }
                }
            }
            else {
                RBTreeNode* brother = parent->left; // 兄弟节点
                // Rr,兄弟是红色，兄弟变黑、父亲变红，父亲右旋为Rb
                if (brother != nullptr && brother->isRed) {
                    brother->isRed = false;
                    parent->isRed = true;
                    rightRotate(parent);
                    brother = parent->left; // 更新兄弟节点
                }
                else {
                    // 判断兄弟的左右孩子是否为黑色
                    bool leftBlack = (brother == nullptr) ? true : (brother->left == nullptr || !brother->left->isRed);
                    bool rightBlack = (brother == nullptr) ? true : (brother->right == nullptr || !brother->right->isRed);
                    // Rb0型,兄弟无红色孩子，兄弟变红，双黑上移到父节点
                    if (leftBlack && rightBlack) {
                        if (brother != nullptr) {
                            brother->isRed = true;
                        }
                        x = parent;
                    }
                    else {
                        // Rb1/Rb2,兄弟有红色孩子，需旋转变色
                        if (brother == nullptr) {
                            break;
                        }
                        // Rb1(i),兄弟左孩子黑、右孩子红，兄弟右孩子变黑、兄弟变红，兄弟左旋
                        if (leftBlack) {
                            if (brother->right != nullptr) {
                                brother->right->isRed = false;
                                brother->isRed = true;
                                leftRotate(brother);
                                brother = parent->left; // 更新兄弟节点
                            }
                        }
                        // Rb1(ii)/Rb2,兄弟左孩子红，兄弟继承父色、父亲变黑、兄弟左孩子变黑，父亲右旋
                        brother->isRed = parent->isRed;
                        parent->isRed = false;
                        if (brother->left != nullptr) {
                            brother->left->isRed = false;
                        }
                        rightRotate(parent);
                        x = root;
                    }
                }
            }
        }
        //x为根节点时，确保其为黑色
        if (x == root && x != nullptr) {
            x->isRed = false;
        }
    }
    //销毁节点
    void destroyRBTreeNode(RBTreeNode* node) {
        if (node != nullptr)
        {
            destroyRBTreeNode(node->left);
            destroyRBTreeNode(node->right);
            delete node;
        }
    }
public:
    //构造
    RBTree()
    {
        root = nullptr;
        size = 0;
        RB = nullptr;
    }
    //析构
    ~RBTree()
    {
        destroyRBTreeNode(root);
        if (RB != nullptr)
        {
            delete[]RB;
        }
    }
    //创建空红黑树
    void Create()
    {
        destroyRBTreeNode(root);//重置树
        root = nullptr;
        size = 0;
        if (RB != nullptr) {
            delete[]RB;
            RB = nullptr;
        }

    }
    //查找关键值为k的元素，找到则存入e并返回true，否则返回false
    bool Search(int k, int& e)
    {
        RBTreeNode* node = findNode(k);
        if (node != nullptr)
        {
            e = node->key;
            return true;
        }
        return false;
    }
    //插入元素e
    void Insert(int e)
    {
        RBTreeNode* z = new RBTreeNode(e, true);//新节点红色
        RBTreeNode* parentNode = nullptr;
        RBTreeNode* current = root;//从根节点开始遍历
        while (current != nullptr)
        {
            parentNode = current;//从当前节点开始找插入位置
            //小向左找，大向右找
            if (z->key < current->key) {
                current = current->left;
            }
            else if (z->key > current->key) {
                current = current->right;
            }
            else {
                delete z;
                return;
            }
        }
        //插入
        z->parent = parentNode;
        if (parentNode == nullptr) {
            root = z;//空树，新节点就是根
        }
        else if (z->key < parentNode->key) {
            parentNode->left = z;
        }
        else
        {
            parentNode->right = z;
        }
        z->left = nullptr;
        z->right = nullptr;
        //调整红黑树
        insertChange(z);
        size++;//元素数增加
        int* newRB = new int[size];
        for (int i = 0; i < size - 1; i++)
        {
            newRB[i] = RB[i];
        }
        newRB[size - 1] = e;
        if (RB != nullptr) {
            delete[]RB;
        }
        RB = newRB;//更新元素存储数组
    }
    //删除关键值为k的元素，找到则存入e并返回1，否则返回0
    int Delete(int k, int& e)
    {
        if (root == nullptr) {
            return 0;
        }

        RBTreeNode* deleteNode = findNode(k);
        // 未找到，删除失败
        if (deleteNode == nullptr) {
            return 0;
        }

        e = deleteNode->key;
        RBTreeNode* replaceNodePtr = deleteNode; // 换节点初始为删除节点
        RBTreeNode* changeNode = nullptr;//需调整的节点
        //替换节点颜色
        bool originalColor = replaceNodePtr->isRed;
        //只有右孩子
        if (deleteNode->left == nullptr) {
            changeNode = deleteNode->right;
            replaceNode(deleteNode, deleteNode->right);//用右孩子替换删除节点的位置
        }
        //只有左孩子
        else if (deleteNode->right == nullptr) {
            changeNode = deleteNode->left;
            replaceNode(deleteNode, deleteNode->left);//用左孩子替换删除节点的位置
        }
        //有两个孩子，用后继节点替换
        else {
            replaceNodePtr = getSuccessor(deleteNode);
            if (replaceNodePtr == nullptr)
            {
                return 0;
            }
            //更新替换节点的原始颜色
            originalColor = replaceNodePtr->isRed;
            //后继节点的右孩子待调整
            changeNode = replaceNodePtr->right;
            //后继节点是删除节点右孩子，不用调整
            if (replaceNodePtr->parent == deleteNode) {
                // 若后继节点的右孩子非空，更新其父节点为后继节点
                if (changeNode != nullptr) {
                    changeNode->parent = replaceNodePtr;
                }
            }
            //后继节点不是右孩子
            else {
                replaceNode(replaceNodePtr, replaceNodePtr->right);//用后继节点的右孩子替换
                replaceNodePtr->right = deleteNode->right;
                replaceNodePtr->right->parent = replaceNodePtr;
            }
            replaceNode(deleteNode, replaceNodePtr);//用后继节点替换删除节点
            replaceNodePtr->left = deleteNode->left;
            replaceNodePtr->left->parent = replaceNodePtr;
            replaceNodePtr->isRed = deleteNode->isRed;//后继节点继承删除节点的颜色
        }

        delete deleteNode;
        if (!originalColor) {
            deleteChange(changeNode);//替换节点原始颜色为黑色，删除后调整
        }
        //更新元素存储数组RB
        int* newRB = new int[size - 1];
        int idx = 0;
        for (int i = 0; i < size; i++) {
            if (RB[i] != k) {
                newRB[idx++] = RB[i];
            }
        }
        delete[] RB;
        RB = newRB;
        size--;
        return 1;

    }
    //升序输出所有元素
    void Ascend() {
        if (size == 0) {
            return;
        }
        sort(RB, RB + size);
        for (int i = 0; i < size; i++) {
            cout << RB[i] << " ";
        }
        cout << endl;
    }
};
//生成递增数组
void genIncrArray(int* arr, int N) {
    for (int i = 0; i < N; i++)
        arr[i] = i;
}

//打乱数组
void shuffleArray(int* arr, int N) {
    for (int i = N - 1; i > 0; i--) {
        int j = randInt(0, i);
        swap(arr[i], arr[j]);
    }
}

//生成1000个查找键
void genSearchKeys(int* keys, int* arr, int N) {
    for (int i = 0; i < 1000; i++)
        keys[i] = arr[randInt(0, N - 1)];
}

//测试红黑树性能（与B树测试函数接口一致）
void testBTreePerf(RBTree& tree, int* insertArr, int* searchKeys, int* deleteArr, int N,
    double& insertTime, double& searchTime, double& deleteTime) {
    int e;
    clock_t start = clock();
    for (int i = 0; i < N; i++)
        tree.Insert(insertArr[i]);
    insertTime = (double)(clock() - start) / CLOCKS_PER_SEC;

    start = clock();
    for (int i = 0; i < 1000; i++)
        tree.Search(searchKeys[i], e);
    searchTime = (double)(clock() - start) / CLOCKS_PER_SEC;

    start = clock();
    for (int i = 0; i < N; i++)
        tree.Delete(deleteArr[i], e);
    deleteTime = (double)(clock() - start) / CLOCKS_PER_SEC;
}

int main() {
    initRand();
    cout << "=== 红黑树性能测试（N范围：10000~250000，间隔20000） ===" << endl;
    cout << "输出格式：N | 场景 | 插入时间(s) | 查找时间(s) | 删除时间(s)" << endl;
    cout << "---------------------------------------------------------" << endl;

    for (int N = 10000; N <= 250000; N += 20000) {
        int* incArr = new int[N];
        int* randArr = new int[N];
        int* searchKeys = new int[1000];
        int* revArr = new int[N];

        genIncrArray(incArr, N);
        genIncrArray(randArr, N);
        shuffleArray(randArr, N);
        genSearchKeys(searchKeys, incArr, N);
        for (int i = 0; i < N; i++)
            revArr[i] = incArr[N - 1 - i];

        double insertT, searchT, deleteT;

        //场景1：递增插+同序删
        RBTree rbtree1;
        testBTreePerf(rbtree1, incArr, searchKeys, incArr, N, insertT, searchT, deleteT);
        cout << N << " | 场景1 | "
            << fixed << setprecision(4) << insertT << " | "
            << searchT << " | "
            << deleteT << endl;

        //场景2：递增插+反序删
        RBTree rbtree2;
        testBTreePerf(rbtree2, incArr, searchKeys, revArr, N, insertT, searchT, deleteT);
        cout << N << " | 场景2 | "
            << fixed << setprecision(4) << insertT << " | "
            << searchT << " | "
            << deleteT << endl;

        //场景3：随机插+随机删
        RBTree rbtree3;
        testBTreePerf(rbtree3, randArr, searchKeys, randArr, N, insertT, searchT, deleteT);
        cout << N << " | 场景3 | "
            << fixed << setprecision(4) << insertT << " | "
            << searchT << " | "
            << deleteT << endl;

        delete[] incArr;
        delete[] randArr;
        delete[] searchKeys;
        delete[] revArr;
    }

    cout << "---------------------------------------------------------" << endl;
    cout << "测试完成！请根据输出数据绘图分析。" << endl;
    return 0;
}