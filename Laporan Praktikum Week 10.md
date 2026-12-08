# <h1 align="center">Laporan Praktikum Modul 9 & 10 - TREE (BAGIAN PERTAMA)  </h1>
<p align="center">Hably Arkan El Hady -109082500204 </p>

## Dasar Teori Tree 
## A. Pohon (Tree)
Pohon atau tree adalah struktur data hierarkis yang terdiri atas simpul-simpul yang saling terhubung melalui simpul induk dan simpul anak, sedangkan simpul paling atas disebut root[1]. Pada pohon umum, simpul dapat memiliki beberapa anak; pada pohon biner, setiap simpul memiliki paling banyak dua anak. Pohon digunakan untuk merepresentasikan data yang memiliki hubungan bertingkat, seperti struktur organisasi dan pencarian data[2].

Istilah penting pada pohon meliputi node, root, parent, child, leaf, subtree, dan level. Leaf merupakan simpul yang tidak memiliki anak, sedangkan subtree adalah bagian pohon yang memiliki simpul sebagai akar bagi bagian tersebut.

## B. Binary Search Tree (BST)
Binary Search Tree adalah pohon biner dengan aturan bahwa nilai pada simpul kiri harus lebih kecil daripada nilai simpul induk, sedangkan nilai pada simpul kanan harus lebih besar[1]. Pada umumnya, operasi pencarian, penyisipan, dan penghapusan pada BST dilakukan dengan membandingkan nilai data sehingga pencarian dapat berulang pada bagian kiri atau kanan pohon.

Traversal digunakan untuk mengunjungi seluruh simpul dalam pohon. In-order mengunjungi anak kiri, simpul sekarang, kemudian anak kanan, sehingga pada BST menghasilkan data secara terurut. Pre-order mengunjungi simpul sekarang terlebih dahulu, kemudian anak kiri dan kanan, sedangkan post-order mengunjungi anak kiri dan kanan sebelum simpul sekarang.


### A. Komponen Dasar Pohon<br/>
Pohon tersusun dari node yang menyimpan data dan hubungan antarnode. Root adalah node paling atas, parent adalah node yang memiliki anak, sedangkan child adalah node yang terhubung langsung di bawah parent. Node tanpa anak disebut leaf.

#### 1. Root dan Subtree
Root menjadi titik awal penelusuran tree. Setiap node beserta seluruh keturunannya dapat dipandang sebagai subtree.
#### 2. Parent, Child, dan Leaf
Hubungan parent-child menunjukkan hierarki node. Leaf tidak mempunyai child dan menjadi ujung cabang tree.
#### 3. Level dan Kedalaman
Level menunjukkan posisi node dari root. Kedalaman maksimum tree ditentukan oleh jalur terpanjang dari root menuju leaf.

### B. Operasi Binary Search Tree<br/>
BST menyimpan nilai berdasarkan aturan perbandingan: nilai lebih kecil berada di subtree kiri dan nilai lebih besar berada di subtree kanan. Aturan ini digunakan saat penyisipan dan pencarian.

#### 1. Penyisipan dan Pencarian
Penyisipan membandingkan nilai baru dengan node yang sedang diperiksa, lalu melanjutkan ke subtree kiri atau kanan. Pencarian mengikuti aturan yang sama sampai nilai ditemukan atau mencapai subtree kosong.
#### 2. Penghapusan Node
Penghapusan memiliki tiga kondisi utama: node leaf, node dengan satu child, dan node dengan dua child. Pada kondisi dua child, node dapat digantikan oleh penerusnya, yaitu nilai terkecil pada subtree kanan.
#### 3. Traversal
In-order mengunjungi kiri-root-kanan, pre-order mengunjungi root-kiri-kanan, dan post-order mengunjungi kiri-kanan-root. Pada BST, traversal in-order menghasilkan nilai terurut.

## Guided 1

// Source code Guided 1: bst.h, bst.cpp, dan main.cpp

