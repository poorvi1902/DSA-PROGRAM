#include <stdio.h>
#include <stdlib.h>
#include <string.h>
 
typedef struct BSTNode {
   int key;
   char info[100];
   struct BSTNode *left;
   struct BSTNode *right;
} BSTNode;
 
BSTNode* createNode(int key, const char *info) {
   BSTNode *newNode = (BSTNode *)malloc(sizeof(BSTNode));
   newNode->key = key;
   strcpy(newNode->info, info);
   newNode->left = NULL;
   newNode->right = NULL;
   return newNode;
}
 
BSTNode* insert(BSTNode *root, int key, const char *info) {
   if (root == NULL) {
       printf("Inserted node with Key %d successfully.\n", key);
       return createNode(key, info);
   }
 
   if (key < root->key) {
       root->left = insert(root->left, key, info);
   } else if (key > root->key) {
       root->right = insert(root->right, key, info);
   } else {
       printf("Duplicate key! Key %d already exists. Skipping insertion.\n", key);
   }
   return root;
}
 
void inorder(BSTNode *root) {
   if (root != NULL) {
       inorder(root->left);
       printf("%-10d %-35s\n", root->key, root->info);
       inorder(root->right);
   }
}
 
void preorder(BSTNode *root) {
   if (root != NULL) {
       printf("%-10d %-35s\n", root->key, root->info);
       preorder(root->left);
       preorder(root->right);
   }
}
 
BSTNode* search(BSTNode *root, int key) {
   if (root == NULL || root->key == key) {
       return root;
   }
 
   if (key < root->key) {
       return search(root->left, key);
   }
   return search(root->right, key);
}
 
void freeTree(BSTNode *root) {
   if (root != NULL) {
       freeTree(root->left);
       freeTree(root->right);
       free(root);
   }
}
 
int main() {
   BSTNode *root = NULL;
   int choice, key;
   char info[100];
 
   while (1) {
       printf("\n======= HIERARCHICAL DATA MANAGER (BST) =======\n");
       printf("1. Insert Information\n");
       printf("2. Inorder Traversal (Sorted Display)\n");
       printf("3. Preorder Traversal (Hierarchical Order)\n");
       printf("4. Quick Search by Key\n");
       printf("5. Exit\n");
       printf("Enter your choice (1-5): ");
 
       if (scanf("%d", &choice) != 1) {
           printf("Invalid input! Exiting.\n");
           break;
       }
 
       switch (choice) {
           case 1:
               printf("Enter numeric key (e.g., Department/Unit ID): ");
               scanf("%d", &key);
               printf("Enter Information/Label: ");
               scanf(" %[^\n]", info);
               root = insert(root, key, info);
               break;
 
           case 2:
               if (root == NULL) {
                   printf("\nTree is empty! No records to display.\n");
               } else {
                   printf("\n%-10s %-35s\n", "Key", "Information");
                   printf("---------------------------------------------\n");
                   inorder(root);
               }
               break;
 
           case 3:
               if (root == NULL) {
                   printf("\nTree is empty! No records to display.\n");
               } else {
                   printf("\n%-10s %-35s\n", "Key", "Information");
                   printf("---------------------------------------------\n");
                   preorder(root);
               }
               break;
 
           case 4:
               if (root == NULL) {
                   printf("\nTree is empty!\n");
               } else {
                   printf("Enter numeric key to search: ");
                   scanf("%d", &key);
                   BSTNode *result = search(root, key);
                   if (result != NULL) {
                       printf("\nRecord Found!\n");
                       printf("Key        : %d\n", result->key);
                       printf("Information: %s\n", result->info);
                   } else {
                       printf("\nRecord with Key %d not found.\n", key);
                   }
               }
               break;
 
           case 5:
               freeTree(root);
               printf("Exiting Hierarchical Manager. Goodbye!\n");
               return 0;
 
           default:
               printf("Invalid choice! Choose between 1 and 5.\n");
       }
   }
 
   freeTree(root);
   return 0;
}
