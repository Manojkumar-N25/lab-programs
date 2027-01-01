#include<stdio.h>
#include<stdlib.h>
struct node{
int coeff;
int pow;
struct node*next;
};
typedef struct node NODE;
NODE*createheader(){
NODE*head;
head=(NODE*)malloc(sizeof(NODE));
head->coeff=0;
head->pow=-1;
head->next=head;
return head;
}
void insert(NODE*head,int c,int p){
NODE*newnode,*temp;
newnode=(NODE*)malloc(sizeof(NODE));
newnode->coeff=c;
newnode->pow=p;
temp=head;
while(temp->next!=head&&temp->next->pow>p){
temp=temp->next;
}
if(temp->next!=head&&temp->next->pow==p){
temp->next->coeff+=c;
free(newnode);
return;
}
newnode->next=temp->next;
temp->next=newnode;
}
int read(NODE*head){
int deg,coeff,pow,n;
printf("Enter degree of polynomial: ");
scanf("%d",&deg);
printf("Enter the no of terms\n");
scanf("%d",&n);
printf("Enter coefficient and power of each term:\n");
for(int i=1;i<=n;i++){
printf("Coefficient: ");
scanf("%d",&coeff);
printf("Power: ");
scanf("%d",&pow);
if(coeff!=0)
insert(head,coeff,pow);
}
if(head->next==head||head->next->pow!=deg){
printf("Invalid polynomial! Highest non-zero power must be %d.\n",deg);
return 0;
}
printf("Valid polynomial entered successfully!\n");
return 1;
}
void display(NODE*head){
NODE*temp=head->next;
if(temp==head){
printf("0");
return;
}
while(temp!=head){
printf("%dx^%d",temp->coeff,temp->pow);
temp=temp->next;
if(temp!=head)
printf(" + ");
}
}
NODE*addpoly(NODE*poly1,NODE*poly2){
NODE*p,*q;
NODE*polysum=createheader();
p=poly1->next;
q=poly2->next;
while(p!=poly1&&q!=poly2){
if(p->pow==q->pow){
int sum=p->coeff+q->coeff;
if(sum!=0)
insert(polysum,sum,p->pow);
p=p->next;
q=q->next;
}
else if(p->pow>q->pow){
insert(polysum,p->coeff,p->pow);
p=p->next;
}
else{
insert(polysum,q->coeff,q->pow);
q=q->next;
}
}
while(p!=poly1){
insert(polysum,p->coeff,p->pow);
p=p->next;
}
while(q!=poly2){
insert(polysum,q->coeff,q->pow);
q=q->next;
}
return polysum;
}
int main(){
NODE*POLY1,*POLY2,*POLYSUM;
int flag1,flag2;
POLY1=createheader();
POLY2=createheader();
printf("\nEnter POLY1:\n");
flag1=read(POLY1);
if(flag1==1){
printf("\nPOLY1 = ");
display(POLY1);
}
printf("\nEnter POLY2:\n");
flag2=read(POLY2);
if(flag2==1){
printf("\nPOLY2 = ");
display(POLY2);
}
if(flag1==1&&flag2==1){
POLYSUM=addpoly(POLY1,POLY2);
printf("\n\nPOLYSUM = ");
display(POLYSUM);
printf("\n");
}
else{
printf("addition not possible\n");
}
return 0;
}