```C++
source code guided 1
//bst.h
#ifndef BST_H
#define BST_H
#define Nil NULL

#include <iostream>
using namespace std;

typedef struct BST *node;

struct BST
{
    int angka;
    node left, right;
};

typedef node BinTree;

bool isEmpty(BinTree tree);
void createTree(BinTree &tree);
node alokasi(int angka);
void dealokasi(node nodeHapus);

void insertNode(BinTree &tree, node nodeBaru);
void searchByData(BinTree tree, int angka);
void preOrder(BinTree tree);
void inOrder(BinTree tree);
void postOrder(BinTree tree);

bool deleteNode(BinTree &tree, int angka);
node mostRight(BinTree tree);
node mostLeft(BinTree tree);
void deleteTree(BinTree &tree);
int size(BinTree tree);
int height(BinTree tree);
#endif

//bst.cpp
#include "bst.h"
#include <iostream>

using namespace std;

bool isEmpty(BinTree tree)
{
    if (tree == Nil)
    {
        return true;
    }
    else
    {
        return false;
    }
}

void createTree(BinTree &tree)
{
    tree = Nil;
}

node alokasi(int angkaInput)
{
    node nodeBaru = new BST;
    nodeBaru->angka = angkaInput;
    nodeBaru->left = Nil;
    nodeBaru->right = Nil;
    return nodeBaru;
}

void dealokasi(node nodeHapus)
{
    delete nodeHapus;
}

void insertNode(BinTree &tree, node nodeBaru)
{
    if (tree == Nil)
    {
        tree = nodeBaru;
        cout << "Node " << nodeBaru->angka << " berhasil ditambahkan ke dalam tree!" << endl;
        return;
    }
    else if (nodeBaru->angka < tree->angka)
    {
        insertNode(tree->left, nodeBaru);
    }
    else if (nodeBaru->angka > tree->angka)
    {
        insertNode(tree->right, nodeBaru);
    }
}

void searchByData(BinTree tree, int angkaCari)
{
    if (isEmpty(tree) == true)
    {
        cout << "Tree kosong!" << endl;
    }
    else
    {
        node nodeBantu = tree;
        node parent = Nil;
        bool ketemu = false;
        while (nodeBantu != Nil)
        {
            if (angkaCari < nodeBantu->angka)
            {
                parent = nodeBantu;
                nodeBantu = nodeBantu->left;
            }
            else if (angkaCari > nodeBantu->angka)
            {
                parent = nodeBantu;
                nodeBantu = nodeBantu->right;
            }
            else if (angkaCari == nodeBantu->angka)
            {
                ketemu = true;
                break;
            }
        }
        if (ketemu == false)
        {
            cout << "Data tidak ditemukan" << endl;
        }
        else if (ketemu == true)
        {
            cout << "Data ditemukan didalam tree!" << endl;
            cout << "Data Angka : " << nodeBantu->angka << endl;

            // menampilkan parentnya & pengecekan sibling
            node sibling = Nil;
            if (parent != Nil)
            {
                cout << "Parent : " << parent->angka << endl;
                if (parent->left == nodeBantu)
                {
                    sibling = parent->right;
                }
                else if (parent->right == nodeBantu)
                {
                    sibling = parent->left;
                }
            }
            else
            {
                cout << "Parent : - (node root)" << endl;
            }

            // menampilkan siblingnya
            if (sibling != Nil)
            {
                cout << "Sibling : " << sibling->angka << endl;
            }
            else
            {
                cout << "Sibling : - " << endl;
            }

            // menampilkan childnya
            if (nodeBantu->left != Nil)
            {
                cout << "Child kiri : " << nodeBantu->left->angka << endl;
            }
            else if (nodeBantu->left == Nil)
            {
                cout << "Child kiri : -" << endl;
            }
            if (nodeBantu->right != Nil)
            {
                cout << "Child kanan : " << nodeBantu->right->angka << endl;
            }
            else if (nodeBantu->right == Nil)
            {
                cout << "Child kanan : -" << endl;
            }
        }
    }
}

void preOrder(BinTree tree)
{ // tengah - kiri - kanan atau root - child kiri - child kanan
    if (tree == Nil)
    {
        return;
    }
    cout << tree->angka << " - ";
    preOrder(tree->left);
    preOrder(tree->right);
}

void inOrder(BinTree tree)
{ // kiri - tengah - kanan atau child kiri - root - child kanan
    if (tree == Nil)
    {
        return;
    }
    inOrder(tree->left);
    cout << tree->angka << " - ";
    inOrder(tree->right);
}

void postOrder(BinTree tree)
{ // kiri - kanan - tengah atau child kiri - child kanan - root
    if (tree == Nil)
    {
        return;
    }
    postOrder(tree->left);
    postOrder(tree->right);
    cout << tree->angka << " - ";
}

bool deleteNode(BinTree &tree, int angka)
{
    if (tree == Nil)
    {
        return false; // data tidak ditemukan di subtree ini
    }
    else
    {
        if (angka < tree->angka)
        {
            return deleteNode(tree->left, angka);
        }
        else if (angka > tree->angka)
        {
            return deleteNode(tree->right, angka);
        }
        else
        {
            // jika node yang mau dihapus ditemukan
            // Case 1 : node yang mau dihapus adalah leaf
            if (tree->left == Nil && tree->right == Nil)
            {
                node tmp = tree;
                tree = Nil;
                dealokasi(tmp);
            }
            // Case 2 : node yang mau dihapus hanya punya right child
            else if (tree->left == Nil)
            {
                node tmp = tree;
                tree = tree->right;
                dealokasi(tmp);
            }
            // Case 3 : node yang mau dihapus hanya punya left child
            else if (tree->right == Nil)
            {
                node tmp = tree;
                tree = tree->left;
                dealokasi(tmp);
            }
            // Case 4 : jika node yang mau dihapus punya dua child, maka ambil mostleft dari subtree kanan untuk menggantikan node yang mau dihapus
            else
            {
                // mostleft dari subtree kanan = node successor (node penerus)
                node successor = mostLeft(tree->right);
                // salin data successor ke node saat ini
                tree->angka = successor->angka;
                // hapus successor pada subtree kanan
                return deleteNode(tree->right, successor->angka);
            }
            return true; // berhasil dihapus
        }
    }
}

node mostRight(BinTree tree)
{
    while (tree->right != Nil)
    {
        tree = tree->right;
    }
    return tree;
}

node mostLeft(BinTree tree)
{
    while (tree->left != Nil)
    {
        tree = tree->left;
    }
    return tree;
}

void deleteTree(BinTree &tree)
{
    if (tree == Nil)
    {
        return;
    }
    else
    {
        deleteTree(tree->left);
        deleteTree(tree->right);
        dealokasi(tree);
        tree = Nil;
    }
}

int size(BinTree tree)
{ // mengembalikan jumlah semua node
    if (isEmpty(tree) == true)
    {
        return 0;
    }
    else
    {
        return 1 + size(tree->left) + size(tree->right);
    }
    cout << endl;
}

int height(BinTree tree)
{ // mengembalikan jumlah level tree
    if (isEmpty(tree) == true)
    {
        return -1; // tree kosong jika height = -1
    }
    else
    {
        int hl = height(tree->left);
        int hr = height(tree->right);
        int maxHeight;
        if (hl > hr)
        {
            maxHeight = hl;
        }
        else
        {
            maxHeight = hr;
        }
        return 1 + maxHeight;
    }
    cout << endl;
}

//main.cpp

#include <iostream>
#include "bst.h"

using namespace std;

int main()
{
    BinTree tree;
    createTree(tree);

    int pilih, angka;

    do
    {
        cout << "========= MENU BST =========" << endl;
        cout << "1. Insert Node" << endl;
        cout << "2. Delete Node" << endl;
        cout << "3. Search Data" << endl;
        cout << "4. Tampilkan PreOrder" << endl;
        cout << "5. Tampilkan InOrder" << endl;
        cout << "6. Tampilkan PostOrder" << endl;
        cout << "7. Size Tree (jumlah node)" << endl;
        cout << "8. Height Tree (tinggi level)" << endl;
        cout << "9. Tampilkan mostright" << endl;
        cout << "10. Tampilkan mostleft" << endl;
        cout << "11. Delete Seluruh Tree" << endl;
        cout << "0. Keluar" << endl;
        cout << "pilihan anda : ";
        cin >> pilih;
        cout << endl;

        switch (pilih)
        {
        case 1:
            cout << "Masukkan angka: ";
            cin >> angka;
            insertNode(tree, alokasi(angka));
            cout << endl;
            break;

        case 2:
            if (isEmpty(tree) == true)
            {
                cout << "Tree kosong!" << endl;
            }
            else
            {
                cout << "Masukkan angka yang ingin dihapus: ";
                cin >> angka;
                if (deleteNode(tree, angka))
                {
                    cout << "Data " << angka << " berhasil dihapus!" << endl;
                }
                else
                {
                    cout << "Data " << angka << " tidak ditemukan!" << endl;
                }
            }
            cout << endl;
            break;

        case 3:
            if (isEmpty(tree) == true)
            {
                cout << "Tree kosong!" << endl;
            }
            else
            {
                cout << "Masukkan angka yang ingin dicari: ";
                cin >> angka;
                searchByData(tree, angka);
            }
            cout << endl;
            break;

        case 4:
            if (isEmpty(tree) == true)
            {
                cout << "Tree kosong!" << endl;
            }
            else
            {
                cout << "PreOrder : ";
                preOrder(tree);
                cout << endl;
            }
            cout << endl;
            break;

        case 5:
            if (isEmpty(tree) == true)
            {
                cout << "Tree kosong!" << endl;
            }
            else
            {
                cout << "InOrder : ";
                inOrder(tree);
                cout << endl;
            }
            cout << endl;
            break;

        case 6:
            if (isEmpty(tree) == true)
            {
                cout << "Tree kosong!" << endl;
            }
            else
            {
                cout << "PostOrder : ";
                postOrder(tree);
                cout << endl;
            }
            cout << endl;
            break;

        case 7:
            cout << "Size Tree = " << size(tree) << endl;
            cout << endl;
            break;

        case 8:
            cout << "Height Tree = " << height(tree) << endl;
            cout << endl;
            break;

        case 9:
            if (isEmpty(tree) == true)
            {
                cout << "Tree kosong!" << endl;
                cout << endl;
            }
            else
            {
                cout << "Mostright : " << mostRight(tree)->angka << endl;
                cout << endl;
            }
            break;

        case 10:
            if (isEmpty(tree) == true)
            {
                cout << "Tree kosong!" << endl;
                cout << endl;
            }
            else
            {
                cout << "Mostleft : " << mostLeft(tree)->angka << endl;
                cout << endl;
            }
            break;

        case 11:
            if (isEmpty(tree) == true)
            {
                cout << "Tree kosong!" << endl;
            }
            else
            {
                deleteTree(tree);
                cout << "Seluruh tree berhasil dihapus!" << endl;
            }
            cout << endl;
            break;

        case 0:
            cout << "Keluar dari program..." << endl;
            break;

        default:
            cout << "Pilihan tidak valid!" << endl;
            break;
        }

    } while (pilih != 0);

    return 0;
}


```
penjelasan singkat guided 1
Mengimplementasikan Binary Search Tree menggunakan linked list. Setiap node menyimpan satu nilai beserta pointer ke anak kiri dan anak kanan. Program menyediakan menu untuk menambahkan, mencari, dan menghapus node, menampilkan hasil traversal pre-order, in-order, dan post-order, menghitung jumlah node, serta menghitung tinggi pohon.

