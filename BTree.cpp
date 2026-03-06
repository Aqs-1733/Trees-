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
struct BTreeNode {
    int m;//m叉搜索树
    int p;//当前关键字个数
    int* keys;//存储关键值
    bool leaf;//是否为叶节点
    BTreeNode** children;//孩子指针数组

    //构造
    BTreeNode(int M, bool Leaf)
    {
        m = M;//初始化B树的阶
        leaf = Leaf;//初始化叶节点判断
        keys = new int[m - 1];//每个内部节点最多可以有m-1个元素
        children = new BTreeNode * [m];//每个内部节点最多可以有m个子女
        p = 0;//初始关键值个数为0
        for (int i = 0; i < m; i++)
        {
            children[i] = nullptr;
        }//初始化孩子为0；

    }
    //析构
    ~BTreeNode()
    {
        delete[]keys;
        delete[]children;
    }
};
class BTree
{
private:
    BTreeNode* root;//根
    int m;//阶数
    int* B;//存储所有元素
    int size;//元素总数

    //辅助函数
    //递归销毁B-树节点
    void destroyBTreeNode(BTreeNode* node) {
        if (node)
        {
            if (!node->leaf)
            { //如果不是叶节点，递归销毁所有孩子
                for (int i = 0; i <= node->p; i++)
                    destroyBTreeNode(node->children[i]);
            }
            delete node; // 释放当前节点
        }
    }
    //查找节点内第一个>=k的关键字索引
    int FindKey(BTreeNode* x, int k)
    {
        int idx = 0;//初始索引
        while (idx < x->p && x->keys[idx] < k)//遍历关键字，找到第一个不小于k的索引
        {
            idx++;
        }
        return idx;//在k比关键字大的时候返回
    }

    //孩子节点满时分裂,[p/2]关键字上移
    void SplitChild(BTreeNode* x, int i, BTreeNode* y)
    {
        int t = ceil(m / 2.0);//最少t个孩子
        //创建新节点，和y相同的阶，也是叶节点
        BTreeNode* z = new BTreeNode(m, y->leaf);
        z->p = t - 1;//在z中存储y的后t-1个关键字

        //复制y的后t-1个关键字到z
        for (int j = 0; j < t - 1; j++)
        {
            z->keys[j] = y->keys[j + t];
        }

        if (!y->leaf)//y不是叶节点
        {
            for (int j = 0; j < t; j++)
            {
                z->children[j] = y->children[j + t];//复制y的后t个孩子到z
            }
        }
        y->p = t - 1;//y的关键字数为t-1

        //为父节点x的新关键字和孩子腾出位置
        for (int j = x->p; j > i; j--)//父节点关键字后移
        {
            x->keys[j] = x->keys[j - 1];
        }
        for (int j = x->p + 1; j > i + 1; j--)//父节点孩子数组后移
        {
            x->children[j] = x->children[j - 1];
        }

        //将中间关键字提升到父节点
        x->keys[i] = y->keys[t - 1];
        x->children[i + 1] = z;
        x->p++;//父节点关键字数+1
    }

    //插入未满的节点
    void InsertNonFull(BTreeNode* x, int k)
    {
        int i = x->p - 1;//从最后一个关键字开始向前比较寻找插入位置
        if (x->leaf)
        {
            //叶节点直接插入
            while (i >= 0 && x->keys[i] > k) {
                x->keys[i + 1] = x->keys[i];//比k大的关键字后移
                i--;
            }
            x->keys[i + 1] = k;//k插入到i+1的位置
            x->p++;//父节点关键字数+1
        }
        else//不是叶节点
        {
            while (i >= 0 && x->keys[i] > k) {
                i--;//从后向前找插入位置
            }
            i++;//插入i对应位置
            if (x->children[i]->p == m - 1)//如果目标子节点满了  
            {
                SplitChild(x, i, x->children[i]);//分裂并把对应元素上移到父节点
                if (x->keys[i] < k)//如果分裂后x的第i个关键字<k,插入右孩子
                {
                    i++;
                }
            }
            InsertNonFull(x->children[i], k);//递归插入分裂后的子节点
        }

    }
    //前驱关键字
    int GetLeft(BTreeNode* x)
    {
        //寻找左子树最右节点，非叶节点则继续向右遍历，直到叶节点
        while (!x->leaf)
        {
            x = x->children[x->p];
        }
        return x->keys[x->p - 1]; // 返回叶节点的最后一个关键字
    }

