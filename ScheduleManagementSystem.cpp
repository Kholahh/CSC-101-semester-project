#include<iostream>
#include<string>
#include<fstream>
using namespace std;

string logFun(int user);
string stuFun();
string adminFun();
string pass();
void showLocations();
void stuReqIn();
void stuReq();
void stuSugIn();
void stuSug();
void showSchedule(int day);
void updSchedule(int row,int col,int selection,int day);
bool checkCredentials(const string username, const string password);

struct reqpanel{
	string name;
	string aridno;
	string detail;
};

reqpanel req;
reqpanel sug;

	string mondayschedule[4][5] ={{"2:00 - 3:00 pm" , "Math" , "MTH-301" , "CL-101" , "Shahid Mehmood"},
								  {"3:00 - 4:00 pm" , "ICT " , "CSC-100" , "LT-102" , "Dr.M habib"},
							  	  {"4:00 - 5:00 pm" , "PF  " , "CSC-101" , "LT-102" , "H.Haseeb"},
								  {"5:00 - 6:00 pm" , "PF  " , "CSC-101" , "LT-102" , "H.Haseeb"}};

	string tuesdayschedule[4][5] ={{"2:00 - 3:00 pm" , "Quran   " , "MTH-301" , "HRD-lab" , "Mr.Adil Shah"},
								   {"3:00 - 4:00 pm" , "Discrete" , "CSC-110" , "LT-102 " , "Dr.Farhat Abbas"},
								   {"4:00 - 5:00 pm" , "Discrete" , "CSC-110" , "LT-102 " , "Dr.Farhat Abbas"},
								   {"5:00 - 6:00 pm" , "Discrete" , "CSC-110" , "LT-102 " , "Dr.Farhat Abbas"}};
								  
	string wednesdayschedule[4][5] ={{"2:00 - 3:00 pm" , "English" , "ENG-102" , "CL-101 " , "Ms.Maliha"},
								     {"3:00 - 4:00 pm" , "English" , "ENG-102" , "CL-101 " , "Ms.Maliha"},
								     {"4:00 - 5:00 pm" , "Maths  " , "MTH-301" , "CL-101 " , "Shahid Mehmood"},
								     {"5:00 - 6:00 pm" , "Maths  " , "MTH-301" , "CL-101 " , "Shahid Mehmood"}};
								  
	string thursdayschedule[5][5] ={{"2:00 - 3:00 pm" , "English" , "ENG-102" , "CL-101 " , "Ms.Maliha"},
								    {"3:00 - 4:00 pm" , "ICT    " , "CSC-100" , "CL-101 " , "Dr.M habib"},
								    {"4:00 - 5:00 pm" , "ICT    " , "CSC-100" , "lab-201" , "Dr.M habib"},
								    {"5:00 - 6:00 pm" , "PF     " , "CSC-101" , "lab-203" , "H.Haseeb"},
								    {"6:00 - 7:00 pm" , "PF     " , "CSC-101" , "lab-201" , "H.Haseeb"}};
								   
	string fridayschedule[4][5] ={{"2:00 - 3:00 pm" , "ICT    " , "CSC-100" , "CL-202 " , "Dr.M habib"},
								  {"3:00 - 4:00 pm" , "ICT    " , "CSC-100" , "lab-102" , "Dr.M habib"},
						          {"4:00 - 5:00 pm" , "PF     " , "CSC-101" , "lab-201" , "H.Haseeb"},
								  {"5:00 - 6:00 pm" , "PF     " , "CSC-101" , "lab-201" , "H.Haseeb"}};

int main(){
	cout<<"\n----------\tTimetable Managment System\t----------"<<endl;
    int userChoice;
    cout<<"Enter Your Choice ";
    cout<<"\nSelect how you want to login\nLogin as: \n1:Student \n2:Admin \n3:Exit Program \n------"<<endl;
    cin>>userChoice;
    cout<<logFun(userChoice);
    return 0;
}

string logFun(int user){ 

	if(user==1){
        cout<<"Entered the Student Panel"<<endl;
        cout<<stuFun();
	}
	if(user==2){
        cout<<"Entered the Admin Panel"<<endl;
        cout<<pass();
	}
	if(user==3){
		cout<<"Exitting Program!";
		exit(0);
    }
	return "Invalid Choice!";

}

string pass() {

    string username, password;
    int attempts = 3;

    while (attempts > 0) {
        cout << "Enter username: ";
        cin >> username;
        cout << "Enter password: ";
        cin >> password;
        if (checkCredentials(username, password)) {
            cout << "Logged in successfully!\n";
            cout << adminFun();
            return "Admin Panel";
        } else {
            cout << "Incorrect username or password. Try again.\n";
            attempts--;
            cout << "You have " << attempts << " attempts left.\n";
        }
    }
    cout << "You are logged out of the system\n";
    exit(0);
}

