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