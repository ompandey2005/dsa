
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Structure for contact
struct Contact
{
    char name[50];
    char phone[15];

    struct Contact *left;
    struct Contact *right;
};

// Function to create a new contact
struct Contact* createContact(char name[], char phone[])
{
    struct Contact *newContact;

    newContact = (struct Contact*)malloc(sizeof(struct Contact));

    strcpy(newContact->name, name);
    strcpy(newContact->phone, phone);

    newContact->left = NULL;
    newContact->right = NULL;

    return newContact;
}

// Function to insert a contact
struct Contact* insert(struct Contact *root, char name[], char phone[])
{
    if (root == NULL)
    {
        return createContact(name, phone);
    }

    if (strcmp(name, root->name) < 0)
    {
        root->left = insert(root->left, name, phone);
    }
    else if (strcmp(name, root->name) > 0)
    {
        root->right = insert(root->right, name, phone);
    }
    else
    {
        printf("\nContact already exists!\n");
    }

    return root;
}

// Function to search a contact
void search(struct Contact *root, char name[])
{
    if (root == NULL)
    {
        printf("\nContact not found!\n");
        return;
    }

    if (strcmp(name, root->name) == 0)
    {
        printf("\nContact Found!");
        printf("\nName: %s", root->name);
        printf("\nPhone: %s\n", root->phone);
    }
    else if (strcmp(name, root->name) < 0)
    {
        search(root->left, name);
    }
    else
    {
        search(root->right, name);
    }
}

// Find the smallest contact
struct Contact* findMin(struct Contact *root)
{
    while (root->left != NULL)
    {
        root = root->left;
    }

    return root;
}

// Function to delete a contact
struct Contact* deleteContact(struct Contact *root, char name[])
{
    struct Contact *temp;

    if (root == NULL)
    {
        printf("\nContact not found!\n");
        return root;
    }

    if (strcmp(name, root->name) < 0)
    {
        root->left = deleteContact(root->left, name);
    }
    else if (strcmp(name, root->name) > 0)
    {
        root->right = deleteContact(root->right, name);
    }
    else
    {
        if (root->left == NULL)
        {
            temp = root->right;
            free(root);
            return temp;
        }
        else if (root->right == NULL)
        {
            temp = root->left;
            free(root);
            return temp;
        }

        temp = findMin(root->right);

        strcpy(root->name, temp->name);
        strcpy(root->phone, temp->phone);

        root->right = deleteContact(root->right, temp->name);
    }

    return root;
}

// Inorder traversal
void inorder(struct Contact *root)
{
    if (root != NULL)
    {
        inorder(root->left);

        printf("\nName: %s", root->name);
        printf("\nPhone: %s\n", root->phone);

        inorder(root->right);
    }
}

// Preorder traversal
void preorder(struct Contact *root)
{
    if (root != NULL)
    {
        printf("\n%s - %s", root->name, root->phone);

        preorder(root->left);
        preorder(root->right);
    }
}

// Postorder traversal
void postorder(struct Contact *root)
{
    if (root != NULL)
    {
        postorder(root->left);
        postorder(root->right);

        printf("\n%s - %s", root->name, root->phone);
    }
}

// Main function
int main()
{
    struct Contact *root = NULL;

    int choice;
    char name[50];
    char phone[15];

    while (1)
    {
        printf("\n===== CONTACT MANAGEMENT SYSTEM =====");
        printf("\n1. Insert Contact");
        printf("\n2. Delete Contact");
        printf("\n3. Search Contact");
        printf("\n4. Inorder Traversal");
        printf("\n5. Preorder Traversal");
        printf("\n6. Postorder Traversal");
        printf("\n7. Exit");

        printf("\n\nEnter Your Choice: ");
        scanf("%d", &choice);

        switch (choice)
        {
            case 1:
                printf("\nEnter Name: ");
                scanf(" %[^\n]", name);

                printf("Enter Phone Number: ");
                scanf("%14s", phone);

                root = insert(root, name, phone);

                printf("\nContact Added Successfully!\n");
                break;

            case 2:
                printf("\nEnter Name to Delete: ");
                scanf(" %[^\n]", name);

                root = deleteContact(root, name);
                break;

            case 3:
                printf("\nEnter Name to Search: ");
                scanf(" %[^\n]", name);

                search(root, name);
                break;

            case 4:
                printf("\n----- CONTACTS (INORDER) -----\n");
                inorder(root);
                break;

            case 5:
                printf("\n----- CONTACTS (PREORDER) -----\n");
                preorder(root);
                break;

            case 6:
                printf("\n----- CONTACTS (POSTORDER) -----\n");
                postorder(root);
                break;

            case 7:
                printf("\nThank You!\n");
                return 0;

            default:
                printf("\nInvalid Choice! Try Again.\n");
        }
    }

    return 0;
}
