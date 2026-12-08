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