Nilai yang lebih kecil disimpan pada anak kiri dan nilai yang lebih besar disimpan pada anak kanan. Pencarian dilakukan dengan membandingkan nilai yang dicari dari node akar menuju subpohon kiri atau kanan. Penghapusan node menangani kasus node tanpa anak, satu anak, maupun dua anak, sedangkan nilai paling kiri dan paling kanan dicari dengan menelusuri pointer pohon.

## Unguided 

### 1. Buatlah ADT Binary Search Tree menggunakan Linked list sebagai berikut di dalam file “bstree.h”. Buatlah implementasi ADT Binary Search Tree pada file “bstree.cpp” dan cobalah hasil implementasi ADT pada file “main.cpp”
```C++
source code unguided 1
//bstree.h
#ifndef BSTREE_H
#define BSTREE_H

#define Nil nullptr

typedef int infotype;
typedef struct Node *address;

struct Node {
    infotype info;
    address left;
    address right;
};

address alokasi(infotype x);
void insertNode(address &root, infotype x);
address findNode(infotype x, address root);
void printInOrder(address root);

#endif

//bstree.cpp


#include <iostream>
#include "bstree.h"

address alokasi(infotype x) {
    address newNode = new Node;
    newNode->info = x;
    newNode->left = Nil;
    newNode->right = Nil;
    return newNode;
}

void insertNode(address &root, infotype x) {
    if (root == Nil) {
        root = alokasi(x);
    } else if (x < root->info) {
        insertNode(root->left, x);
    } else if (x > root->info) {
        insertNode(root->right, x);
    }
}

address findNode(infotype x, address root) {
    if (root == Nil || root->info == x) {
        return root;
    }

    if (x < root->info) {
        return findNode(x, root->left);
    }
    return findNode(x, root->right);
}

void printInOrder(address root) {
    if (root != Nil) {
        printInOrder(root->left);
        std::cout << root->info << " - ";
        printInOrder(root->right);
    }
}

//main.cpp
#include <iostream>
#include "bstree.h"

int main() {
    std::cout << "Hello World!" << std::endl;

    address root = Nil;
    insertNode(root, 1);
    insertNode(root, 2);
    insertNode(root, 6);
    insertNode(root, 4);
    insertNode(root, 5);
    insertNode(root, 3);
    insertNode(root, 6);
    insertNode(root, 7);

    printInOrder(root);
    std::cout << std::endl;
    return 0;
}



```
### Output Unguided 1 :

