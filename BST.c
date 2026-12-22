#include <stdio.h>
#include <stdlib.h>
#include <string.h>
struct Node {
    char name[50];
    char phone[15];
    struct Node *left,*right;
};
struct Node* createNode(char name[],char phone[]) {
    struct Node *newNode;
    newNode=(struct Node*)malloc(sizeof(struct Node));
    strcpy(newNode->name,name);
    strcpy(newNode->phone,phone);
    newNode->left=NULL;
    newNode->right=NULL;
    return newNode;
}
struct Node* insert(struct Node *root,char name[],char phone[]) {
    if(root==NULL)
        return createNode(name,phone);
    if(strcmp(name,root->name)<0)
        root->left=insert(root->left,name,phone);
    else if(strcmp(name,root->name)>0)
        root->right=insert(root->right,name,phone);
    else
        printf("Contact already exists!\n");
    return root;
}
struct Node* search(struct Node *root,char name[]) {
    if(root==NULL || strcmp(name,root->name)==0)
        return root;
    if(strcmp(name,root->name)<0)
        return search(root->left,name);
    return search(root->right,name);
}
struct Node* findMin(struct Node *root) {
    while(root->left!=NULL)
        root=root->left;
    return root;
}
struct Node* deleteNode(struct Node *root,char name[]) {
    struct Node *temp;
    if(root==NULL)
        return root;
    if(strcmp(name,root->name)<0)
        root->left=deleteNode(root->left,name);
    else if(strcmp(name,root->name)>0)
        root->right=deleteNode(root->right,name);
    else {
        if(root->left==NULL) {
            temp=root->right;
            free(root);
            return temp;
        }
        else if(root->right==NULL) {
            temp=root->left;
            free(root);
            return temp;
        }
        temp=findMin(root->right);
        strcpy(root->name,temp->name);
        strcpy(root->phone,temp->phone);
        root->right=deleteNode(root->right,temp->name);
    }
    return root;
}
void inorder(struct Node *root) {
    if(root!=NULL) {
        inorder(root->left);
        printf("Name: %s\tPhone: %s\n",root->name,root->phone);
        inorder(root->right);
    }
}
void preorder(struct Node *root) {
    if(root!=NULL) {
        printf("%s\t%s\n",root->name,root->phone);
        preorder(root->left);
        preorder(root->right);
    }
}
void postorder(struct Node *root) {
    if(root!=NULL) {
        postorder(root->left);
        postorder(root->right);
        printf("%s\t%s\n",root->name,root->phone);
    }
}
int main() {
    struct Node *root=NULL,*temp;
    char name[50],phone[15];
    int choice;
    while(1) {
        printf("\n--- Contact Management System ---\n");
        printf("1. Insert Contact\n");
        printf("2. Delete Contact\n");
        printf("3. Search Contact\n");
        printf("4. Inorder Traversal\n");
        printf("5. Preorder Traversal\n");
        printf("6. Postorder Traversal\n");
        printf("7. Exit\n");
        printf("Enter your choice: ");
        scanf("%d",&choice);
        switch(choice) {
            case 1:
                printf("Enter Name: ");
                scanf("%49s",name);
                printf("Enter Phone Number: ");
                scanf("%14s",phone);
                root=insert(root,name,phone);
                printf("Contact inserted successfully!\n");
                break;
            case 2:
                printf("Enter Name to delete: ");
                scanf("%49s",name);
                if(search(root,name)!=NULL) {
                    root=deleteNode(root,name);
                    printf("Contact deleted successfully!\n");
                } else
                    printf("Contact not found!\n");
                break;
            case 3:
                printf("Enter Name to search: ");
                scanf("%49s",name);
                temp=search(root,name);
                if(temp!=NULL) {
                    printf("Contact Found!\n");
                    printf("Name: %s\n",temp->name);
                    printf("Phone: %s\n",temp->phone);
                } else
                    printf("Contact not found!\n");
                break;
            case 4:
                printf("\nInorder Traversal:\n");
                inorder(root);
                break;
            case 5:
                printf("\nPreorder Traversal:\n");
                preorder(root);
                break;
            case 6:
                printf("\nPostorder Traversal:\n");
                postorder(root);
                break;
            case 7:
                printf("Exiting program...\n");
                return 0;
            default:
                printf("Invalid choice!\n");
        }
    }
}
