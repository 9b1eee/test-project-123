
#include<vector>//vector
#include<iostream>
#include<fstream>
#include<ctime>
#include "classdept.cpp"//naive programming
using namespace std;



int dept::balance = 0;//static varible balance
bool is_member(string usname,int rn)//it is a fuction used to check if user is a dept member or not
{
	ifstream file("C:/Users/dmacs-24040112001/Documents/dept_members.txt");//reading the file

	   if (!file)
	   {
           cout << "File not opening!\n";
           return 0;
        }
		int id, year;
		string name, course;
		string header;
		bool logged=false;
		getline(file, header);
		while (file >> id >> name >> year >> course)
		{

    	   if (id==rn && name == usname)//if the name of the user and rollnumber matches with any data that exist in the deot members file it will give true
    	   {
        		logged = true;
        		break;
            }
	 	}

 	 	file.close();
 	 	return(logged);//functoin will return bool value by validating the check
}


class join_dept : public dept
{
public:
    void check_eligibility()//checking eligiblity of the student through tests mark
    {
        int mark = 0;
        string y;
        int drawing_score = 0, painting_score = 0;
        int dedication_score = 0, creative_score = 0;

        cout << "\nEnter ID: ";
        cin >> id;
        cout << "Enter Name: ";
        cin >> name;
        cout << "Enter Course: ";
        cin >> course;
        cout << "Enter Year: ";
        cin >> year;
        
		//process of checking the eligibilty through question and mark analysis  basis
        
		cout << "Skilled in Drawing (y/n): ";
        cin >> y;
        if (y == "y")
            drawing_score = 30;
     	  else if(y != "x" && y != "X" && y!= "n" && y !="N")
        {
      	 	cout<<"invalid entry!!!!"<<endl;
		      }

        cout << "Skilled in Painting (y/n): ";
        cin >> y;
        if (y == "y")
            painting_score = 30;

        cout << "Skilled in Model Making (y/n): ";
        cin >> y;
        if (y == "y")
            dedication_score = 30;

        cout << "Rate imagination (out of 100): ";
        cin >> creative_score;
        if(creative_score<0|| creative_score>100)
        {
        	cout<<"creative score invalid: ";
        	creative_score=0;
		}

        cout << "Any art awards? (y/n): ";
        cin >> y;

        mark = drawing_score + painting_score + dedication_score + creative_score;

        if (y == "y")
            mark += 50;

        if (mark > 150)//actual check happens here by comparing all total with a fixed value 150
        {
        	system("cls");//clkears screen
            cout << "\nYou are SELECTED!\n";
            
            dept d(id,name,course,year);//creates object for dept too add the member if eligible
            
        }
        else//statement used to print the user is not selected
        {
        	system("cls");
        	
            cout << "\nYou are NOT selected.\n";
        }
    }
};


class activity;

class others : virtual public dept//because of ambiguty we use virtual here//avoid diamond problem
{
    int price=0, quant, ppp;
    string item, itname;
    int quantity;
    int reason_here;
    int amount=0;
   	int prc;

public:
	   
    ~others()
    {
        register_visit(name, "OUT");//this is used to add name in register when a guy enter the dept
    }

    void reason()//function for other where it will ask user why they are here and according to the menu appears
    {
        cout << "\nWhy are you here?\n";
        cout << "1. Help\n";
        cout << "2. Fine Payment\n";
        cout << "3. purchase\n";
        cout << "Enter choice: ";
        cin >> reason_here;

        if (reason_here == 1)
            help();
        else if (reason_here == 2)
        {
        	cout << "\nEnter your Name: ";
        	cin >> name;

        	cout << "Enter your id: ";
        	cin >> id;

        	cout << "Enter Year of Study: ";
        	cin >> year;
        	fine(name,id);
		}
        else if (reason_here == 3)
            purchase();
        else
            cout << "Invalid choice!\n";
    }
	void help();
    void fine(string name, int id)
    {
        register_visit(name, "IN");
        
        cout << "Enter fine amount: ";
        cin >> amount;
        cout << "Fine paid successfully!\n";
    }
	int getfine()
	{
		return(amount);
	}
	
