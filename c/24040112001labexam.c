/*
Reversort is an algorithm to sort a list of distinct integers in increasing order.
The algorithm is based on the "Reverse" operation.
Each application of this operation reverses the order of some contiguous part of the list.

The pseudocode of the algorithm is the following:

Reversort(L):
  for i := 0 to length(L) - 2 (inclusive)
    j := position with the minimum value in L between position i and position length(L) - 1, inclusive.
    Reverse(L[i..j])
    
With this pseudocode, implement the two functions below - Reverse and Reversort.
Correct code for Reverse - 10 Marks
Correct code for Reversort - 10 Marks

There is no need to change any code in main().

Note that both Reverse and Reversort return an integer.
The most expensive part of executing the algorithm is the Reverse operation. 
Therefore, the measure for the cost is the length of the sublist passed to Reverse.
The cost of the whole algorithm is the sum of the costs of each Reverse.
Implement the cost calculation using the functions Reverse and Reversort and return that as an integer - 10 Marks.

Wish you the very best! Sairam. 
*/


#include <stdio.h>

int Reverse(int arr[], int i, int j)
{
  int p=0,t=0,l=0,s=0;
  l=j-i;
  p=((l+1)/2);
  printf("  p=%d\n",p);
  while(s<p)
  {
    t=arr[i];
    arr[i]=arr[j];
    arr[j]=t;
    i=i+1;
    j=j-1;
    s=s+1;
  }
  for(i= 0; i < 9; i= i+1)
    printf("%d ",arr[i]);
  printf("\n");
  return(0);
  
}

int Reversort(int arr[], int N)
{
  int i=0,min=0,k=0,r=0,j=0;
  for(i=0;i<=N-2;i=i+1)
  {
    printf("  i=%d",i);
    k=i+1;
    min=arr[i];
    printf("  min1=%d",min);
    while(k<N)
    {
      if(arr[k]<min)
      {
        printf("  entry=%d",k);
        min=arr[k];
        j=k;
      }
      k=k+1;
    }
    printf("  min=%d  j=%d",min,j);
    r=Reverse(arr,i,j);
     if(r==0)
      continue;
  }
}

int main()
{
  int arr[]= {2,4,5,8,7,9,3,1,6}, N= 9, i= 0;
  int c= Reversort(arr,N);
  for(i= 0; i < N; i= i+1)
    printf("%d\n",arr[i]);
  printf("The total cost of Reversort= %d\n",c);
}

/*to find the cost create a variable named cost and (j-i)+1 is the cost of each reverse and sum =sum+1 cost
to find reverse we send i and j to the funvtion and by the given type of method we will reverse by getiing the half of length of the numbers in that space .*/

