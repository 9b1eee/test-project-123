#include<stdio.h>
#include<stdlib.h>
struct tnode
{
  struct tnode*l,*r;
  char c;
  int val;
};

struct node 
{
  struct node *next;
  struct tnode *t;
};

 struct tnode *createtnode(char c,int val)
 {
  struct tnode *t=NULL;
  t=malloc(sizeof(struct tnode));
  t->l=NULL;
  t->r=NULL;
  t->c=c;
  t->val=val;
  return(t);
}

struct node * createnode(struct tnode *c)
{
  struct node *s=NULL;
  s=malloc(sizeof(struct node));
  s->next=NULL;
  s->t=c;
  return(s);
}

void printlist(struct node*h)
{
  while(h!=NULL)
  {
    printf("%d\n",h->t->c);
    h=h->next;
  }
  
}

struct node *addnode(struct node*h,int val,char c)
{
  
  struct tnode *s=NULL;
  struct node *r=NULL,*n;
  if(h==NULL)
  {
    
    s=createtnode(c,val);
    return(createnode(s));
  }
  if(val < h->t->val)
  {
    
    s=createtnode(c,val);
    r=createnode(s);
    r->next=h;
    return(r);
  }
    
  r=h;
  while(r->next!=NULL && val <= r->next->t->val)
    r=r->next;
    
  s=createtnode(c,val);
  n=createnode(s);
  n->next=r->next;
  r->next=n;
  return(h);
}
 
struct node* tree(struct node *h)
{
  int val=0;
  while(h->next!=NULL)
  {
    struct tnode *s=createtnode('0',0);
    s->l=h->t;
    s->r=h->next->t;
    val=h->t->val+h->next->t->val;
    printf("%c",s->l->)
    
    struct node*p=createnode(s);
    h=addnode(p,p->t->val,p->t->c);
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
      h=h->next;
      free(newnode);
      return(h);
    }
  }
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

void print(struct tnode *h)
{
  if (h == NULL)
    return;
  if (h->c == '0')
    print(h->l);
  print(h->r);
  if ((h->c >= 'A' && h->c <= 'Z') || (h->c >= 'a' && h->c <= 'z'))
    printf("%c\n", h->c);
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
  printlist(h);
  h=tree(h);
  //print(h->t);
  
}
  
