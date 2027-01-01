#include<stdio.h>
#include<stdlib.h>
#include<string.h>
struct Part{
char partno[20];
char partname[30];
char modelno[20];
char description[50];
struct Part*next;
};
typedef struct Part UNIT;
UNIT*first=NULL;
void add(){
UNIT*new,*temp;
new=(UNIT*)malloc(sizeof(UNIT));
if(new==NULL){
printf("Memory allocation failed!\n");
return;
}
printf("Enter Part Number: ");
scanf("%s",new->partno);
temp=first;
while(temp!=NULL){
if(strcmp(temp->partno,new->partno)==0){
printf("Part Number already exists!\n");
free(new);
return;
}
temp=temp->next;
}
printf("Enter Part Name: ");
scanf(" %[^\n]",new->partname);
printf("Enter Model Number: ");
scanf("%s",new->modelno);
temp=first;
while(temp!=NULL){
if(strcmp(temp->modelno,new->modelno)==0){
printf("Model Number already exists!\n");
free(new);
return;
}
temp=temp->next;
}
printf("Enter Description: ");
scanf(" %[^\n]",new->description);
new->next=first;
first=new;
printf("\nPart added successfully!\n");
}
void search(){
int choice;
char key[20];
UNIT*temp=first;
printf("\n1. Search by Part Number");
printf("\n2. Search by Model Number");
printf("\nEnter choice: ");
scanf("%d",&choice);
printf("Enter the key: ");
scanf("%s",key);
while(temp!=NULL){
if((choice==1&&strcmp(temp->partno,key)==0)||(choice==2&&strcmp(temp->modelno,key)==0)){
printf("\n----- PART DETAILS -----\n");
printf("Part Number : %s\n",temp->partno);
printf("Part Name   : %s\n",temp->partname);
printf("Model Number: %s\n",temp->modelno);
printf("Description : %s\n",temp->description);
return;
}
temp=temp->next;
}
printf("\nPart not found!\n");
}
void delete(){
int choice;
char key[20];
UNIT*temp=first;
UNIT*prev=NULL;
printf("\n1. Delete by Part Number");
printf("\n2. Delete by Model Number");
printf("\nEnter choice: ");
scanf("%d",&choice);
if(choice!=1&&choice!=2){
printf("Invalid choice!\n");
return;
}
printf("Enter the key: ");
scanf("%s",key);
while(temp!=NULL){
if((choice==1&&strcmp(temp->partno,key)==0)||(choice==2&&strcmp(temp->modelno,key)==0)){
if(prev==NULL){
first=temp->next;
}
else{
prev->next=temp->next;
}
free(temp);
printf("\nPart deleted successfully!\n");
return;
}
prev=temp;
temp=temp->next;
}
printf("\nPart not found!\n");
}
void display(){
UNIT*temp=first;
if(first==NULL){
printf("\nInventory is empty!\n");
return;
}
printf("\n===== INVENTORY DETAILS =====\n");
while(temp!=NULL){
printf("\nPart Number : %s",temp->partno);
printf("\nPart Name   : %s",temp->partname);
printf("\nModel Number: %s",temp->modelno);
printf("\nDescription : %s\n",temp->description);
temp=temp->next;
}
}
int main(){
int choice;
while(1){
printf("\n\n===== MACHINE PARTS INVENTORY =====");
printf("\n1. Add New Part");
printf("\n2. Delete Obsolete Part");
printf("\n3. Search Part");
printf("\n4. Display All Parts");
printf("\n5. Exit");
printf("\nEnter your choice: ");
scanf("%d",&choice);
switch(choice){
case 1:
add();
break;
case 2:
delete();
break;
case 3:
search();
break;
case 4:
display();
break;
case 5:
exit(0);
default:
printf("\nInvalid choice! Try again.\n");
}
}
return 0;
}
