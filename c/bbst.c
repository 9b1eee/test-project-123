//not working
#include<stdio.h>
#include<stdlib.h>
struct node
{
  int value;
  struct node*l,*r;
  int height;
};

struct node*createnode(int value)
{
  struct node*t=NULL;
  t=malloc(sizeof(struct node));
  t->value=value;
  t->l=t->r=NULL;
  t->height=0;
  return (t);
}

int height(struct node*h)
{
  if(h==NULL)
    return(-1);
  return(h->height);
}

int max(int x,int y)
{
  if(x>y)
    return(x);
  return(y);
}

struct node*leftrotate(struct node*root)
{
  struct node*t=NULL;
  t=root->r;
  root->r=t->l;
  t->l=root;
  root->height=max(height(root->l),height(root->r))+1;
  t->height=max(height(t->l),height(t->r))+1;
  return(t);
}

struct node*rightrotate(struct node*root)
{
  struct node*t=NULL;
  t=root->l;
  root->l=t->r;
  t->r=root;
  root->height=max(height(root->l),height(root->r))+1;
  t->height=max(height(t->l),height(t->r))+1;
  return(t);
}

struct node*leftrightrotate(struct node*root)
{
  root->l=leftrotate(root->l);
  return(rightrotate(root));
}
  
struct node*rightleftrotate(struct node*root)
{
  root->r=rightrotate(root->r);
  return(leftrotate(root));
} 
  
 struct node*insertnode(struct node*root,int v)
 {

  if(root==NULL)
    return(createnode(v));
  if(v<root->value)
  {
    root->l=insertnode(root->l,v);
    if((height(root->l)-height(root->r))==2)
    {
      if(v<root->l->value)
        root=rightrotate(root);
      else
        root=leftrightrotate(root);
    }
  }
  else
  {
    root->r=insertnode(root->r,v);
    if((height(root->r)-height(root->l))==2)
    {
      if(v>root->r->value)
        root=leftrotate(root);
      else
        root=rightleftrotate(root);
    }
  }
  root->height=max(height(root->l),height(root->r))+1;
  return(root);
}
  
struct node*deletenode(struct node*root,int v)
{
  struct node*t=NULL;
  if(root==NULL)
    return(NULL);
  if(v<root->value)
  {
    root->l=deletenode(root->l,v);
    if(height(root->r)-height(root->l)==2)
    {
      if(height(root->r->r)>height(root->r->l))
        root=leftrotate(root);
      else
        root=rightrotate(root);
    }
  }
  else if(v>root->value)
  {
    root->r=deletenode(root->r,v);
    if(height(root->l)-height(root->r)==2)
    {
      if(height(root->l->l)>height(root->l->r))
        root=rightrotate(root);
      else
        root=leftrotate(root);
    }
  }
  else
  {
    t=root->r;
    while(t->l!=NULL)
      t=t->l;
    root->value=t->value;
    root->r=deletenode(root->r,t->value);
  }
  return(root);
}

void printpostorder(struct node*h)
{
  if(h==NULL)
    return;
  printpostorder(h->l);
  printpostorder(h->r);
  printf("%d\n",h->value);
}

int main()
{
  struct node*root=NULL; 
  root=insertnode(root,14);
  root=insertnode(root,23);
  root=insertnode(root,7);
  root=insertnode(root,10);
  root=insertnode(root,33);
  root=insertnode(root,56);
  root=insertnode(root,80);
  root=insertnode(root,66);
  root=insertnode(root,70);
  printpostorder(root);
}

        
        
        
        
        
        
        
        
        
        
        
        
        
        
        
        
        
        
        
        
        
        
        
        