##### Output 1
![Output Unguided 1](<./UNGUIDED/UNGUIDED 1/Screenshot 2026-12-08 230940.png>)

### penjelasan unguided 1 
Mengimplementasikan Binary Search Tree menggunakan linked list. Setiap node memiliki nilai, pointer ke anak kiri, dan pointer ke anak kanan. Fungsi alokasi digunakan untuk membuat node baru, sedangkan fungsi insertNode menyisipkan data secara rekursif dengan nilai lebih kecil ditempatkan di anak kiri dan nilai lebih besar di anak kanan.

Nilai 6 yang disisipkan dua kali tidak akan membuat node baru karena fungsi insertNode hanya menerima nilai yang tidak sama dengan nilai pada node saat ini. Fungsi findNode digunakan untuk mencari data dengan membagi pencarian ke subpohon kiri atau kanan. Traversal in-order digunakan untuk menampilkan seluruh isi pohon secara terurut dari nilai terkecil hingga terbesar.

### 2. Buatlah fungsi untuk menghitung jumlah node dengan fungsi berikut. ➢ fungsi hitungJumlahNode( root:address ) : integer /* fungsi mengembalikan integer banyak node yang ada di dalam BST*/. ➢ fungsi hitungTotalInfo( root:address, start:integer ) : integer /* fungsi mengembalikan jumlah (total) info dari node-node yang ada di dalam BST*/ ➢ fungsi hitungKedalaman( root:address, start:integer ) : integer /* fungsi rekursif mengembalikan integer kedalaman maksimal dari binary tree */
```C++
source code unguided 2
//bstree.h

#ifndef BSTREE_H
#define BSTREE_H

#define Nil nullptr

typedef int infotype;
typedef struct Node *address;

struct Node {
    infotype info;
    address left;
    address right;
};

address alokasi(infotype x);
void insertNode(address &root, infotype x);
address findNode(infotype x, address root);
void printInOrder(address root);
int hitungJumlahNode(address root);
int hitungTotalInfo(address root, int start);
int hitungKedalaman(address root, int start);

#endif

//bstree.cpp
#include <iostream>
#include "bstree.h"

address alokasi(infotype x) {
    address newNode = new Node;
    newNode->info = x;
    newNode->left = Nil;
    newNode->right = Nil;
    return newNode;
}

void insertNode(address &root, infotype x) {
    if (root == Nil) {
        root = alokasi(x);
    } else if (x < root->info) {
        insertNode(root->left, x);
    } else if (x > root->info) {
        insertNode(root->right, x);
    }
}

address findNode(infotype x, address root) {
    if (root == Nil || root->info == x) {
        return root;
    }

    if (x < root->info) {
        return findNode(x, root->left);
    }
    return findNode(x, root->right);
}

void printInOrder(address root) {
    if (root != Nil) {
        printInOrder(root->left);
        std::cout << root->info << " - ";
        printInOrder(root->right);
    }
}

int hitungJumlahNode(address root) {
    if (root == Nil) {
        return 0;
    }
    return 1 + hitungJumlahNode(root->left) + hitungJumlahNode(root->right);
}

int hitungTotalInfo(address root, int start) {
    if (root == Nil) {
        return start;
    }

    start += root->info;
    start = hitungTotalInfo(root->left, start);
    return hitungTotalInfo(root->right, start);
}

int hitungKedalaman(address root, int start) {
    if (root == Nil) {
        return start;
    }

    int leftDepth = hitungKedalaman(root->left, start + 1);
    int rightDepth = hitungKedalaman(root->right, start + 1);
    return leftDepth > rightDepth ? leftDepth : rightDepth;
}

//main.cpp

#include <iostream>
#include "bstree.h"

int main() {
    std::cout << "Hello World!" << std::endl;

    address root = Nil;
    insertNode(root, 1);
    insertNode(root, 2);
    insertNode(root, 6);
    insertNode(root, 4);
    insertNode(root, 5);
    insertNode(root, 3);
    insertNode(root, 6);
    insertNode(root, 7);

    printInOrder(root);
    std::cout << std::endl;
    std::cout << "kedalaman : " << hitungKedalaman(root, 0) << std::endl;
    std::cout << "jumlah node : " << hitungJumlahNode(root) << std::endl;
    std::cout << "total : " << hitungTotalInfo(root, 0) << std::endl;
    return 0;
}
```
### Output Unguided 2 :

