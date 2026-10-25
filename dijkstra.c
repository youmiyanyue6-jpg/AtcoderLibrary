#include<stdio.h>
#include<stdlib.h>
#include<limits.h>

#define TRUE 1
#define FALSE 0

#define ll long long

#define maxof(x,y) ((x)>(y) ? (x):(y))
#define minof(x,y) ((x)<(y) ? (x):(y))

#define MAXN 100005
#define MAXM 100005

typedef struct TNode{
    int num;
    int dis;
    struct TNode* next;
}TNode;

typedef struct{
    int num;
    int dis;
}QNode;

void swapQNode(QNode* a,QNode* b){
    QNode tmp;
    tmp=*a;
    *a=*b;
    *b=tmp;
}

void push(QNode heap[],int* heapSize,int num,int dis){
    int child;
    int parent;

    heap[(*heapSize)].num=num;
    heap[(*heapSize)].dis=dis;

    child=(*heapSize);
    parent=(child-1)/2;

    while(child>0){
        if(heap[parent].dis>heap[child].dis){
            swapQNode(&heap[parent],&heap[child]);
            child=parent;
            parent=(child-1)/2;
        }else{
            break;
        }
    }

    (*heapSize)++;

}

QNode pop(QNode heap[],int* heapSize){
    int child;
    int parent;
    
    QNode ret=heap[0];
    (*heapSize)--;

    swapQNode(&heap[0],&heap[(*heapSize)]);
    parent=0;
    child=1;

    while(child<(*heapSize)){
        if(child+1<(*heapSize)&&heap[child+1].dis<heap[child].dis){
            child=child+1;
        }

        if(heap[parent].dis>heap[child].dis){
            swapQNode(&heap[parent],&heap[child]);
            parent=child;
            child=2*parent+1;
        }else{
            break;
        }
    }

    return ret;
}

int main(){
    int n,m;
    int start;
    int goal;
    int a,b,c;
    TNode* graph[MAXN];
    QNode heap[MAXM];
    int dist[MAXN];
    int visited[MAXN];
    TNode* tmp;
    QNode curr;
    int heapSize;
    int prev[MAXN];
    int path[MAXN];
    int i,j;

    scanf("%d %d",&n,&m);
    scanf("%d %d",&start,&goal);
    for(i=0;i<n;i++){
        graph[i]=NULL;
    }
    
    for(i=0;i<m;i++){
        scanf("%d %d %d",&a,&b,&c);
        tmp=malloc(sizeof(TNode));
        tmp->num=b;
        tmp->dis=c;
        tmp->next=graph[a];
        graph[a]=tmp;

        tmp=malloc(sizeof(TNode));
        tmp->num=a;
        tmp->dis=c;
        tmp->next=graph[b];
        graph[b]=tmp;
    }

    // for(i=0;i<n;i++){
    //     for(tmp=graph[i];tmp!=NULL;tmp=tmp->next){
    //         printf("%d %d\n",tmp->num+1,tmp->dis);
    //     }
    //     printf("\n");
    // }

    for(i=0;i<n;i++){
        dist[i]=INT_MAX;
    }
    for(i=0;i<n;i++){
        visited[i]=FALSE;
    }

    dist[start]=0;
    heapSize=0;
    push(heap,&heapSize,start,dist[start]);

    while(heapSize!=0){
        curr=pop(heap,&heapSize);
        // printf("heapSize:%d\n",heapSize);
        // printf("%d %d\n",curr.num,curr.dis);

        if(visited[curr.num]==TRUE){
            continue;
        }

        visited[curr.num]=TRUE;
        // printf("graph head:%p %d %d\n",graph[curr.num],graph[curr.num]->num,graph[curr.num]->dis);

        for(tmp=graph[curr.num];tmp!=NULL;tmp=tmp->next){
            // printf("d[w],d[v]+l:%d %d\n",dist[tmp->num],dist[curr.num]+tmp->dis);
            if(dist[tmp->num]>dist[curr.num]+tmp->dis){
                dist[tmp->num]=dist[curr.num]+tmp->dis;
                prev[tmp->num]=curr.num;
                push(heap,&heapSize,tmp->num,dist[tmp->num]);
            }   
        }

        if(curr.num==goal){
            break;
        }

        // printf("%d %d\n",curr.num,curr.dis);
    }

    // for(i=0;i<n;i++){
    //     if(dist[i]==INT_MAX){
    //         printf("-1 ");
    //     }else{
    //         printf("%d ",dist[i]);
    //     }
    // }printf("\n");
    
    j=0;
    for(i=goal;i!=start;i=prev[i]){
        path[j++]=i;
    }
    path[j]=start;
    printf("path\n");
    for(i=j;i>=0;i--){
        printf("->%d",path[i]);
    }
    printf("\n");
    printf("path length\n");
    printf("%d\n",dist[goal]);


    return 0;
}

/*
6 7
1 4
1 2 15
1 4 20
2 3 65
2 5 4
3 6 50
4 5 30
5 6 8
*/