    //后继关键字
    int GetRight(BTreeNode* x)
    {
        //寻找右子树最左节点，非叶节点则继续向左遍历，直到叶节点
        while (!x->leaf)
        {
            x = x->children[0];
        }
        return x->keys[0]; // 返回叶节点的第一个关键字
    }

    //向左兄弟借关键字
    void BorrowLeft(BTreeNode* x, int idx)
    {
        int t = ceil(m / 2.0); // 最小度数t
        BTreeNode* child = x->children[idx]; //关键字数不足的节点
        BTreeNode* sibling = x->children[idx - 1]; //左兄弟节点

        //child关键字后移，腾出第一个位置
        for (int i = child->p - 1; i >= 0; i--)
            child->keys[i + 1] = child->keys[i];
        //child不是叶节点
        if (!child->leaf) {
            for (int i = child->p; i >= 0; i--)
            {
                //孩子指针后移，腾出第一个位置
                child->children[i + 1] = child->children[i];
            }
        }

        //父节点x的第idx-1个关键字下移到child的第一个位置
        child->keys[0] = x->keys[idx - 1];
        //child不是叶节点叶子，左兄弟sibling的最后一个孩子移到child的第一个位置
        if (!child->leaf)
            child->children[0] = sibling->children[sibling->p];

        // 步骤5：左兄弟sibling的最后一个关键字上移到父节点x的第idx-1个位置
        x->keys[idx - 1] = sibling->keys[sibling->p - 1];

        child->p++;  //child恢复正常，关键字数+1
        sibling->p--; //左兄弟关键字数-1
    }

    //向右兄弟借关键字
    void BorrowRight(BTreeNode* x, int idx)
    {
        int t = ceil(m / 2.0); // 最小度数t
        BTreeNode* child = x->children[idx]; //关键字数不足的节点
        BTreeNode* sibling = x->children[idx + 1]; //右兄弟节点

        //父节点x的第idx个关键字下移到child的最后一个位置
        child->keys[child->p] = x->keys[idx];
        //child不是叶节点，右兄弟sibling的第一个孩子移到child的最后一个位置
        if (!child->leaf)
        {
            child->children[child->p + 1] = sibling->children[0];
        }
        //右兄弟sibling的第一个关键字上移到父节点x的第idx个位置
        x->keys[idx] = sibling->keys[0];

        //右兄弟sibling的关键字前移，填补第一个位置
        for (int i = 1; i < sibling->p; i++)
            sibling->keys[i - 1] = sibling->keys[i];
        //右兄弟sibling不是叶节点，孩子指针也前移，填补第一个位置
        if (!sibling->leaf) {
            for (int i = 1; i <= sibling->p; i++) {
                sibling->children[i - 1] = sibling->children[i];
            }
        }

        child->p++; //child恢复正常，关键字数+1
        sibling->p--; //右兄弟关键字数-1
    }

    //合并子节点
    void Together(BTreeNode* x, int idx) {
        int t = ceil(m / 2.0); // 最小度数t=2
        BTreeNode* child = x->children[idx];   //关键字数不足的节点  
        BTreeNode* sibling = x->children[idx + 1]; //右兄弟节点

        //父节点x的第idx个关键字下移到child的中间位置
        child->keys[t - 1] = x->keys[idx];
        //复制右兄弟sibling的所有关键字到child的后面
        for (int i = 0; i < sibling->p; i++)
            child->keys[i + t] = sibling->keys[i];
        //child不是叶节点，复制sibling的所有孩子到child的后面
        if (!child->leaf) {
            for (int i = 0; i <= sibling->p; i++) {
                child->children[i + t] = sibling->children[i];
            }
        }

        //父节点x的关键字前移，填补被下移的第idx个位置
        for (int i = idx + 1; i < x->p; i++)
            x->keys[i - 1] = x->keys[i];
        //父节点x的孩子指针前移，填补被合并的sibling位置
        for (int i = idx + 2; i <= x->p; i++)
            x->children[i - 1] = x->children[i];

        //更新关键字数，child = 自身+兄弟+父节点下移的1个
        child->p += sibling->p + 1;
        x->p--; // 父节点关键字数-1
        delete sibling; // 释放被合并的兄弟节点内存
    }

