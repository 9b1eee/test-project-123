#include<stdlib.h>
#include<stdio.h>
struct node
{
  int id;
  struct node*next;
};
 
struct node* createnode(int id)
{
  struct node *c=NULL;
  c=malloc(sizeof(struct node));
  c->id=id;
  c->next=NULL;
  return(c);
}

void printlist(struct node*c)
{
  while(c!=NULL)
  {
    printf("%d\n",c->id);
    c=c->next;
  }
}

struct node* delete(struct node*c)
{
  struct node *t=NULL;
  t=c;
  while(t!=NULL)
  {
    c=t->next;
    free(t);
    t=c;
  }
  return(NULL);
}

struct node *insertlast(struct node *h,int id)
{
  struct node*n=NULL,*t=NULL;
  n=createnode(id);
  if(h==NULL)
    return(n);
    t=h;
  while(t->next!=NULL)
    t=t->next;
  t->next=n;
  n->next=NULL;
  return(h);
}

struct node* find(struct node *h,int x)
{
  while(h!=NULL)
  {
    if(h->id==x)
      return(h);
    h=h->next;
  }
  return(h);
}

void insertafter(struct node *h,int a,int b)
{
  struct node* a_node=NULL;
  struct node* b_node=NULL;
  a_node=find(h,a);
  if(a_node==NULL)
  {
    printf("not found");
   return;
  }
  b_node=createnode(b);
  b_node->next=a_node->next;
  a_node->next=b_node;
}
 
 struct node* insertbefore(struct node*h,int a,int b)
 {
  struct node* a_node=NULL;
  struct node* b_node=NULL;
  b_node=find(h,b);
  if(b_node==NULL)
  {
    printf("not found");
   return(h);
  }
  a_node=createnode(a);
  if(b_node==h)
  {
    a_node->next=b_node;
    return(a_node);
  }
}
 
struct node* insertfirst(struct node*h,int id)
{
  struct node*n=NULL;
  n=createnode(id);
  if(h==NULL)
    return(h);
  n->next=h;
  return(n);
}


int main()
{
  struct node*c={};
  c=insertlast(c,1);
  c=insertlast(c,2);
  c=insertlast(c,3);
  printlist(c);
  
  printf("inserted first list :- \n");
  c=insertfirst(c,5);
  printlist(c);
  printf("\n");
  
  printf("insert before list :- \n");
  c=insertbefore(c,9);
  printlist(c);
  printf("\n");
  
  delete(c);
}