string stuFun(){

    int op,day;
    cout << "\n\t----- STUDENT PANEL -----\t \nChoose Options: \n1. Open Timetable \n2. Make Request \n3. Complain/Suggest \n4. View Locations\n5. Exit Student Panel \n------" << endl;
    cin >> op;

    switch(op) {
        case 1:
            cout << "\nSelect day: \n1: Monday \n2: Tuesday \n3: Wednesday \n4: Thursday \n5: Friday" << endl;
            cin >> day;
            showSchedule(day);
        break; 
        case 2:
			stuReqIn();
            break;
        case 3:
			stuSugIn();
            break;
        case 4:
            showLocations();
            break;
        case 5:
            cout << "Student panel exitted!" << endl;
            cout<<main(); 
            break;
        default:
            cout<<"Invalid choice!"<<endl;
            cout<<stuFun(); 
    }
    cout<<stuFun();
    return "Student Panel";
}

string adminFun(){

    int op,day;
	cout<<"\n\t----- ADMIN PANEL -----\t \nSelect operation\n1) Open Timetable\n2) Edit Timetable\n3) View Requests\n4) View Complains/suggestions\n5) View Locations\n6) Exit Admin Panel \n------"<<endl;
	cin>>op;

		switch(op){
			case 1:
				 cout << "\nSelect day: \n1: Monday \n2: Tuesday \n3: Wednesday \n4: Thursday \n5: Friday" << endl;
            	 cin >> day;
            	 showSchedule(day);
			break;
			case 2:
				int row,col,selection;
				cout << "\nSelect day: \n1: Monday \n2: Tuesday \n3: Wednesday \n4: Thursday \n5: Friday" << endl;
				cin>>day;
				showSchedule(day);
				if(day>=1&&day<=5){	
					cout<<"Enter class number: ";
					cin>>row;
					updSchedule(row,col,selection,day);
				}else
					cout<<"Chose Valid Day!";	
			break;
			case 3:	
				stuReq();
				break;
			case 4:
				stuSug();
				break;
            case 5:
                showLocations();
                break;		
			case 6:
				cout<<"Admin Panel Exitted!"<<endl;
				cout<<main();
				break;	
			default:
				cout<<"Invalid choice!\n";
			    cout<<adminFun();	
		}
        cout<<adminFun();
        return "Invalid";
}

void stuReq(){

			cout<<"REQUEST DETAILS"<<endl;
			cout<<"Name: ";
			cout<<req.name<<endl;
			cout<<"Arid no: ";
			cout<<req.aridno;
			cout<<endl;
			cout<<"Request: ";
			cout<<req.detail<<endl;
			cout<<endl;
}

void stuReqIn(){

		    cout<<"Make a request option chosen!"<<endl;
            cout<<"Enter your name: ";
            cin.ignore();
			getline(cin,req.name);
			cout<<endl;
			cout<<"Enter your aridno: ";
			cin>>req.aridno;
			cout<<endl;
			cout<<"Type your request: ";
			cin.ignore();
			getline(cin,req.detail);
			cout<<endl<<"Request Added!"<<endl;
}

void stuSugIn(){

			cout << "Complain/Suggest option chosen!" << endl;
           	cout<<"Enter your name: ";
            cin.ignore();
			getline(cin,sug.name);
			cout<<endl;
			cout<<"Enter your aridno: ";
			cin>>sug.aridno;
			cout<<endl;
			cout<<"Type your Complain/Suggestion: ";
			cin.ignore();
			getline(cin,sug.detail);
			cout<<endl<<"Suggestion/Complain Added ! "<<endl;
}

void stuSug(){

			cout<<"Complain/Suggestion DETAILS"<<endl;
			cout<<"Name: ";
			cout<<sug.name<<endl;
			cout<<"Arid no: ";
			cout<<sug.aridno;
			cout<<endl;
			cout<<"Request: ";
			cout<<sug.detail<<endl;
			cout<<endl;
}

void showSchedule(int day){

			if (day >= 1 && day <= 5) {
         		cout << "\n" << (day == 1 ? "Monday" : day == 2 ? "Tuesday" : day == 3 ? "Wednesday" : day == 4 ? "Thursday" : "Friday") << " schedule" << endl;
			
			for(int i=0;i<4;i++){
				cout<<i+1<<" )\t";
					
					for(int j=0;j<5;j++){	
						if(day==1)
							cout<<mondayschedule[i][j]<<"\t";
						else if(day==2)
							cout<<tuesdayschedule[i][j]<<"\t";
						else if(day==3)
							cout<<wednesdayschedule[i][j]<<"\t";
						else if(day==4)
							cout<<thursdayschedule[i][j]<<"\t";
						else if(day==5)
							cout<<fridayschedule[i][j]<<"\t";
						}
						cout<<endl;}
					}			
}

