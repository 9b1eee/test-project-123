#include <stdio.h>
int main()
{
  int i=0,j=0,k=0,sum=0,z=0,x=0,y=0,r=0;
  printf("enter number of rows and columns");
  scanf("%d",&r);
  int a[100][100]={};
  printf("enter number of elements\n");
  for(i=0;i<r;i=i+1)
  {
    for(j=0;j<r;j=j+1)
    {
      scanf("%d",&a[i][j]);
    }
  }
  
  //rows
  for(i=0;i<r;i=i+1)
  {
    k=k+1;
    sum=0;
    for(j=0;j<r;j=j+1)
    {
      sum=sum+a[i][j];
    }
    if(k==1)
      z=sum;
    if(sum==z)
    {
      i=i+1;
      continue;
    }
    else
    {
      i=0;
      break;
    }
  }
  //columns
  i=0;
  while(i<r)
  {
    sum=0;
    for(j=0;j<r;j=j+1)
    {
       sum=sum+a[j][i];   
    }
    if(sum==z)
    {
      i=i+1;
    }
    else
    {
       i=0;
      break;
    }
    i=i+1;
  }
    if(i==r+1||i==r)
    {
      for(i=0;i<r;i=i+1)
      {
        x=x+a[i][i];
      }
        j=r-1;
        for(i=0;i<r;i=i+1)
        {
          y=y+a[i][j];
          j=j-1;
        }
        if(x==y&&y==z)
          printf(" yes it is a magic matrix\n");
      }
      else
        printf("no! its not a magic square\n");
  }
