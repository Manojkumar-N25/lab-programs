#include<stdio.h>
#include<stdlib.h>
struct node{
int info;
struct node*left;
struct node*right;
};
typedef struct node NODE;
NODE*root=NULL;
void createTree(){
NODE*nn,*temp;
NODE*queue[100];
int front=0,rear=-1;
int ele,choice;
printf("Enter root element: ");
scanf("%d",&ele);
root=(NODE*)malloc(sizeof(NODE));
root->info=ele;
root->left=NULL;
root->right=NULL;
queue[++rear]=root;
while(front<=rear){
temp=queue[front++];
printf("Do you want to insert left child of %d? (1/0): ",temp->info);
scanf("%d",&choice);
if(choice==1){
printf("Enter left child: ");
scanf("%d",&ele);
nn=(NODE*)malloc(sizeof(NODE));
nn->info=ele;
nn->left=NULL;
nn->right=NULL;
temp->left=nn;
queue[++rear]=nn;
}
printf("Do you want to insert right child of %d? (1/0): ",temp->info);
scanf("%d",&choice);
if(choice==1){
printf("Enter right child: ");
scanf("%d",&ele);
nn=(NODE*)malloc(sizeof(NODE));
nn->info=ele;
nn->left=NULL;
nn->right=NULL;
temp->right=nn;
queue[++rear]=nn;
}
}
}
void preorder(NODE*root){
if(root!=NULL){
printf("%d ",root->info);
preorder(root->left);
preorder(root->right);
}
}
void inorder(NODE*root){
if(root!=NULL){
inorder(root->left);
printf("%d ",root->info);
inorder(root->right);
}
}
void postorder(NODE*root){
if(root!=NULL){
postorder(root->left);
postorder(root->right);
printf("%d ",root->info);
}
}
int main(){
int ch;
while(1){
printf("\n\n----- BINARY TREE MENU -----");
printf("\n1. Create Binary Tree");
printf("\n2. Display Preorder Traversal");
printf("\n3. Display Inorder Traversal");
printf("\n4. Display Postorder Traversal");
printf("\n5. Exit");
printf("\nEnter your choice: ");
scanf("%d",&ch);
switch(ch){
case 1:
createTree();
break;
case 2:
if(root==NULL)
printf("Tree is empty");
else{
printf("Preorder: ");
preorder(root);
}
break;
case 3:
if(root==NULL)
printf("Tree is empty");
else{
printf("Inorder: ");
inorder(root);
}
break;
case 4:
if(root==NULL)
printf("Tree is empty");
else{
printf("Postorder: ");
postorder(root);
}
break;
case 5:
exit(0);
default:
printf("Invalid choice");
}
}
return 0;
}
