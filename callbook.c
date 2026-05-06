#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME 100
#define MAX_PHONE 30
#define MAX_MEMO 200
#define FILENAME "contacts.txt"

typedef struct {
    char name[MAX_NAME];
    char phone[MAX_PHONE];
    char memo[MAX_MEMO];
} element;

typedef struct TreeNode {
    element key;
    struct TreeNode *left, *right;
} TreeNode;

int compare(element e1, element e2) {
    return strcmp(e1.name, e2.name);
}

TreeNode* new_node(element item) {
    TreeNode* temp = (TreeNode*)malloc(sizeof(TreeNode));
    temp->key = item;
    temp->left = temp->right = NULL;
    return temp;
}

TreeNode* insert_node(TreeNode* node, element key) {
    if (node == NULL) return new_node(key);
    if (compare(key, node->key) < 0)
        node->left = insert_node(node->left, key);
    else if (compare(key, node->key) > 0)
        node->right = insert_node(node->right, key);
    return node;
}

TreeNode* search(TreeNode* root, element key) {
    TreeNode* p = root;
    while (p != NULL) {
        if (compare(key, p->key) == 0) return p;
        else if (compare(key, p->key) < 0) p = p->left;
        else p = p->right;
    }
    return NULL;
}

TreeNode* min_value_node(TreeNode* node) {
    TreeNode* current = node;
    while (current->left != NULL)
        current = current->left;
    return current;
}

TreeNode* delete_node(TreeNode* root, element key) {
    if (root == NULL) return root;
    if (compare(key, root->key) < 0)
        root->left = delete_node(root->left, key);
    else if (compare(key, root->key) > 0)
        root->right = delete_node(root->right, key);
    else {
        if (root->left == NULL) {
            TreeNode* temp = root->right;
            free(root);
            return temp;
        } else if (root->right == NULL) {
            TreeNode* temp = root->left;
            free(root);
            return temp;
        }
        TreeNode* temp = min_value_node(root->right);
        root->key = temp->key;
        root->right = delete_node(root->right, temp->key);
    }
    return root;
}

void display(TreeNode* p) {
    if (p != NULL) {
        display(p->left);
        printf("이름: %s, 전화번호: %s, 메모: %s\n", p->key.name, p->key.phone, p->key.memo);
        display(p->right);
    }
}

int count_nodes(TreeNode* root) {
    if (root == NULL) return 0;
    return 1 + count_nodes(root->left) + count_nodes(root->right);
}

int tree_height(TreeNode* root) {
    if (root == NULL) return 0;
    int left = tree_height(root->left);
    int right = tree_height(root->right);
    return (left > right ? left : right) + 1;
}

void save_tree(FILE* fp, TreeNode* root) {
    if (root != NULL) {
        save_tree(fp, root->left);
        fprintf(fp, "%s|%s|%s\n", root->key.name, root->key.phone, root->key.memo);
        save_tree(fp, root->right);
    }
}

TreeNode* load_tree_from_file() {
    FILE* fp = fopen(FILENAME, "r");
    if (fp == NULL) return NULL;

    TreeNode* root = NULL;
    element temp;
    while (fscanf(fp, "%[^|]|%[^|]|%[^\n]\n", temp.name, temp.phone, temp.memo) == 3) {
        root = insert_node(root, temp);
    }

    fclose(fp);
    return root;
}

void menu() {
    printf("**** i: 입력, d: 삭제, s: 탐색, p: 출력, q: 종료****: ");
}

int main() {
    char command;
    element input;
    TreeNode* root = NULL;
    TreeNode* tmp;

    root = load_tree_from_file();

    do {
        menu();
        scanf(" %c", &command); // 공백으로 개행 제거

        switch (command) {
            case 'i':
                printf("이름 입력: ");
                scanf("%s", input.name);
                getchar(); // 개행 제거

                printf("전화번호 입력: ");
                scanf("%s", input.phone);
                getchar();

                printf("메모 입력: ");
                gets(input.memo);  // 사용자가 원하는 방식대로 유지

                root = insert_node(root, input);
                break;

            case 'd':
                printf("삭제할 이름 입력: ");
                scanf("%s", input.name);
                getchar();
                root = delete_node(root, input);
                break;

            case 's':
                printf("탐색할 이름 입력: ");
                scanf("%s", input.name);
                getchar();
                tmp = search(root, input);
                if (tmp != NULL)
                    printf(">> %s: %s (%s)\n", tmp->key.name, tmp->key.phone, tmp->key.memo);
                else
                    printf("찾을 수 없습니다.\n");
                break;

            case 'p':
                printf("===== 연락처 목록 =====\n");
                display(root);
                printf("노드 수: %d\n", count_nodes(root));
                printf("트리 높이: %d\n", tree_height(root));
                printf("=======================\n");
                break;

            case 'q': {
                printf("프로그램 종료. 트리 저장 중...\n");
                FILE* fp = fopen(FILENAME, "w");
                if (fp != NULL) {
                    save_tree(fp, root);
                    fclose(fp);
                    printf("저장 완료.\n");
                } else {
                    printf("파일 저장 실패.\n");
                }
                break;
            }

            default:
                printf("알 수 없는 명령입니다.\n");
        }

    } while (command != 'q');

    return 0;
}

