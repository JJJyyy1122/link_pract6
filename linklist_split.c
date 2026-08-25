//
//  main.c
//  pract6
//
//  Created by jyjy on 2026/8/24.
//

#include <stdio.h>
#include <stdlib.h>
typedef struct Node{
    int num;
    struct Node *next;
}node,*linklist;
void init(linklist *l){
    *l=(linklist)malloc(sizeof(node));
    if(l==NULL || (*l)==NULL)
    {
        printf("初始化失败\n");
        return;
    }
    (*l)->next = NULL;
}
void destroy(linklist *l)
{
    if(l==NULL || (*l)==NULL)return;
    while((*l)!=NULL){
        linklist new = *l;
        *l=(*l)->next;
        free(new);
    }
    if((*l)==NULL){
        printf("销毁成功\n");
    }
}
void tailinsert(linklist *l,int num){
    if(l==NULL || (*l)==NULL){
        printf("链表未初始化");
        return;
    }
    linklist tailNode = *l;
    while(tailNode->next!=NULL){
        tailNode=tailNode->next;
    }
    linklist newNode = (linklist)malloc(sizeof(node));
    if(newNode==NULL){
        printf("内存不足");
        return;
    }
    newNode->num=num;
    newNode->next=NULL;
    tailNode->next=newNode;
}
void printlist(linklist *l){
    if(l==NULL || (*l)==NULL || (*l)->next==NULL)return;
    linklist newNode = (*l)->next;
    for(;newNode!=NULL;newNode=newNode->next){
        printf("%d->",newNode->num);
    }
    printf("NULL\n");
}
/*void odd_even(linklist *l,linklist *l_odd,linklist *l_even){
    if(l==NULL || (*l)==NULL || (*l)->next==NULL)return;
    linklist new_main=(*l)->next;
    while(new_main!=NULL){
        if(new_main->num%2==1){
            tailinsert(l_odd,new_main->num);
            new_main=new_main->next;
        }
        else{
            tailinsert(l_even,new_main->num);
            new_main=new_main->next;
        }
    }
}*/
/*void odd_even(linklist *l,linklist *l_odd,linklist *l_even){
    if(l==NULL || (*l)==NULL || (*l)->next==NULL)return;
    linklist new_main=(*l)->next;
    linklist l_odd_tail=*l_odd;
    linklist l_even_tail=*l_even;
    for(;new_main!=NULL;new_main=new_main->next){
        if(new_main->num%2==1){
            linklist new_odd=(linklist)malloc(sizeof(node));
            new_odd->num=new_main->num;
            new_odd->next=NULL;
            l_odd_tail->next=new_odd;
            l_odd_tail=l_odd_tail->next;
            new_odd=NULL;
        }
        else{
            linklist new_even=(linklist)malloc(sizeof(node));
            new_even->num=new_main->num;
            new_even->next=NULL;
            l_even_tail->next=new_even;
            l_even_tail=l_even_tail->next;
            new_even=NULL;
        }
    }//新分配的点头节点的时候，例如l_odd_tail=*l_odd,这里隐含信息l_odd_tail->next和*l_odd是->next同一指针(很重要)
}*/
void split_odd_even(linklist *l,linklist *l_odd,linklist *l_even){
    if(l==NULL || (*l)==NULL || (*l)->next==NULL){
        printf("要分解链表为空");
        return;
    }
    linklist curr=(*l)->next;
    linklist tail_odd=*l_odd;
    linklist tail_even=*l_even;
    (*l)->next=NULL;
    while(curr!=NULL){
        if(curr->num%2==1){
            tail_odd->next=curr;
            tail_odd=tail_odd->next;
            curr=curr->next;
        }
        else{
            tail_even->next=curr;
            tail_even=tail_even->next;
            curr=curr->next;
        }
    }
    tail_odd->next=NULL;
    tail_even->next=NULL;
    free(*l);
    *l=NULL;
}
    //此时链表*l为空链表*l=NULL;记得每一次把链表为尾的下一个结点置空
/*void split_odd_even(linklist *l, linklist *l_odd, linklist *l_even) {
    // 1. 基本合法性检查
    if (l == NULL || *l == NULL) {
        printf("原链表不存在\n");
        return;
    }

    // 2. 确保目标链表已初始化（带头结点）
    // 如果调用者没初始化，这里帮忙初始化；如果已初始化，则跳过
    if (*l_odd == NULL) init(l_odd);
    if (*l_even == NULL) init(l_even);
    
    if (*l_odd == NULL || *l_even == NULL) {
        printf("内存分配失败\n");
        return;
    }

    // 3. 初始化遍历指针和尾指针
    linklist curr = (*l)->next; // 从原链表第一个有效节点开始
    linklist tail_odd = *l_odd; // 奇数链表尾指针，初始指向头结点
    linklist tail_even = *l_even; // 偶数链表尾指针，初始指向头结点
    
    // 4. 断开原链表头结点与数据的联系，防止环
    (*l)->next = NULL;

    // 5. 遍历原链表
    while (curr != NULL) {
        linklist nextNode = curr->next; // 【关键】先保存下一个节点，因为我们要修改 curr->next
        
        // 断开 curr 与原链表的联系，并准备挂入新链表
        curr->next = NULL;

        if (curr->num % 2 != 0) { // 奇数
            tail_odd->next = curr; // 挂到奇数链表尾部
            tail_odd = curr;       // 更新奇数尾指针
        } else { // 偶数
            tail_even->next = curr; // 挂到偶数链表尾部
            tail_even = curr;       // 更新偶数尾指针
        }
        
        // 移动到原链表的下一个节点
        curr = nextNode;
    }

    // 6. 清理原链表头结点（可选，视需求而定）
    // 如果原链表头结点不再使用，应释放以防止内存泄漏
    free(*l);
    *l = NULL;
}*/
int main(int argc, const char * argv[]) {
    // insert code here...
    linklist l=NULL;
    linklist l1=NULL;
    linklist l2=NULL;
    init(&l);
    init(&l1);
    init(&l2);
    int a=2;
    int b=3;
    int c=6;
    int d=9;
    int e=8;
    int f=2;
    tailinsert(&l,a);
    tailinsert(&l,b);
    tailinsert(&l,c);
    tailinsert(&l,d);
    tailinsert(&l,e);
    tailinsert(&l,f);
    split_odd_even(&l,&l1,&l2);
    printlist(&l1);
    printlist(&l2);
    return 0;
}
//此函数实现了带头节点的链表的尾插法的各种初始化，销毁，输出表等等，最主要功能实现了链表的奇偶分组，分成了奇数表，偶数表
