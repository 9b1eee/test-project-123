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
    printf("%c\n",h->t->c);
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
  while(r->next!=NULL && val >= r->next->t->val)
    r=r->next;
    
  s=createtnode(c,val);
  n=createnode(s);
  n->next=r->next;
  r->next=n;
  return(h);
}
 
struct node *addnode2(struct node*h,struct node *p)
{
  
  struct node *r=NULL;
  if(p->t->val < h->t->val)
  {
    p->next=h;
    return(p);
  }
    
  r=h;
  while(r->next!=NULL && p->t->val >= r->next->t->val)
    r=r->next;
    
  p->next=r->next;
  r->next=p;
  return(h);
}

void print(struct tnode *h)
{
  if (h == NULL)
    return;
  printf("%c\n", h->c);
  print(h->l);
  //if ((h->c >= 'A' && h->c <= 'Z') || (h->c >= 'a' && h->c <= 'z'))
    //printf("%c\n", h->c);
  
  print(h->r);
}



struct node* tree(struct node *h)
{
  if(h==NULL||h->next ==NULL)
    return(h);
  int val=0;
  while (h != NULL && h->next != NULL) 
  {
    val=h->t->val+h->next->t->val;
    struct tnode *s=createtnode('0',val);
    s->l=h->next->t;
    s->r=h->t;
    //print(s);
    //printf("\n");
    
    struct node*p=createnode(s);
    //h=addnode(h,p->t->val,'0');
    h=addnode2(h,p);
    struct node*t=h->next->next;;
    free(h->next);
    free(h);
    h=t;
    //printf("Added a new node with freq= %d\n",val);
  }
  return(h);
}


int level(struct tnode *h,int x,int l)
 {
  static char a[100]={};
  int set=0,i=0;
  if(h==NULL)
    return(-1);
  if(h->c==x)
  {
    //a[l]='\0';
    while(i<=l)
    {
      printf("%c",a[i]);
      i=i+1;
    }
  }
  a[l]='0';
  set=level(h->l,x,l+1);
  if(set==-1)
  {
    a[l]='1';
    set=level(h->r,x,l+1);
  }
  return(set);
}
void encode(struct node *h,char arr[])
{
  int i=0,l=1;
  char ans[100]={};
  while(arr[i])
  {
    level(h->t,arr[i],0);
    i=i+1;
 }
}

void decode(struct tnode *h,char a[])
{
  struct tnode*t=h; 
  int j=0;
  //printf("%s",a);
  while(a[j])
  {
    if(a[j]=='0')
    {
      t=t->l;
     // printf("if 0= %c\n", t->c);
    }
    else if(a[j]=='1')
   {
      t=t->r;
      //printf("if 1= %c\n", t->c);
    }
    if ((t->c >= 'A' && t->c <= 'Z') || (t->c >= 'a' && t->c <= 'z'))
    {
      printf("%c", t->c);
      t=h;
    }
    j=j+1;
  }
}    
   
int main()
{
  struct node *h=NULL;
  char c,arr[100]={};
  int val=0,n=0,i=0;
  printf("enter total no of entries");
  scanf("%d",&n);
  while(n>0)
  {
    printf("enter alpha and frequency;- ");
    scanf(" %c %d", &c , &val);
    h=addnode(h,val,c);
    n=n-1;
  }
  //printlist(h);
 // printf("\n");
  h=tree(h);
  //print(h->t);
  printf("\n");
  printf("enter a word for encoding:-   ");
  scanf("%s",arr);
  encode(h,arr);
  printf("\n");
  printf("\n");
  char a[100]={};
  printf("decode value:-   ");
  scanf("%s", a);
  decode(h->t, a);
  
  printf("\n");
  printf("\n");
}
