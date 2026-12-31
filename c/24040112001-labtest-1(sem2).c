#include <stdio.h>
#include <stdlib.h>

struct Vector
{
  int v;
  struct Vector *n;
};

struct Vector* CreateVector(int c)
{
  struct Vector *vec= malloc(sizeof(struct Vector));
  vec->v= c;
  vec->n= NULL;
  return(vec);
}

struct Vector *InsertLast(struct Vector *vec, int c)
{
  struct Vector *vec1= CreateVector(c), *t= vec;
  if(vec == NULL)
    return(vec1);
  while(t->n != NULL)
    t= t->n;
  t->n= vec1;
  return(vec);
}

struct Vector* ScalarMultiply(struct Vector *vec, int c)
{
  struct Vector *ans= NULL;
  
  /* Your code here */
  struct Vector *h=vec;
  while(h!=NULL)
  {
    ans=InsertLast(ans,(h->v)*c);
    h=h->n;
  }
  return(ans);
}

int Dimension(struct Vector *vec)
{
  int dim= 0;
  
  /* Your code here */
  struct Vector*t=NULL;
  t=vec;
  while(t!=NULL)
  {
    dim=dim+1;
    t=t->n;
  }
  
  return(dim);
}

struct Vector* Add(struct Vector *vec1, struct Vector *vec2)
{
  struct Vector *ans= NULL;
  if(Dimension(vec1) != Dimension(vec2))
  {
    printf("Error: Two Vectors with unequal dimensions cannot be added!\n");
    return(NULL);
  }
  
  /* Your code here */
  struct Vector *a=vec1,*b=vec2;
  int k=0;
  while(a!=NULL)
  {
    k=(a->v)+(b->v);
    ans=InsertLast(ans,k);
    a=a->n;
    b=b->n;
  }
  return(ans);
}

int DotProduct(struct Vector *vec1, struct Vector *vec2)
{
  int dp= 0;
  if(Dimension(vec1) != Dimension(vec2))
  {
    printf("Error: Dot product between two Vectors with unequal dimensions is not possible!\n");
    return(-1);
  }
  
  /* Your code here */
  struct Vector*a=vec1,*b=vec2;
  int k=0;
  while(b!=NULL)
  {
    k=(a->v)*(b->v);
    dp=dp+k;
    a=a->n;
    b=b->n;
  }
  
  return(dp);
}

void PrintVector(struct Vector *vec)
{
  while(vec != NULL)
  {
    printf("|%d|\n",vec->v);
    vec= vec->n;
  }
}

int main()
{
  struct Vector *v1= NULL, *v2= NULL, *ans= NULL;
  int dp= 0,dim=0;
  v1= InsertLast(v1,1);
  v1= InsertLast(v1,2);
  v1= InsertLast(v1,3);
  //v1= InsertLast(v1,4);
  v2= InsertLast(v2,4);
  v2= InsertLast(v2,5);
  v2= InsertLast(v2,6);
  //v2= InsertLast(v2,0);
  PrintVector(v1);
  printf("\n");
  PrintVector(v2);
  printf("\n");
  ans= Add(v1,v2);
  PrintVector(ans);
  printf("\n");
  ans= ScalarMultiply(v2,-2);
  PrintVector(ans);
  printf("\n");
  dp= DotProduct(v1,v2);
  printf("Dot Product= %d\n",dp);
  dim=Dimension(v1);
  printf("Dimension= %d\n",dim);
}