    int purchase()//this function is for other user if they want to buy something from dept
    {
    	int qty;
    
    	//declared vector int quantity,price and string name to store the values in the require list
 	 	vector<int>quantity;
		vector<int>price;
		vector<string>name;
		int i=0;
  		cout << "\nEnter item required: ";
	    cin >> item;
		cout << "Enter quantity: ";
 		cin >> qty;
	 	ifstream fin("C:/Users/dmacs-24040112001/Documents/existing_item.txt");//opening existing item file 
    		 	
		string n;
		int p,q;
		
		while(fin>>n>>p>>q)
		{
			//storing value to vector
			name.push_back(n);
			quantity.push_back(q);
			price.push_back(p);
		}
		fin.close();
		//checking whether the given item avilable or given quantity available
		while(i<name.size())
		{
  		    if(name[i] == item)
      		{
   	    	    if(quantity[i] >= qty)
           		{
        	        quantity[i] = quantity[i] - qty;
      	    		price[i]=quantity[i] * price[i];
      	    		prc=price[i];
   				 	cout << "pay amount "<<prc<<"$ and issue item.\n";
      			}
            	else
           		{
        	        cout << "stock Not available\n";
		        }  
       		}
       		i++;
         }
        // cout << "stock Not available\n";
         
         ofstream fout("C:/Users/dmacs-24040112001/Documents/existing_item.txt",ios::trunc);//ios::trunc is used to clear the whole file
		 //this for loop is for returning the the existing file after deducting the quntity
    	 for(int i=0;i<name.size();i++)
    	 {
             fout<<name[i]<<" "<<quantity[i]<<" "<<price[i]<<endl;
   		 }

    	 fout.close();
    	 return(0);
    }

    int getprice()//give the price as return
    {
    	return(prc);
	}
};


class activity : public others
{
    string f, act;
    char x;
    string ac[100];
    string fu[100];
    int count;

public:
    void list_of_function()
    {
        ifstream fin("C:/Users/dmacs-24040112001/Documents/event_list.txt");
		vector<string> event;
		string f2;
		
        cout << "\n---- Event List ----\n";
        while (getline(fin, f))
        {
            cout << f << endl;
            event.push_back(f);
        }
        fin.close();
        cout<<"do you want to contribute in any function(y/n): "<<endl;
        cin>>x;
        if(x=='y'||x=='Y')
        {
        	cout<<"enter function name that you want to contribute from list: ";
        	cin>>f2;
       
			cin.ignore();  
			int i=0;
			bool found=false;
			while(i < event.size())
    		{
                if (event[i] == f2)
        		{
                    found = true;
            		break;
  				}
       			i++;
			}
			if (found == true)
			{
    	        cout << "you have selected " << f2 << " as an event" << endl;
			}
    		else
			{
 		        cout << "event invalid........" << endl;
			}
		}
    }

    bool enter_activity()
    {
        count = 0;
        ifstream fin("C:/Users/dmacs-24040112001/Documents/activity.txt");
		vector<string> activity;
		string a2;
		
        cout << "\n---- Activity List ----\n";
        while (getline(fin, f))
        {
            cout << f << endl;
           activity.push_back(f);
        }
        fin.close();
        cin.ignore(); 

        cout << "Enter activity name: ";
        cin >> a2;

        int i=0;
		bool found=false;
		while(i < activity.size())
    	{
            if (activity[i] == a2)
        	{
                found = true;
            	break;
       		}
       		i++;
   		}

       if (found == true)
		{
    	    cout << "you have selected " << a2 << " as an activity" << endl;
		}
    	else
		{
 		    cout << "activity invalid........" << endl;
 		    return(false);
		}
		return(true);
		
    }
};


class stores
{
	public:
		stores()
		{
			string name;
			int quant;
			ifstream fout("C:/Users/dmacs-24040112001/Documents/required_item.txt");
			cout<<"list received successfully!!!"<<endl;
			//string head;
			//getline(fout,head);
			cout<<"\n\n------------------------list item------------------------\n\n"<<endl;
			while(fout>>name>>quant)
			{
				cout<<name<<" "<<quant<<endl;
			}
			cout<<"\n";
			cout<<"you will get item soon as possible!!!!"<<endl;
		}
};