##### Output 1
![Output Unguided 2](<./UNGUIDED/UNGUIDED 2/Screenshot 2026-12-08 231055.png>)

### penjelasan unguided 2
Mengembangkan Binary Search Tree untuk menghitung informasi pada seluruh node. Fungsi hitungJumlahNode menjumlahkan satu node akar beserta jumlah node pada subpohon kiri dan kanan secara rekursif.

Fungsi hitungTotalInfo menjumlahkan nilai setiap node dengan membawa nilai akumulasi melalui parameter start. Fungsi hitungKedalaman menelusuri kedua subtree dan mengembalikan kedalaman maksimum. Pada data contoh, nilai 6 yang disisipkan dua kali hanya membentuk satu node, sehingga hasilnya adalah 7 node, total nilai 28, dan kedalaman maksimum 5.

### 3. Print tree secara pre-order dan post-order.
```C++
//bstree.h
#ifndef BSTREE_H
#define BSTREE_H

#define Nil nullptr

typedef int infotype;
typedef struct Node *address;

struct Node {
    infotype info;
    address left;
    address right;
};

address alokasi(infotype x);
void insertNode(address &root, infotype x);
address findNode(infotype x, address root);
void printInOrder(address root);
void printPreOrder(address root);
void printPostOrder(address root);
int hitungJumlahNode(address root);
int hitungTotalInfo(address root, int start);
int hitungKedalaman(address root, int start);

#endif

//bstree.cpp
#include <iostream>
#include "bstree.h"

address alokasi(infotype x) {
    address newNode = new Node;
    newNode->info = x;
    newNode->left = Nil;
    newNode->right = Nil;
    return newNode;
}

void insertNode(address &root, infotype x) {
    if (root == Nil) {
        root = alokasi(x);
    } else if (x < root->info) {
        insertNode(root->left, x);
    } else if (x > root->info) {
        insertNode(root->right, x);
    }
}

address findNode(infotype x, address root) {
    if (root == Nil || root->info == x) {
        return root;
    }
    if (x < root->info) {
        return findNode(x, root->left);
    }
    return findNode(x, root->right);
}

void printInOrder(address root) {
    if (root != Nil) {
        printInOrder(root->left);
        std::cout << root->info << " - ";
        printInOrder(root->right);
    }
}

void printPreOrder(address root) {
    if (root != Nil) {
        std::cout << root->info << " - ";
        printPreOrder(root->left);
        printPreOrder(root->right);
    }
}

void printPostOrder(address root) {
    if (root != Nil) {
        printPostOrder(root->left);
        printPostOrder(root->right);
        std::cout << root->info << " - ";
    }
}

int hitungJumlahNode(address root) {
    if (root == Nil) {
        return 0;
    }
    return 1 + hitungJumlahNode(root->left) + hitungJumlahNode(root->right);
}

int hitungTotalInfo(address root, int start) {
    if (root == Nil) {
        return start;
    }
    start += root->info;
    start = hitungTotalInfo(root->left, start);
    return hitungTotalInfo(root->right, start);
}

int hitungKedalaman(address root, int start) {
    if (root == Nil) {
        return start;
    }
    int leftDepth = hitungKedalaman(root->left, start + 1);
    int rightDepth = hitungKedalaman(root->right, start + 1);
    return leftDepth > rightDepth ? leftDepth : rightDepth;
}

//main.cpp
#include <iostream>
#include "bstree.h"

int main() {
    std::cout << "Hello World!" << std::endl;

    address root = Nil;
    insertNode(root, 6);
    insertNode(root, 4);
    insertNode(root, 7);
    insertNode(root, 2);
    insertNode(root, 5);
    insertNode(root, 1);
    insertNode(root, 3);

    std::cout << "Pre-order : ";
    printPreOrder(root);
    std::cout << std::endl;
    std::cout << "Post-order : ";
    printPostOrder(root);
    std::cout << std::endl;
    return 0;
}
```

