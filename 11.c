#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#define SIZE 10
struct employee{
int empno;
char name[50];
char designation[50];
char department[50];
struct employee*next;
};
struct employee*hashTable[SIZE]={NULL};
int hashFunction(int empno){
return empno%SIZE;
}
struct employee*searchEmployee(int empno){
int index=hashFunction(empno);
struct employee*temp=hashTable[index];
while(temp!=NULL){
if(temp->empno==empno)
return temp;
temp=temp->next;
}
return NULL;
}
void addEmployee(){
struct employee*newnode;
int empno,index;
printf("Enter Employee Number: ");
scanf("%d",&empno);
if(searchEmployee(empno)!=NULL){
printf("Employee already exists!\n");
return;
}
newnode=(struct employee*)malloc(sizeof(struct employee));
if(newnode==NULL){
printf("Memory allocation failed!\n");
return;
}
newnode->empno=empno;
printf("Enter Employee Name: ");
scanf(" %49[^\n]",newnode->name);
printf("Enter Designation: ");
scanf(" %49[^\n]",newnode->designation);
printf("Enter Department: ");
scanf(" %49[^\n]",newnode->department);
index=hashFunction(empno);
newnode->next=hashTable[index];
hashTable[index]=newnode;
printf("Employee added successfully!\n");
}
void search(){
int empno;
printf("Enter Employee Number to search: ");
scanf("%d",&empno);
struct employee*temp=searchEmployee(empno);
if(temp==NULL){
printf("Employee not found!\n");
}
else{
printf("\nEmployee Details\n");
printf("Employee Number: %d\n",temp->empno);
printf("Name: %s\n",temp->name);
printf("Designation: %s\n",temp->designation);
printf("Department: %s\n",temp->department);
}
}
void deleteEmployee(){
int empno,index;
struct employee*temp,*prev=NULL;
printf("Enter Employee Number to delete: ");
scanf("%d",&empno);
index=hashFunction(empno);
temp=hashTable[index];
while(temp!=NULL){
if(temp->empno==empno){
if(prev==NULL){
hashTable[index]=temp->next;
}
else{
prev->next=temp->next;
}
free(temp);
printf("Employee deleted successfully!\n");
return;
}
prev=temp;
temp=temp->next;
}
printf("Employee not found!\n");
}
void displayDepartment(){
char dept[50];
int found=0;
printf("Enter Department Name: ");
scanf(" %49[^\n]",dept);
printf("\nEmployees in %s Department:\n",dept);
for(int i=0;i<SIZE;i++){
struct employee*temp=hashTable[i];
while(temp!=NULL){
if(strcmp(temp->department,dept)==0){
printf("\nEmployee Number: %d\n",temp->empno);
printf("Name: %s\n",temp->name);
printf("Designation: %s\n",temp->designation);
found=1;
}
temp=temp->next;
}
}
if(found==0){
printf("No employees found in this department.\n");
}
}
int main(){
int choice;
while(1){
printf("\n\n--- EMPLOYEE RECORD MANAGEMENT ---\n");
printf("1. Add Employee\n");
printf("2. Search Employee\n");
printf("3. Delete Employee\n");
printf("4. Display Employees by Department\n");
printf("5. Exit\n");
printf("Enter your choice: ");
scanf("%d",&choice);
switch(choice){
case 1:
addEmployee();
break;
case 2:
search();
break;
case 3:
deleteEmployee();
break;
case 4:
displayDepartment();
break;
case 5:
printf("Exiting program...\n");
return 0;
default:
printf("Invalid choice!\n");
}
}
}
