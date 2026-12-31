#include<stdio.h>
#include<stdlib.h>

struct node
{
  int val;
  struct node *l,*r;
};

struct node* createnode(int val)
{
  struct node*t=NULL;
  t=malloc(sizeof(struct node));
  t->val=val;
  t->l=NULL;
  t->r=NULL;
  return(t);
}

struct node* insertnode(struct node*root,int val)
{
  if(root==NULL)
    return(createnode(val));
  if(val<root->val)
    root->l=insertnode(root->l,val);
  else
    root->r=insertnode(root->r,val);
  return(root);
}

 void printinorder(struct node*root)
{
  if(root==NULL)
    return;
  printinorder(root->l);
  printf("%d",root->val);
  printinorder(root->r);
}               

int main()
{
  struct node*root=NULL;
  root=insertnode(root,4);
  root=insertnode(root,1);
  root=insertnode(root,2);
  root=insertnode(root,3);
  root=insertnode(root,5);
  
  printinorder(root);
}



