### Output Unguided 3 :

##### Output 1:
![Output Unguided 3](<./UNGUIDED/UNGUIDED 3/Screenshot 2026-12-08 231208.png>)

### penjelasan unguided 3
Traversal pre-order mengunjungi root, subtree kiri, lalu subtree kanan. Traversal post-order mengunjungi subtree kiri, subtree kanan, lalu root. Pada tree contoh dengan root 6, hasil pre-order adalah 6, 4, 2, 1, 3, 5, 7; hasil post-order adalah 1, 3, 2, 5, 4, 7, 6.

## Kesimpulan
Praktikum ini menerapkan Binary Search Tree menggunakan linked list dan rekursi. Penyisipan serta pencarian mengikuti aturan nilai yang lebih kecil berada di subtree kiri dan nilai yang lebih besar berada di subtree kanan. Traversal in-order menghasilkan nilai terurut, sedangkan pre-order dan post-order mengunjungi node dengan urutan berbeda. Fungsi rekursif juga dapat digunakan untuk menghitung jumlah node, total nilai, dan kedalaman maksimum tree.

Queue menerapkan prinsip FIFO, yaitu elemen yang pertama masuk akan keluar lebih dahulu. Queue dapat diimplementasikan menggunakan linked list maupun array dengan mekanisme pergeseran atau melingkar.

## Referensi
[1] Triase. (2020). Diktat Edisi Revisi : STRUKTUR DATA. Medan: UNIVERSITAS ISLAM NEGERI SUMATERA UTARA MEDAN. 
<br>[2] Indahyati, Uce., Rahmawati Yunianita. (2020). "BUKU AJAR ALGORITMA DAN PEMROGRAMAN DALAM BAHASA C++". Sidoarjo: Umsida Press. Diakses pada 10 Maret 2024 melalui https://doi.org/10.21070/2020/978-623-6833-67-4.
