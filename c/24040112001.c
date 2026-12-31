/*
Given two strings, the following code attempts to find the union of all the distinct letters in the two strings in the alphabetic order.
The two strings will always be in lower case only. No other input is acceptable (no spaces or no other symbols).

For example, if the two strings are "ababab" and "dbdbdbcd", then the union is "abcd".
For example, if the two strings are "abcde" and "fghij", then the union is "abcdefghij".
For example, if the two strings are "a..z" and "a..z", then the union is "a..z".
But the solution seems not to work! Fix it by adding your code at the assigned location and do not modify any other part of the code.
Explaining why it does not work in English (5M)
Writing your idea in English to fix the problem (5M)
Complete Working Code (10M)
There are no need of any extra variables, but if you need you can add variables.
Examples to try out:
ccbbgg ababab --> Output should be abcg
bqqbqq rsyyrs --> Output should be bqrsy
*/

#include <stdio.h>

int main()
{
  char str1[100]= {}, str2[100]= {}, str3[27]= {};
  int i= 0, j= 0;
  printf("Enter two strings separated by a space: ");
  scanf("%99s",str1);
  scanf("%99s",str2);
  printf("String1= %s and String2= %s\n",str1, str2);

  while(str1[i])
  {
    str3[str1[i]-'a']= str1[i];
    i= i+1;
  }
  i= 0;
  while(str2[i])
  {
    str3[str2[i]-'a']= str2[i];
    i= i+1;
  }

  //Your code here...
  int p=0;
  while(j<27)
  {
    if(str3[j]==0)
      j=j+1;
    else
    {
      str3[p]=str3[j];
      p=p+1;
      j=j+1;
    }  
  }
  printf("The union of the distinct letters of the two strings is: %s\n",str3);
}


/* it does not work because in character array str3 the elements are stored in such a way that it is not continues
for example str3=a,b,c,_,_,_,g will be stored so for printing we are using %s because of that after space nothing will come as output.if we arrange the like in before example like str3=a,b,c,g then it will work.

we want to arrange the letter together as per the order.
so we can do like 'p'is the new variable and by using p we are arrange them and by using'j' i found that where all the letters are present and they tranfered to location p and incremented p if any letter found and j has been going on incrementing;

finalone
