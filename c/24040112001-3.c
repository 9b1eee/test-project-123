//Include your code only in the two functions
#include <stdio.h>

//Returns 1 if it is a heap and 0 otherwise. (10 Marks)
int IsHeap(int *arr, int N)
{
  int i=0;
  if(N==1)
    return(1);
  while(i<N)
  {
    if((2*i+1==N||2*i+2==N)||2*i+1<N && arr[2*i+1]<arr[i]&&2*i+2<N && arr[2*i+2]<arr[i])
    {
      //printf("%d %d %d\n",arr[i],arr[2*i+1],arr[2*i+2]);
      if(2*i+1==N||2*i+2==N)
        break;
        i=i+1;
    }
    else
      return(0);
  }
  return(1);
}

//Returns the sum of leaves of a heap. (10 Marks)
int SumOfLeaves(int *arr, int N)
{
  int i=0,sum=0;
  if((N-1)%2==0)
    i=((N-1)/2);
  else
    i=((N+1)/2);
  while(i<N)
  {
    //printf("%d\n",arr[i]);
    sum=sum+arr[i];
    i=i+1;
  }
  return(sum);
}

int main()
{
  int arr[100]= {}, N= 0, i= 0, k= 0, s= 0;
  printf("Enter N (less than 100): ");
  scanf("%d",&N);
  for(i= 0; i < N; i= i+1)
    scanf("%d",&arr[i]);
  k= IsHeap(arr, N);
  if(k == 1)
  {
    printf("It is a heap!\n");
    s= SumOfLeaves(arr, N);
    printf("Sum of leaves= %d\n",s);
  }
  else
  {
    printf("Not a heap\n");
  }
}
