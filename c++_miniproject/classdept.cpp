#include<vector>
#include<iostream>
#include<fstream>
#include<ctime>
using namespace std;


class dept
{
public:
    long long int id, year, age;
    string name, course;
    static int balance;
    dept(){
	}
    dept(int id,string name,string course,int year)
    {
        add_stud(id,name,course,year);
    }

    void register_visit(string name, string action)
    {
        ofstream file("C:/Users/dmacs-24040112001/Documents/register.txt", ios::app);
        time_t now = time(0);
        char* dt = ctime(&now);
        file << name << "  " << action << "  " << dt;
        file.close();
    }

    void add_stud(int id, string name, string course,int year)
    {
        ofstream file("C:/Users/dmacs-24040112001/Documents/dept_members.txt", ios::app);
        file << id << " " << name << " " << year << " " << course << endl;
        file.close();
		
        cout << "\nWelcome to ART AND ATTIRE Department!\n";
        dept_members();
    }

    void dept_members()
    {
        cout << "\n----- Department Members -----\n";
        ifstream file("C:/Users/dmacs-24040112001/Documents/dept_members.txt");
        //if(!file)
 		 //cout<<"no";
 		 string head;
		 getline(file,head);

        while (file >> id >> name >> year >> course)
        {
            cout << id << "  " << name << "  " << year << "  " << course << endl;
        }

        file.close();
    }
};
