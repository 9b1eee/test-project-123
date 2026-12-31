#include<iostream>
#include<fstream>
using namespace std;

// pre declarations of classes
class join_dept;
class others;
class activity;
class item;
class balance;

class dept
{
public:
    int id, year, age, mark;
    string name, course;

    static int c;          // static variable
    static int balance;    // department balance

    void add_stud(int id, string name, int year, string course)
    {
        ofstream file("dept_members.txt", ios::app); // appending data is on using ios::app
        file << id << " " << name << " " << year << " " << course << endl;
        file.close();

        cout << "Welcome to ART AND ATTIRE\n";

        dept_members(); // display members
    }

    
    void dept_members()
    {
        cout << "Department Members\n";
        ifstream file("dept_members.txt");
        while(file >> id >> name >> year >> course)
        {
            cout << id << " " << name << " " << year << " " << course << endl;
        }
        file.close();
    }
};

// static variable initialization
int dept::c = 0;
int dept::balance = 0;

class join_dept : public dept
{
public:

    // checking eligibility
    int check_eligibility()
    {
        int drawing_score = 0, painting_score = 0;
        int dedication_score = 0, creative_score = 0;
        int mark = 0;
        string y;
        cout << "Enter ID: ";
        cin >> id;
        cout << "Enter Name: ";
        cin >> name;
        cout << "Enter Age: ";
        cin >> age;
        cout << "Enter Course: ";
        cin >> course;
        cout << "Enter Year: ";
        cin >> year;
        cout << "Are you skilled in drawing (y/n): ";
        cin >> y;
        if(y == "y") drawing_score = 30;

        cout << "Are you skilled in painting (y/n): ";
        cin >> y;
        if(y == "y") painting_score = 30;
        cout << "Are you skilled in model making (y/n): ";
        cin >> y;
        if(y == "y") dedication_score = 30;
        cout << "Rate your imaginative thinking (0-100): ";
        cin >> creative_score;
        cout << "Do you have any art awards (y/n): ";
        cin >> y;
        if(y == "yes")
            mark = 50 + drawing_score + painting_score + dedication_score + creative_score;
        else
            mark = drawing_score + painting_score + dedication_score + creative_score;
        if(mark > 150)
        {
            cout << "You are selected\n";
            add_stud(id, name, year, course);
        }
        else
        {
            cout << "You are not selected\n";
        }

        return 0;
    }
};

class activity
{
    string function_name;
    string act;

public:
	   //user will select a function name from the list provided
    void list_of_function()
    {
        cout << "----------Event List----------\n";
        cout << "gurupoonima\nchristmas\ndasara\nbirthday\nsportsmeet\n";
        cout << "Enter function name you want to contribute: ";
        cin >> function_name;
    }

    // user will select a ctivity frim the list provided
    void enter_activity()
    {
        cout << "----------Activity List----------\n";
        cout << "card\npainting\nmodelmaking\nmakeup\nsets\n";
        cout << "Enter activity name: ";
        cin >> act;
    }

    void display_function()
    {
        cout << "You selected event: " << function_name << endl;
    }
    void display_activity()
    {
        cout << "You selected activity: " << act << endl;
    }
};

class others : public dept
{
    int price, ppp;
    string item;
    int quantity;
    int reason_here;
    int amount;

public:
    others()
    {
        cout << "Enter your name: ";
        cin >> name;
        cout << "Enter your age: ";
        cin >> age;
        cout << "Enter your course: ";
        cin >> course;
        cout << "Enter year of study: ";
        cin >> year;
    }

    // asking reason for coming to dept
    void reason()
    {
        cout << "Why are you here?\n";
        cout << "1. Help\n2. Fine\n3. Item access\n";

        cin >> reason_here;

        if(reason_here == 1)
            help();
        else if(reason_here == 2)
            fine();
        else if(reason_here == 3)
            item_access();
        else
            cout << "Invalid choice\n";
    }

    void fine()
    {
        cout << "Enter fine amount: ";
        cin >> amount;
        cout << "Fine of " << amount << " paid successfully\n";
        balance += amount; 
    }

    void item_access()
    {
        cout << "Enter item required: ";
        cin >> item;
        cout << "Enter quantity: ";
        cin >> quantity;
        cout << "Enter price per piece: ";
        cin >> ppp;
        cout << "Pay amount " << ppp * quantity << " and issue item\n";
    }
    void help()
    {
        activity a1;
        a1.list_of_function();
        a1.enter_activity();
        a1.display_function();
        a1.display_activity();
    }
};

/*class balance : public item, public dept
{
};*/

int main()
{
    char x;
    cout << "Why are you here?\n";
    cout << "For joining (j) or others (o): ";
    cin >> x;
    // if user select j
    if(x == 'j')
    {
        join_dept s1;
        s1.check_eligibility();
    }
    //if user selects o
    else if(x == 'o')
    {
        others *othr = new others();
        othr->reason(); 
    }
    return 0;
}
