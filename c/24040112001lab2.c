#include <stdio.h>
#include <stdlib.h>

struct node
{
  int e;
  struct node *l, *r;
};

struct node* create(int e)
{
  struct node *n= malloc(sizeof(struct node));
  n->e= e;
  n->l= n->r= NULL;
  return(n);
}

struct node* find(struct node *root, int x)
{
  struct node *t= NULL;
  if(root == NULL)
    return(NULL);
  if(x == root->e)
    return(root);
  t= find(root->l,x);
  if(t == NULL)
    t= find(root->r,x);
  return(t);
}

void addchild(struct node *root, int p, int c)
{
  struct node *parent= NULL, *child= NULL;
  parent= find(root,p);
  if(root == NULL)
  {
    printf("Error: root is NULL\n");
    return;
  }
  if(parent == NULL)
  {
    printf("Error: Parent not found\n");
    return;
  }
  if(parent->l != NULL && parent->r != NULL)
  {
    printf("Error: Parent has two children already.\n");
    return;
  }
  child= create(c);
  if(parent->l == NULL)
  {
    parent->l= child;
    return;
  }
  parent->r= child;
}

//Add code here
int IsBST(struct node *root)
{
 int t=0;
  if(root==NULL)
    return(1);
  if(root->l==NULL&&root->r==NULL)
    return(1);
  if(root->r==NULL && (root->l->e)<(root->e))
    t=IsBST(root->l);
  else if(root->l==NULL && (root->r->e)>(root->e))
    t=IsBST(root->r);
  else if((root->l->e)<(root->e)&&(root->r->e)>(root->e))
    t=IsBST(root->l);
  if(t==1)
    t=IsBST(root->r);
  else
    return(0);
 return(t);
}

int main()
{
  int p= 0, c= 0, x= 0;
  struct node *root= NULL;
  printf("Root: ");
  scanf("%d",&p);
  root= create(p);
  while(1)
  {
    printf("Add node (parent child (-1 -1 to stop)): ");
    scanf("%d%d",&p,&c);
    if(p == -1 && c == -1)
      break;
    addchild(root,p,c);
  }

  if(IsBST(root))
    printf("Yes! It is a BST.\n");
  else
    printf("No, it is not a BST.\n");
}
