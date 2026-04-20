#include <stdio.h>
#include <stdlib.h>

typedef struct Node {
    int data;
    struct Node* firstChild;
    struct Node* nextSibling;
} Node;

Node* createNode(int data) {
    Node* new = (Node*)malloc(sizeof(Node));
    new->data = data;
    new->firstChild = NULL;
    new->nextSibling = NULL;
    return new;
}

Node* findNode(Node* root, int data) {
    if (!root) return NULL;
    if (root->data == data) return root;
    Node* found = findNode(root->firstChild, data);
    if (found) return found;
    return findNode(root->nextSibling, data);
}

void addChild(Node* parent, int data) {
    if (!parent) return;
    Node* child = createNode(data);
    if (!parent->firstChild) {
        parent->firstChild = child;
    } else {
        Node* temp = parent->firstChild;
        while (temp->nextSibling) temp = temp->nextSibling;
        temp->nextSibling = child;
    }
    printf("Добавлен %d как сын %d\n", data, parent->data);
}

void printTree(Node* root, int level) {
    if (!root) return;
    for (int i = 0; i < level; i++) printf("  ");
    printf("%d\n", root->data);
    printTree(root->firstChild, level + 1);
    printTree(root->nextSibling, level);
}

void freeSubtree(Node* root) {
    if (!root) return;
    freeSubtree(root->firstChild);
    freeSubtree(root->nextSibling);
    free(root);
}

int deleteNode(Node** root, int data) {
    if (!*root) return 0;
    
    if ((*root)->data == data) {
        freeSubtree(*root);
        *root = NULL;
        return 1;
    }
    
    // удаляем из списка детей (первый ребёнок)
    if ((*root)->firstChild && (*root)->firstChild->data == data) {
        Node* toDel = (*root)->firstChild;
        (*root)->firstChild = toDel->nextSibling;
        freeSubtree(toDel);
        return 1;
    }
    
    // удаляем из списка детей (не первый)
    Node* prev = (*root)->firstChild;
    if (prev) {
        Node* curr = prev->nextSibling;
        while (curr) {
            if (curr->data == data) {
                prev->nextSibling = curr->nextSibling;
                freeSubtree(curr);
                return 1;
            }
            prev = curr;
            curr = curr->nextSibling;
        }
    }
    
    // рекурсивно ищем в детях и братьях
    if (deleteNode(&((*root)->firstChild), data)) return 1;
    return deleteNode(&((*root)->nextSibling), data);
}

int treeDepth(Node* root) {
    if (!root) return -1;
    int maxDepth = -1;
    Node* child = root->firstChild;
    while (child) {
        int d = treeDepth(child);
        if (d > maxDepth) maxDepth = d;
        child = child->nextSibling;
    }
    return maxDepth + 1;
}

int main() {
    Node* root = NULL;
    int choice, val, parentVal;
    
    while (1) {
        printf("\n1-корень 2-добавить 3-вывести 4-удалить 5-глубина 6-выход: ");
        scanf("%d", &choice);
        
        if (choice == 1) {
            if (root) {
                printf("Корень уже есть. Сначала удалите старый (пункт 4)\n");
            } else {
                printf("Значение корня: ");
                scanf("%d", &val);
                root = createNode(val);
                printf("Корень %d создан\n", val);
            }
        }
        else if (choice == 2) {
            if (!root) {
                printf("Сначала создайте корень (пункт 1)\n");
            } else {
                printf("Введите значение родителя: ");
                scanf("%d", &parentVal);
                Node* parent = findNode(root, parentVal);
                if (!parent) {
                    printf("Узел %d не найден\n", parentVal);
                } else {
                    printf("Значение нового узла: ");
                    scanf("%d", &val);
                    addChild(parent, val);
                }
            }
        }
        else if (choice == 3) {
            if (!root) {
                printf("Дерево пусто\n");
            } else {
                printf("\nДерево:\n");
                printTree(root, 0);
            }
        }
        else if (choice == 4) {
            if (!root) {
                printf("Дерево пусто\n");
            } else {
                printf("Введите значение узла для удаления: ");
                scanf("%d", &val);
                if (deleteNode(&root, val)) {
                    printf("Узел %d удалён вместе с поддеревом\n", val);
                } else {
                    printf("Узел %d не найден\n", val);
                }
            }
        }
        else if (choice == 5) {
            int depth = treeDepth(root);
            if (depth == -1) {
                printf("Глубина пустого дерева: -1 (не определено)\n");
            } else {
                printf("Глубина дерева (корень на глубине 0): %d\n", depth);
            }
        }
        else if (choice == 6) {
            freeSubtree(root);
            printf("Выход\n");
            break;
        }
        else {
            printf("Неверный выбор\n");
        }
    }
    return 0;
}