class item_access:virtual public dept
{
	
	
	public:
		int y;
		int i;
		char x;
		string name,course;
		int quant,ppp,id,year;
		int total=0;
		 bool logged;
		 /*item_access()
		 {
		  } 
		item_access(string usname,int rn)
		{
			 ifstream file("C:/Users/dmacs-24040112001/Documents/dept_members.txt");
			 if(!file)
			 		  cout<<"its not here:";
		  
			 string head;
			 getline(file,head);
			logged='f';

			 while (file >> id >> name >> year >> course)
        	 {
                if (id == rn && name == usname)
               {
                   cout << "User Verified\n";
                   logged = 'y';
            	}
        	}
            file.close();
		}*/
		void get_exist()
		{
			
			 cout<<"----------existing item----------"<<endl;
             cout<<"------------------------------------"<<endl;
  			 ifstream file("C:/Users/dmacs-24040112001/Documents/existing_item.txt");
  			 /*if(!file)
  			 		  cout<<"file not opened"<<endl;
	 		  else
	 		  	  cout<<"file opened"<<endl;*/
	 		 string head;
			 getline(file, head);
			 	  
  			 string item;
    		 int q,p;

    		 while (file >> item >> q >> p)
    		 {
    		 	//cout<<"yess itss here";
        	     cout << item << "  " << q << "  " << p << endl;
   			 }

    		 file.close();
    		 x='f';
	  	 	cout<<"do you want to add existing item(y/n): "<<endl;
	  	 	cin>>x;
	  	 	
 	 		if(x=='y'||x=='Y')
     		{
     			add_exist();
			}
		}
		void add_exist()
		{
			ofstream file("C:/Users/dmacs-24040112001/Documents/existing_item.txt",ios::app);
     			cout<<"how many items u want to add? "<<endl;
     			cin>>y;
     			while(y>0)
     			{
     				cout<<"enter item name ,quant,ppp: "<<endl;
     				cin>>name>>quant>>ppp;
     				file<<name<<" "<<quant<<" "<<ppp<<endl;
     				y=y-1;
				 }
		}
		int req_item()
		{
			ofstream file("C:/Users/dmacs-24040112001/Documents/required_item.txt");
			x='y';
			
			
			while(x == 'y'||x == 'Y' )
			{
				cout<<"entetr item name,quant: ";
				cin>>name>>quant;
				
				file<<name<<" "<<quant<<endl;
				
				cout<<"anything more(y/n)?  ";
				cin>>x;
			}
			cout<<"items added sucessfully!!!"<<endl;
			file.close();
			
			ifstream fin("C:/Users/dmacs-24040112001/Documents/required_item.txt");
			string head;
			getline(fin,head);
			while(fin>>name>>quant>>ppp)
			{
				cout<<name<<" "<<quant<<" "<<endl;
			}
			x='f';
			cout<<"do you want transfer list(y/n): "<<endl;
			cin>>x;
			if(x == 'y' || x == 'Y')
		 	{
		 		stores s1;
			 }
			return (0);	
		}
		
};

void others::help()
{
	bool x;
	int cost;
        cout << "\nEnter your Name: ";
        cin >> name;

        cout << "Enter your id: ";
        cin >> id;

        cout << "Enter your Course: ";
        cin >> course;

        cout << "Enter Year of Study: ";
        cin >> year;

    activity a1;
    a1.list_of_function();
    x=a1.enter_activity();
    if(x==true)
    {
    	char d='f';
    	item_access x1;
    	x=is_member(name,id);
 		if(x==true)
 		{
 			
 		    x1.get_exist();
 		}
 		d='f';
 		cout<<"enter required items ,name,quant,ppp: "<<endl;
	 	x1.req_item();
	 	d='f';
	 	cout<<"do you want to transfer the list to stores(x/y): ";
	 	cin>>d;
	 	if(d=='y'||d=='Y')
	 	{
	 		stores s1;
	 		ofstream file("C:/Users/dmacs-24040112001/Documents/required_item.txt",ios::trunc);
	 		file.close();
		 }
		 else
		 {
		 	cout<<"list has been kept in draft"<<endl;
		 }
	}
 	
 	
   
};

class deptbalance:public item_access ,public others
{
	public:
	void calculate()
	{
	 	 ifstream fin("C:/Users/dmacs-24040112001/Documents/balance.txt");
	 	 fin>>dept::balance;
	 	 fin.close();
 	  total=dept::balance+getprice();
	  total=dept::balance+getfine();

	  ofstream file("C:/Users/dmacs-24040112001/Documents/balance.txt",ios::out | ios::trunc);
	  
      file<<dept::balance;
      file.close();

	}
	