void updSchedule(int row,int col,int selection,int day){

			if(row>=1 && row<=5) {
				cout<<"\nWhat do you want to change? \n1:Room \n2:Time\n";
				cin>>selection;

				if(selection == 1)
					col = 3;		
				if(selection == 2)
					col = 0;

				cout<<"Make new entry!\n";
				cin.ignore();
				string updatedTable;
				getline(cin, updatedTable);

				if(day==1)mondayschedule[row-1][col] = updatedTable;
				else if(day==2)tuesdayschedule[row-1][col] = updatedTable;
				else if(day==3)wednesdayschedule[row-1][col] = updatedTable;
				else if(day==4)thursdayschedule[row-1][col] = updatedTable;			
				else if(day==5)fridayschedule[row-1][col] = updatedTable;	
			} else {
				cout<<"Please select a valid class no! \n";
			}
}

bool checkCredentials(const string username, const string password) {
    ifstream userFile("admin_credentials.txt");
    string fileUsername, filePassword;
    if (!userFile) {
        cout << "Error opening credentials file!" << endl;
        return false;
    }
    userFile >> fileUsername >> filePassword;
    if (fileUsername == username && filePassword == password) {
        return true;
    }
    return false;
}

void showLocations(){
    int type;
    cout<<"what are you looking for? \n1:Classroom \n2:Lecture Theatre \n3:Lab \n4:Others \n";
    cin>>type;

    if(type==1){
        string lines[7];

        ifstream file("classrooms.txt");
        if (!file.is_open()) {
            cerr << "Unable to open file";
        }

        for(int i = 0; i < 7; i++) {
            getline(file, lines[i]);
        }
            file.close();

        int userInput;
        cout << "\nSelect the classroom you are looking for (1-7): \n1: CL-101 \n2: CL-102 \n3: CL-103 \n4: CL-201  \n5: CL-202 \n6: CL-203 \n7: CL-204 \n";
        cin >> userInput;

            if (userInput < 1 || userInput > 7) {
              cout << "Invalid input. Please enter a number between 1 and 7.\n" <<endl;
            }

        cout <<endl<< lines[userInput - 1] <<endl;
    }

    if(type==2){
        string lines[4];

        ifstream file("lecturetheatres.txt");
            if (!file.is_open()) {
                cerr << "Unable to open file";
            }
            for(int i = 0; i < 4; i++) {
                getline(file, lines[i]);
            }
        file.close();

        int userInput;
        cout << "\nSelect the lecture theatre you are looking for (1-4): \n1: LT-101 \n2: LT-103 \n3: LT-201 \n4:       LT-202 \n\n";
        cin >> userInput;

            if (userInput < 1 || userInput > 4) {
                cout << "Invalid input. Please enter a number between 1 and 7.\n" <<endl;
            }

        cout <<endl<< lines[userInput - 1] <<endl;
    }

    if(type==3){
        string lines[10];

        ifstream file("labs.txt");
            if (!file.is_open()) {
                cerr << "Unable to open file";
            }
            for(int i = 0; i < 10; i++) {
                getline(file, lines[i]);
            }
        file.close();

        int userInput;
        cout << "\nSelect the lab you are looking for (1-10): \n1: lab-101 \n2: lab-102 \n3: lab-103 \n4: lab-201 \n5: lab-202 \n6: lab-203 \n7: lab-204 \n8: lab-205 \n9: lab-206 \n10: HRD lab-206 \n\n";
        cin >> userInput;

            if (userInput < 1 || userInput > 10) {
                cout << "Invalid input. Please enter a number between 1 and 7.\n" <<endl;
            }

        cout <<endl<< lines[userInput - 1] <<endl;
    }

    if(type==4){
        string lines[6];

        ifstream file("others.txt");
            if (!file.is_open()) {
                cerr << "Unable to open file";
            }
            for(int i = 0; i < 6; i++) {
                getline(file, lines[i]);
            }
        file.close();

        int userInput;
        cout << "\nSelect what you are looking for (1-4): \n1: student office \n2: visiting faculty office \n3: Photocopy shop  \n4: IT Masjid \n5: Director Office \n6: IT Library \n\n";
        cin >> userInput;

            if (userInput < 1 || userInput > 6) {
                cout << "Invalid input. Please enter a number between 1 and 7.\n" <<endl;
            }

        cout <<endl<< lines[userInput - 1] <<endl;
    }
    
}