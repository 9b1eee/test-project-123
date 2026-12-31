public class croc02{
	
	public static void main(String... args)
	{
		int fish=5;
		int[] arr=new int[fish];
		int k=2;
		int j =0;
		int l =0;
		int i=0;
		int y=0;
		for(i=0;i<fish;i++)
		{
			arr[i]=i+1;
		}
		i=0;
		while(i<fish)
		{
			if(j >= fish)
        			j = 0;
			
			if(arr[j]!=0)
			{
				System.out.println(arr[j]);
				arr[j]=0;
				j++;
				i=i+1;

				l=0;
				if(i==fish)
					break;
				
				while(l<k)
				{
					if(j>=fish)
						j=0;
					if(arr[j]!=0)
						l++;
					j++;
				}
			}
			else
			{
				j=j+1;
			}
		}
	}
}
			
			
			
