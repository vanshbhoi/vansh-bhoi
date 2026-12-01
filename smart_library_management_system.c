#include<stdio.h>
#include<stdlib.h>
// book structure
struct Book{
    int id;
    char name[50];
    char author[50];
    int available;
};
//ye linked list ka part h
struct Node{
    struct Book data;
    struct Node *next;
};
//addd book function 
struct Node* addBook(struct Node* head)
{
    struct Node* newNode = (struct Node*)malloc(sizeof(struct Node));
    if(newNode == NULL){
        printf("\nMemory allocation failed !\n");
        return head;
    }
    printf("\nEnter Book ID: ");
    scanf("%d",&newNode->data.id);
    getchar();
    printf("\nEnter Book Name: ");
    scanf(" %[^\n]",newNode->data.name);
    printf("Enter Author Name: ");
    scanf(" %[^\n]",newNode->data.author);

    newNode->data.available = 1;
    newNode->next = head;
    printf("Book added successfully\n");
    return newNode;
}
//Display Books function
void displayBooks(struct Node* head){
    struct Node* temp = head;
    if(head == NULL){
        printf("\nNo Books Available !\n");
        return;
    }
    printf("\n------LIBRARY BOOKS------\n");
    while(temp != NULL){
        printf("\nBook ID : %d",temp->data.id);
        printf("\nBook Name : %s",temp->data.name);
        printf("\nAuthor : %s",temp->data.author);

        if(temp->data.available == 1){
            printf("\nStatus : Available\n");
        }
        else{
            printf("\nStatus : Not Available\n");
        }
        temp = temp->next;
        printf("----------------\n");
    }
}
//delete Book Function
struct Node* deleteBook(struct Node *head,int id){

    struct Node *temp,*prev;


    temp = head;
    prev = NULL;

    while(temp != NULL && temp->data.id != id){
        prev = temp;
        temp = temp->next;
    }
    if(temp == NULL){
        printf("\nBook Not Found !\n");
        return head;
    }

    if(prev == NULL){
        head = temp->next;
    }
    else{
        prev->next = temp->next;
    }
    free(temp);

    printf("\nBook delete successfully.\n");

    return head;
}
//BST Node structure
struct BSTNode{
    int id;
    struct BSTNode *left;
    struct BSTNode *right;
};
//BST insertion
struct BSTNode* insertBST(struct BSTNode* root,int id){
    if(root == NULL){
        struct BSTNode* newNode;

        newNode = (struct BSTNode*)malloc(sizeof(struct BSTNode));

        newNode->id = id;
        newNode->left = NULL;
        newNode->right = NULL;

        return newNode;
    }
    if(id < root->id){
        root->left = insertBST(root->left,id);
    }
    else if(id > root->id){
        root->right = insertBST(root->right,id);
    }
    else{
        printf("\nDuplicate Book ID not allowed !\n");
    }
    return root;
}
//BST searching 
struct BSTNode* searchBST(struct BSTNode* root,int id){
    if(root == NULL || root->id == id){
        return root;
    }
    if(id < root->id){
        return searchBST(root->left,id);
    }
    else{
        return searchBST(root->right,id);
    }
}
//BST delete fuction
struct BSTNode* deleteBST(struct BSTNode* root,int id){
    if(root == NULL){
        return root;
    }
    if(id<root->id){
        root->left = deleteBST(root->left,id);
    }
    else if(id>root->id){
        root->right = deleteBST(root->right,id);
    }
    else{
        if(root->left ==NULL){
            struct BSTNode* temp = root->right;
            free(root);
            return temp;
        }
        else if(root->right == NULL){
            struct BSTNode* temp = root->left;
            free(root);
            return temp;
        }
        struct BSTNode* temp = root->right;

        while(temp->left != NULL){
            temp = temp->left;
        }
        root->id = temp->id;
        root->right = deleteBST(root->right,temp->id);
    }
    return root;
}
//BST inorder Traversal
void inorder(struct BSTNode* root){
    if(root == NULL){
        return;
    }
    inorder(root->left);

    printf("%d ", root->id);

    inorder(root->right);
}
//linear search
void linearsearch(struct Node* head,int id){
    struct Node* temp = head;
    while(temp != NULL){
        if(temp->data.id == id){
            printf("\nBook Found\n");
            printf("Book ID: %d\n",temp->data.id);
            printf("Book Name: %s\n",temp->data.name);
            printf("Author: %s\n",temp->data.author);

            return;
        }
        temp = temp->next;
    }

    printf("\nBook Not Found !\n");
}
//Bubble sort
void bubblesort(struct Node* head){
    struct Node *i,*j;
    struct Book temp;
    for(i = head; i != NULL && i->next != NULL; i=i->next){
        for(j = head; j->next != NULL; j = j->next){
            if(j->data.id>j->next->data.id){
                temp = j->data;
                j->data = j->next->data;
                j->next->data = temp;
            }
        }
    }
    printf("\nBooks Sorted Successfully !\n");
}

int main(){

    struct Node* head = NULL;
    struct BSTNode* root = NULL;

    int choice,id;

    while(1){

        printf("================================\n");
        printf("SMART LIBRARY MANAGEMENT SYSTEM\n");
        printf("================================\n");
        printf("1. ADD BOOK\n");
        printf("2. DISPLAY BOOKS\n");
        printf("3. DELETE BOOKS\n");
        printf("4. SEARCH BOOK (BST)\n");
        printf("5. DISPLAY SORTED IDs (BST)\n");
        printf("6. LINEAR SEARCH\n");
        printf("7. BUBBLE SORT\n");
        printf("8. EXIT\n");
        printf("Enter choice: ");
        scanf("%d", &choice);

        switch(choice){

            case 1: 
            head = addBook(head);
            root = insertBST(root,head->data.id);
            break;

            case 2:
            displayBooks(head);
            break;

            case 3:
            printf("ENTER BOOK ID: ");
            scanf("%d",&id);

            root = deleteBST(root, id);
            head = deleteBook(head, id);
            break;

            case 4:
            printf("ENTER BOOK ID: ");
            scanf("%d",&id);

            if(searchBST(root,id) != NULL){
                printf("Book Found !\n");
            }
            else{
                printf("Book Not Found !\n");
            }
            break;

            case 5:
            printf("\nSORTED BOOK IDs: ");
            inorder(root);
            printf("\n");
            break;

            case 6:
            printf("\nENTER BOOK ID : ");
            scanf("%d",&id);

            linearsearch(head,id);
            break;

            case 7:
            bubblesort(head);
            displayBooks(head);
            break;

            case 8:
            printf("\nTHANK YOU !\n");
            return 0;

            default:
            printf("\nINVALID CHOICE !\n");
        }
    }
    return 0;
}