    //填充关键字数不足的节点
    void Fill(BTreeNode* x, int idx) {
        int t = ceil(m / 2.0); // 最小度数t=2
        //有≥t-1个关键字且左兄弟有多余关键字
        if (idx != 0 && x->children[idx - 1]->p >= t)
            BorrowLeft(x, idx);
        //有≥t-1个关键字且右兄弟有多余关键字
        else if (idx != x->p && x->children[idx + 1]->p >= t)
            BorrowRight(x, idx);
        //左右兄弟都无多余关键字，合并
        else {
            if (idx != x->p)
            {
                Together(x, idx); // 右兄弟存在，合并当前与右兄弟
            }
            else
            {
                Together(x, idx - 1); // 右兄弟不存在，合并当前与左兄弟
            }
        }
    }

    //递归删除节点内关键字
    void remove(BTreeNode* x, int k) {
        int t = ceil(m / 2.0); // 最小度数t
        int idx = FindKey(x, k); // 找到k在x中的索引,即插入位置

        //k在当前节点x中时
        if (idx < x->p && x->keys[idx] == k)
        {
            if (x->leaf)//x是叶子节点，直接删除关键字
            {
                for (int i = idx + 1; i < x->p; i++)
                {
                    x->keys[i - 1] = x->keys[i];//关键字前移，填补被删除的idx位置
                }
                x->p--; //关键字数-1
            }
            else {
                //x不是叶节点，用前驱/后继替换后删除
                BTreeNode* leftChild = x->children[idx];//左孩子
                BTreeNode* rightChild = x->children[idx + 1];//右孩子

                if (leftChild->p >= t)//左孩子关键字≥t-1个，用前驱替换k
                {
                    int pred = GetLeft(leftChild); // 获取前驱
                    x->keys[idx] = pred; // 前驱替换当前关键字k
                    remove(leftChild, pred); // 递归删除左孩子中的前驱
                }

                else if (rightChild->p >= t)//右孩子关键字≥t-1个，用后继替换k
                {
                    int succ = GetRight(rightChild); //获取后继
                    x->keys[idx] = succ; //后继替换当前关键字k
                    remove(rightChild, succ); //递归删除右孩子中的后继
                }

                else  //左右孩子都不够，合并左右孩子后删除
                {
                    Together(x, idx); // 合并左孩子、当前关键字k、右孩子
                    remove(leftChild, k); // 递归删除合并后的左孩子中的k
                }
            }
        }
        //k不在当前节点x中
        else {
            if (x->leaf)//叶节点未找到k
            {
                return; //直接返回
            }
            bool isLastChild = (idx == x->p); //判断idx是否是最后一个孩子索引
            if (x->children[idx]->p < t)
            {
                Fill(x, idx);// 若目标子节点关键字数<t-1，先填充子节点
            }
            if (isLastChild && idx > x->p) //若原idx是最后一个孩子，调整idx为新的最后一个
            {
                idx--;
            }
            remove(x->children[idx], k); // 递归删除目标子节点中的k
        }
    }

public:
    //构造
    BTree(int mm = 4) :m(mm), root(nullptr), B(nullptr), size(0) {}
    //析构
    ~BTree()
    {
        destroyBTreeNode(root);
        if (B)
        {
            delete[]B;//数组非空，释放内存
        }
    }
    //创建空B-树
    void Create() {
        root = nullptr;
        size = 0;
        if (B)
        { //数组非空，释放内存
            delete[]B;
            B = nullptr;
        }
    }

    //查找关键值为k的元素，找到则将值存入e并返回true，否则返回false
    bool Search(int k, int& e) {
        BTreeNode* current = root; // 从根节点开始遍历
        while (current) { // 节点非空则继续查找
            int i = 0;
            // 找到第一个不小于k的关键字索引
            while (i < current->p && current->keys[i] < k) i++;
            // 若找到k
            if (i < current->p && current->keys[i] == k) {
                e = current->keys[i]; // 存入找到的值
                return true;
            }
            current = current->children[i]; // 进入对应子节点继续查找
        }
        return false;
    }