	void display()
	{
		int amount;
	    ifstream fout("C:/Users/dmacs-24040112001/Documents/balance.txt");
	   fout>>amount;
	  cout<<"current balance in dept account= "<<amount<<endl;		
	  fout.close();
	}
	  
	
};



	
int main()
{
    cout << "====== WELCOME TO ART AND ATTIRE ======\n";
	int i;
    char x,y;
    bool b;
    cout << "\nAre you a Department Member? (y/n): ";
    cin >> x;
	system("cls");
    if (x == 'y')
    {
        int rn;
        string usname;
        cout << "\n---- Member Login ----\n";
        while(true)
        {
            try
			{
        	    cout<<"enetr your name: ";
        		cin>>usname;
				i=0;	
        		while(usname[i])
        		{
        		    if(usname[i]>=64 && usname[i]< 91 || usname[i]>96 && usname[i]<123)
    				    i=i+1;
    				else
				        throw"name must be alphabet start from first!!!";
		        
				}
				cout << "Enter roll number: ";
  		    	cin >> rn;
 		  		 if(rn<0)
 		            throw "id must be +ve!!!";

       		    break;
			}
				catch(const char *error)
				{
				    cout<<error<<endl;
				}
        
		}
	
	
		system("cls");
        bool logged=is_member(usname,rn);
        if (logged == true)
        {
            cout << "\nLogin Successful! Welcome " << usname << endl;

            dept d1;
            d1.register_visit(usname, "IN");

            int mchoice;
            while(true)
			{
                cout << "\n-------------------- MEMBER MENU -----------------\n";
            	cout << "1. View Department Members\n";
            	cout << "2. Item Access\n";
            	cout << "3. Activities\n";
            	cout << "4. Fine Payment\n";
            	cout << "5. check balance\n";
            	//added excetional handling
            	try
            	{
            		cout << "Enter choice: ";
            		cin >> mchoice;
            		if(mchoice<1 || mchoice>5)
       					 throw "=====================invalid choice=====================";
					system("cls");
			
			    	if (mchoice == 1)
             		{
                        d1.dept_members();
			         }
            		 else if (mchoice == 2)
            		 {
                	     b=is_member(usname,rn);
         		  	     if (b==true)
         		  	     {
         		  	 	    item_access ol;
         		  	 	    ol.get_exist();
 			           	    cout<<"do you want to order new item(y/n): ";
         		  	 	    cin>>x;
         		  	 	    if(x=='y'||x=='Y')
   		  	 				  ol.req_item();
                          }
                     }
            		 else if (mchoice == 3)
            		 {
                 	     activity al;
                	 	 al.list_of_function();
                	 	 al.enter_activity();
            		 }
            		 else if (mchoice == 4)
            		 {
                 	     deptbalance b1;
                	 	 b1.fine(usname,rn);
                	 	 b1.calculate();
            		 }
                	 else if (mchoice == 5)
            		 {
                 	    deptbalance b1;
                	 	b1.display();
             		}
             		 cout<<"do you  want to check something else(y) or (n): ";
                	 cin>>x;
                	 if(x=='y'||x=='Y')
       				    continue;
         			else
            		{
            		    d1.register_visit(usname, "OUT");
                		cout << "\nLogged out successfully!\n";
                    	break;
    				}
     			}
       			catch(const char* error)
        		{
                    cout <<error<<endl;
       			}
			}
        }
        else
        {
            cout << "\nplease dont lie brother!!!!.\n";
        }
    }
    else if (x == 'n')
    {
        int nchoice;
        cout << "\n====== VISITOR MENU ======\n";
        cout << "1. Join Department\n";
        cout << "2. Help / Fine / Item Access\n";
        //added exceptional handling
        try
		{
			cout << "Enter choice: ";
        	cin >> nchoice;
        	if(nchoice<1 || nchoice>2)
       	        throw "\n\n=======================choice invalid!!!=======================\n\n";
       	    if (nchoice == 1)
        	{
                join_dept s1;
            	s1.check_eligibility();
            	deptbalance b1;
            	b1.calculate();
        	}
        	else if (nchoice == 2)
        	{
                deptbalance b1 ;
            	b1.reason();
            	b1.calculate();
       		}
		}
        catch(const char* error)
        {
        	cout<<error<<endl;
		}
    }
    else
    {
        cout << "Invalid input!\n";
    }

    cout << "\nThank you for visiting!\n";
    return 0;
}
/*
	
	
	
    cout << "====== WELCOME TO ART AND ATTIRE ======\n";

    char choice;
    int x=0,rn=0;
    cout<<"enetr the number:"<<endl;
	cout<<"1) department member";
	cout<<"2)public";
	cin>>x;
	if(x==1)
	{
		cout<<"enter roll number: ";
		cin>>rn;
		ofstream fin("C:/Users/dmacs-24040112001/Documents/dept_members.txt")
		while(fin >> id >> name >> year >> course)
		{
			if(id==rn)
			{
				vali
			}
		}
	}
    cout << "For joining (j) / Others (o): ";
    cin >> choice

    if (choice == 'j')
    {
        join_dept s1;
        s1.check_eligibility();
    }
    else if (choice == 'o')
    {
        others o1;
        
        o1.reason();
    }
    else
    {
        cout << "Invalid choice!\n";
    }

    cout << "\nThank you for visiting!\n";
    return 0;*/


