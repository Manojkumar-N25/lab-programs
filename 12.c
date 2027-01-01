#include<stdio.h>
#include<string.h>
char city[20][30];
int adj[20][20];
int visited[20];
int n;
void createGraph(){
int i,j,roads;
printf("Enter number of cities: ");
scanf("%d",&n);
printf("Enter city names:\n");
for(i=0;i<n;i++){
scanf("%s",city[i]);
}
for(i=0;i<n;i++){
for(j=0;j<n;j++){
adj[i][j]=0;
}
}
printf("Enter number of roads: ");
scanf("%d",&roads);
printf("Enter road connections (city index starting from 0):\n");
for(i=0;i<roads;i++){
int u,v;
scanf("%d%d",&u,&v);
adj[u][v]=1;
adj[v][u]=1;
}
}
void displayGraph(){
int i,j;
printf("\nAdjacency Matrix:\n");
for(i=0;i<n;i++){
for(j=0;j<n;j++){
printf("%d ",adj[i][j]);
}
printf("\n");
}
}
void DFS(int v){
int i;
visited[v]=1;
printf("%s ",city[v]);
for(i=0;i<n;i++){
if(adj[v][i]==1&&visited[i]==0){
DFS(i);
}
}
}
void reachable(){
int i,start;
for(i=0;i<n;i++)
visited[i]=0;
printf("Enter starting city index: ");
scanf("%d",&start);
printf("Cities reachable from %s:\n",city[start]);
DFS(start);
}
void checkConnection(){
int i,start,end;
for(i=0;i<n;i++)
visited[i]=0;
printf("Enter two city indices: ");
scanf("%d%d",&start,&end);
DFS(start);
if(visited[end]==1)
printf("\nCities are connected.\n");
else
printf("\nCities are not connected.\n");
}
int main(){
int choice;
while(1){
printf("\n\n--- CITY GRAPH MENU ---");
printf("\n1. Create Graph");
printf("\n2. Display Graph");
printf("\n3. Find Reachable Cities");
printf("\n4. Check Connection");
printf("\n5. Exit");
printf("\nEnter your choice: ");
scanf("%d",&choice);
switch(choice){
case 1:
createGraph();
break;
case 2:
displayGraph();
break;
case 3:
reachable();
break;
case 4:
checkConnection();
break;
case 5:
return 0;
default:
printf("Invalid choice");
}
}
}