    // 插入e
    void Insert(int e) {
        if (!root) //树为空，创建根节点
        {
            root = new BTreeNode(m, true); //初始根节点是叶节点
            root->keys[0] = e; // 存第一个关键字
            root->p = 1; // 关键字数1
            size = 1; // 树总元素数1
            B = new int[1]; // 分配元素数组，大小1
            B[0] = e; // 备份第一个元素
            return;
        }
        if (root->p == m - 1) //根节点满,关键字数=m-1，分裂根节点
        {
            BTreeNode* newRoot = new BTreeNode(m, false); //新根不是叶节点
            newRoot->children[0] = root; //原根作为新根的第一个孩子
            SplitChild(newRoot, 0, root); //分裂原根

            // 确定e插入位置
            int i = 0;
            if (newRoot->keys[0] < e)
            {
                i++;
            }
            InsertNonFull(newRoot->children[i], e); //插入到对应子节点
            root = newRoot; // 更新根节点为新根
        }
        //根节点没满，直接插入到对应节点
        else {
            InsertNonFull(root, e);
        }
        //处理数组执行插入
        size++; // 总元素数+1
        int* newB = new int[size]; // 分配新数组大小为size
        for (int i = 0; i < size - 1; i++)
        {
            newB[i] = B[i]; // 复制旧数组元素到新数组
        }
        newB[size - 1] = e; // 添加新元素e到末尾
        if (B)
        {
            delete[]B; // 释放旧数组内存
        }
        B = newB; //更新B为新数组
    }

    //删除关键值为k的元素，找到则存入e并返回1，否则返回0
    int Delete(int k, int& e)
    {
        if (!root)
        {
            return 0; //树为空，删除失败
        }

        int tempE;
        //查找k是否存在，不存在则返回0
        if (!Search(k, tempE))
        {
            return 0;
        }
        e = tempE; //存储删除的关键字
        remove(root, k); //调用递归删除函数删除

        // 删除后根节点关键字数为0，更新根
        if (root->p == 0)
        {
            BTreeNode* temp = root;
            //根不是叶节点，孩子成为新根，若根是叶节点直接置空
            root = root->leaf ? nullptr : root->children[0];
            delete temp;
        }
        //处理数组执行删除
        if (size == 0)
        {
            return 1; // 空树无需处理数组
        }
        int* newArr = new int[size - 1]; //分配新数组，大小为size-1
        int idx = 0; // 新数组的索引
        for (int i = 0; i < size; i++)
        {
            if (B[i] != k)
            {
                newArr[idx++] = B[i];// 遍历旧数组，跳过k，复制其他元素到新数组
            }
        }
        delete[]B; // 释放旧数组内存
        B = newArr; // 更新B为新数组
        size--; // 总元素数-1
        return 1; // 删除成功
    }

    //升序输出所有元素
    void Ascend() {
        if (size == 0)//空树
        {
            return;
        }
        sort(B, B + size); //升序排序
        // 遍历输出所有元素
        for (int i = 0; i < size; i++)
        {
            cout << B[i] << " ";
        }
        cout << endl;
    }
};
// 生成递增数组
void genIncrArray(int* arr, int N) {
    for (int i = 0; i < N; i++)
        arr[i] = i;
}

// 打乱数组
void shuffleArray(int* arr, int N) {
    for (int i = N - 1; i > 0; i--) {
        int j = randInt(0, i);
        swap(arr[i], arr[j]);
    }
}

// 生成1000个查找键
void genSearchKeys(int* keys, int* arr, int N) {
    for (int i = 0; i < 1000; i++)
        keys[i] = arr[randInt(0, N - 1)];
}

// 测试B树性能
void testBTreePerf(BTree& tree, int* insertArr, int* searchKeys, int* deleteArr, int N,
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
    cout << "=== B树性能测试（N范围：10000~250000，间隔20000） ===" << endl;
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

        // 场景1：递增插+同序删
        BTree btree1;
        testBTreePerf(btree1, incArr, searchKeys, incArr, N, insertT, searchT, deleteT);
        cout << N << " | 场景1 | "
            << fixed << setprecision(4) << insertT << " | "
            << searchT << " | "
            << deleteT << endl;

        // 场景2：递增插+反序删
        BTree btree2;
        testBTreePerf(btree2, incArr, searchKeys, revArr, N, insertT, searchT, deleteT);
        cout << N << " | 场景2 | "
            << fixed << setprecision(4) << insertT << " | "
            << searchT << " | "
            << deleteT << endl;

        // 场景3：随机插+随机删
        BTree btree3;
        testBTreePerf(btree3, randArr, searchKeys, randArr, N, insertT, searchT, deleteT);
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