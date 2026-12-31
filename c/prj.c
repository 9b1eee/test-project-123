#include<stdio.h>
#include<stdlib.h>
struct tnode
{
  struct tnode*l,*r;
  char c;
};

struct node 
{
  int val;
  struct node *next;
  struct tnode *t;
};

 struct tnode *createtnode(char c)
 {
  struct tnode *t=NULL;
  t=malloc(sizeof(struct tnode));
  t->l=NULL;
  t->r=NULL;
  t->c=c;
  return(t);
}

struct node * createnode(int val,struct tnode *c)
{
  struct node *s=NULL;
  s=malloc(sizeof(struct node));
  s->val=val;
  s->next=NULL;
  s->t=c;
  return(s);
}

struct node *addnode(struct node*h,int val,char c)
{
  struct tnode *s=NULL;
  struct node *t=NULL,*n;
  if(h==NULL)
  {
    s=createtnode(c);
    return(createnode(val,s));
  }
  if(val<h->val)
  {
    s=createtnode(c);
    t=createnode(val,s);
    t->next=h;
    return(t);
  }
  
  t=h;
  while(t->next!=NULL && val <= t->next->val)
    t=t->next;
  s=createtnode(c);
  n=createnode(val,s);
  n->next=t->next;
  t->next=n;
  return(h);
}
 

struct node* tree(struct node *h)
{
  int val=0;
  while(h->next!=NULL)
  {
    struct tnode *s=createtnode('0');
    s->l=h->t;
    s->r=h->next->t;
    val=h->val+h->next->val;
    
    struct node*p=createnode(s,val);
    h=addnode(p,p->val,p->t->c);
    if(h->next->next!=NULL)
    {
      struct node*newnode=NULL;
      newnode=h;
      h=h->next->next;
      free(newnode->next);
      free(newnode);
      if(h->next==NULL)
        return(h);
    }
    else
    {
      struct node*newnode=NULL;
      newnode=h;
      free(h->next);
      return(newnode);
      
    }
  }
}void print(struct tnode *h)
{
  if(h==NULL)
    return;
  print(h->l);
  print(h->r);
  printf("%c\n",h->c);
}

int level(struct tnode *h,char x,int l)
 {
  int set=0;
  if(h==NULL)
    return(-1);
  if(h->c==x)
    return(l+1);
  set=level(h->l,x,l+1);
  if(set==1)
    set=level(h->r,x,l+1);
  return(set);
}
    
int main()
{
  struct node *h=NULL;
  char c;
  int val=0,n=0;
  printf("enter total no of entries");
  scanf("%d",&n);
  while(n>0)
  {
    printf("enter alpha and frequency;- ");
    scanf(" %c %d", &c , &val);
    h=addnode(h,val,c);
    n=n-1;
  }
  h=tree(h);
  //n=level(h->t->l,h->t->c,0);
  //printf("%c",h->t->l->c);
  //print(h->t);
}
  
