//Given a set of numbers, find the sum of all the carry.
//Writing your idea in pseudocode will fetch 10 Marks.
#include <stdio.h>

//Counts number of digits
int cd(int n)
{
  int count= 0;
  while(n > 0)
  {
    n= n/10;
    count= count+1;
  }
  return(count);
}

int main()
{
  int a[100]= {}, N= 0, i= 0, sum= 0, k= 0, max= 0, carry_sum= 0;
  printf("Enter number of entries: \n");
  scanf("%d",&N);
  //Assumption: N <= 100
  printf("Enter the numbers: \n");
  while(i < N)
  {
    scanf("%d",&a[i]);
    i= i+1;
  }

  //Assumption: arr[i] >= 0 for all i
  max= a[0];
  i= 1;
  while(i < N)
  {
    if(a[i] > max)
      max= a[i];
    i= i+1;
  }
  k= cd(max);

  //Your code can be added here
  int j=0,l=0,s=0,z=0;
  i=0;
  while(i<k-1)
  {
    j=0;
    s=0;
    while(j<N)
    {
      l=cd(a[j]);
      if(l>=1)
      {
        s=s+a[j]%10;
        a[j]=a[j]/10;
      }
     
      //  printf(" sum%d=%d",j,s);
      
      j=j+1;
    }
    s=s+z;
    //printf("\ns=%d\n",s);
    if(s>10)
    {
      z=(s-z)/10;
      sum=sum+s/10;
      
    }
    i=i+1; 
  }
   

  printf("Carry Sum= %d\n",sum);
}
