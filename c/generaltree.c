#include<stdio.h>
#include<stdlib.h>

struct node
{
  int id;
  struct node *fc,*ns;
};

struct node* createnode(int id)
{
  struct node*t=NULL;
  t=malloc(sizeof(struct node));
  t->id=id;
  t->fc=NULL;
  t->ns=NULL;
  return(t);
}
  
struct node * find(struct node* root,int x)
{
  struct node*t=NULL;
  if(root==NULL)
    return(NULL);
  if(root->id==x)
    return(root);
  t=find(root->fc,x);
  if(t==NULL)
    t=find(root->ns,x);
  return(t);
}

void addchild(struct node* root,int p,int c)
{
  struct node*parent=NULL,*child=NULL,*t=NULL;
  parent=find(root,p);
  if(root==NULL)
  {
    printf("error %d not found",p);
    return;
  }
  child=createnode(c);
  if(parent->fc==NULL)
  {
    parent->fc=child;
    return;
  }
  t=parent->fc;
  while(t->ns!=NULL)
    t=t->ns;
  t->ns=child;
}


void print(struct node*root)
{
  if(root==NULL)
    return;
  printf("%d",root->id);
  print(root->fc);
  print(root->ns);
}

int main()
{
  struct node*root=NULL;
  root=createnode(1);
  addchild(root,1,2);
  addchild(root,1,3);
  print(root);
}




















