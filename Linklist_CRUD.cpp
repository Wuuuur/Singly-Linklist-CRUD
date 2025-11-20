#include<iostream>
using namespace std;
typedef struct Node{//node：节点
    int data;//数据域
    Node*next;//指针域：指向下一个节点
}Node,*ListNode;
//typedef 给「struct Node*」起别名「ListNode」（简化节点指针类型名）
//同理typedef给struct Node取名叫做Node

//初始化链表
int InitializeLinklist(Node*&L){
  L=new Node;//L是指针，存放Node的地址
  if(!L){
    cout<<"链表初始化失败！"<<endl;
    return 0;
  }

  L->data=0;//头节点的数据域不存放数据
  //指针访问成员变量需要先解引用再调用，即 ->
  L->next=nullptr;
  cout<<"链表初始化成功！"<<endl;
  return 1;
}

//头插法
void HeadInsert(Node*&L,int x){//注意&
    Node*s=new Node;//new Node 返回的是“地址”//创建一个新的节点
    s->data=x;
    s->next=L->next;//而L->next=nullptr
    L->next=s;
}

//尾插法
void TailInsert(Node*&L,int x){
  Node*t=new Node;//创建新节点
  t->data=x;//存放数据
  t->next=nullptr;
  //找到尾节点
  Node*s=L;
  while(s->next!=nullptr){
    s=s->next;
  }
  //接上去
  s->next=t;
}

//删除某个值
void Delx(Node*L,int x){
  Node*s=L;//s 指向头节点，也是就是s
  Node*p=L->next;//p指向L的下一个节点
  while(p!=nullptr){
    if(p->data==x){
      s->next=p->next;//绕过p
      delete p;
      return ;//返回
    }else{
      s=p;
      p=p->next;
    }
  }
}

//按值修改 注意返回值是int
void UpdateValue(Node*&L,int oldValue,int newValue){
 Node*s=L->next;
 while(s!=nullptr){
  if(s->data==oldValue){
    s->data=newValue;
  }else{
    s=s->next;//往后移动
  }
 }
}

//按位修改
void Updatepos(Node*&L,int pos,int newValue){
  Node*p=L->next;
  int j=1;//j是计数器
  while(p!=nullptr&&j<pos){
    j++;
    p=p->next;
  } 

  if(j==pos&&p!=nullptr){
    p->data=newValue;
  }
}

//按值查找
bool Findx(Node*L,int x){
  Node*p=L->next;
  while(p!=nullptr){
    if(p->data==x){
    return true;//找到了
    }else{
      p=p->next;
    }
  }
  return false;//没找到
}

//按位查找
Node* Findpos(Node*L,int pos){
  Node*p=L->next;
  int j=1;
  while(p!=nullptr&&j<pos){
    j++;
    p=p->next;
  }

  if(j==pos&&p!=nullptr){
    return p;//找到了并返回
  }
  return nullptr;//没找到
}

//打印
void PrintLinklist(Node*L){
    Node*p=L->next;
    while(p!=nullptr){
       cout<<p->data<<" ";//不换行，更整洁
       p=p->next;//一直往后挪
    }
    cout<<endl;//结束再换行
}

int main(){
    Node*L;
    InitializeLinklist(L);
    cout<<"--------------------"<<endl;
   
    cout<<"头插法插入 5 4 3 2 1:"<<endl; 
    //头插法

    HeadInsert(L,5);
    HeadInsert(L,4);
    HeadInsert(L,3);
    HeadInsert(L,2);
    HeadInsert(L,1);
    //Print
    PrintLinklist(L);
    cout<<"--------------------"<<endl;
   
    //尾插法
    cout<<"尾插法插入 6 7 8 9 10:"<<endl;
    TailInsert(L,6);    
    TailInsert(L,7);    
    TailInsert(L,8);    
    TailInsert(L,9);    
    TailInsert(L,10);
    //Print
    PrintLinklist(L);    
    cout<<"--------------------"<<endl;
    
    //删
    cout<<"删除2:"<<endl;
    Delx(L,2);
    PrintLinklist(L);
    cout<<"--------------------"<<endl;

    //按值修改
    cout<<"把4修改成6:"<<endl;
    UpdateValue(L,4,6);
    PrintLinklist(L);
    cout<<"--------------------"<<endl;

    //按位置修改
    cout<<"把第5个位置修改成99:"<<endl;
    Updatepos(L,5,99);
    PrintLinklist(L);
    cout<<"--------------------"<<endl;
   
    //按值查找
    if(Findx(L,99)){
      cout<<"99在这个链表里面!"<<endl;
    }else{
      cout<<"99不在这个链表里面!"<<endl;
    }
    cout<<"--------------------"<<endl;
   
    //按位查找（查找第i个节点的值是啥）
    Node* result=Findpos(L,5);
    if(result!=nullptr){
      cout<<"位置5的值是:"<<result->data<<endl;
    }else{
      cout<<"位置不合法！"<<endl;
    }
    cout<<"--------------------"<<endl;
   
    return 0;
}