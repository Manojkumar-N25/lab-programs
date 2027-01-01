#include<stdio.h>
#include<stdlib.h>
struct node{
int key;
struct node*left,*right;
};
typedef struct node NODE;
NODE*createNode(int ele){
NODE*nn;
nn=(NODE*)malloc(sizeof(NODE));
nn->key=ele;
nn->left=NULL;
nn->right=NULL;
return nn;
}
NODE*insert(NODE*root,int ele){
if(root==NULL)
return createNode(ele);
if(ele<root->key)
root->left=insert(root->left,ele);
else if(ele>root->key)
root->right=insert(root->right,ele);
else
printf("Duplicate key not allowed\n");
return root;
}
void inorder(NODE*root){
if(root!=NULL){
inorder(root->left);
printf("%d\t",root->key);
inorder(root->right);
}
}
void preorder(NODE*root){
if(root!=NULL){
printf("%d\t",root->key);
preorder(root->left);
preorder(root->right);
}
}
NODE*search(NODE*root,int key){
if(root==NULL||root->key==key)
return root;
if(key<root->key)
return search(root->left,key);
else
return search(root->right,key);
}
int main(){
NODE*root=NULL;
NODE*result;
int choice,ele;
while(1){
printf("\n\n1. Insert");
printf("\n2. Display (Inorder)");
printf("\n3. Display (Preorder)");
printf("\n4. Search");
printf("\n5. Exit");
printf("\nEnter your choice: ");
scanf("%d",&choice);
switch(choice){
case 1:
printf("Enter the key: ");
scanf("%d",&ele);
root=insert(root,ele);
break;
case 2:
if(root==NULL)
printf("Tree is empty");
else{
printf("Inorder Traversal: ");
inorder(root);
}
break;
case 3:
if(root==NULL)
printf("Tree is empty");
else{
printf("Preorder Traversal: ");
preorder(root);
}
break;
case 4:
printf("Enter key to search: ");
scanf("%d",&ele);
result=search(root,ele);
if(result==NULL)
printf("Key not found");
else
printf("Key found: %d",result->key);
break;
case 5:
exit(0);
default:
printf("Invalid choice");
}
}
return 0;
}
