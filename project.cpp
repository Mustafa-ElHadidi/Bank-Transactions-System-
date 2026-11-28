#include<iostream>
#include<vector>
#include<string>
#include<fstream>
#include<iomanip>
using namespace std;

const string file="Clients.txt";


int Choose_Operation(){

    cout<<"\nForm Main Menue Enter the number of Operation [1,6]\n";
    int num;
    cin>>num;
    return num;
}

string Get_Account_Client(){

    string accountnumber;
    cout<<"\nPlease Enter Account_Number\n";
    cin>>accountnumber;
    cin.ignore();

    return accountnumber;
}



struct stclient{

    string account_number;
    string pincode;
    string name;
    string phone;
    double account_balance;
 bool MarkForDelete = false;
 bool markforUpdate=false;

};



stclient Add_New_client(){

      stclient Client;


    cout<<"\n Enter Pincode\n";
    getline(cin>>ws ,Client.pincode);

    cout<<"\n Enter Name?\n";
    getline(cin,Client.name);

    cout<<"\nEnter Phone\n";
    getline(cin,Client.phone);

    cout<<"\nEnter Account_Balance\n";
    cin>>Client.account_balance;

    return Client;
}



vector<string> SplitString(string S, string delim){

    vector<string> Vstring;
    size_t pos=0;
    string sword;

    while( (pos=S.find(delim)) !=string::npos  ){

        sword=S.substr(0,pos);
        if(sword!=""){

            Vstring.push_back(sword);
        }

        S.erase( 0, pos+delim.length() );
    }

    if(S!=""){
        Vstring.push_back(S);
    }

    return Vstring;

}




stclient ConvertLinetoRecord(string Line, string Seperator = "#//#")
{
    stclient Client;
    vector<string> vClientData;
    vClientData = SplitString(Line, Seperator);

    Client.account_number = vClientData[0];
    Client.pincode = vClientData[1];
    Client.name = vClientData[2];
    Client.phone = vClientData[3];
    Client.account_balance = stod(vClientData[4]); 

    return Client;
}



string ConvertRecordToLine(stclient Client, string Seperator = "#//#")
{
    string stClientRecord = "";
    stClientRecord += Client.account_number + Seperator;
    stClientRecord += Client.pincode + Seperator;
    stClientRecord += Client.name + Seperator;
    stClientRecord += Client.phone + Seperator;
    stClientRecord += (Client.account_balance);

    return stClientRecord;
}



vector<stclient> Save_To_Vector(string filename){

    vector<stclient> Vclients;
    fstream Myfile;

    Myfile.open(filename, ios::in);

    if (Myfile.is_open() ){
        string line;
        stclient client;

        while(getline(Myfile, line)){

            client=ConvertLinetoRecord(line);
            Vclients.push_back(client);
        }
        Myfile.close();
    }

    return Vclients;
}


void Save_To_file(vector<stclient> Vclients, string filename){

    fstream Myfile;
    Myfile.open(filename, ios::out);

    if(Myfile.is_open()){

        for(stclient &Client: Vclients){

        string line=ConvertRecordToLine(Client);

        //Record, Delete, Update
        
        if(line!=""&& !Client.MarkForDelete){

            Myfile<<line<<endl;

    }

}
Myfile.close();

}
}

void print_Card(stclient client){
    cout<<"\nthe Data of Client is: \n";

    cout<<"AccountNumber: "<<client.account_number<<endl;

    cout<<"PinCode: "<<client.pincode<<endl;

    cout<<"Name: "<<client.name<<endl;

    cout<<"Phone: "<<client.phone<<endl;

    cout<<"Balance: "<<client.account_balance<<endl;
}

// function of show Cliens_List
void PrintClientRecord(stclient Client)
{
    cout << "| " << setw(15) << left << Client.account_number;
    cout << "| " << setw(10) << left << Client.pincode;
    cout << "| " << setw(40) << left << Client.name;
    cout << "| " << setw(12) << left << Client.phone;
    cout << "| " << setw(12) << left << Client.account_balance;
}





// the second step and the end to show all clients......
void Print_All_Clients(vector <stclient> VInfo) {

    cout << "\n\t\t\t\t\tClient List (" << VInfo.size() << ")Client(s).";

    cout << "\n_______________________________________________________";
    cout << "_________________________________________\n" << endl;
    cout << "| " << left << setw(15) << "Accout Number";
    cout << "| " << left << setw(10) << "Pin Code";
    cout << "| " << left << setw(40) << "Client Name";
    cout << "| " << left << setw(12) << "Phone";
    cout << "| " << left << setw(12) << "Balance";
    cout <<
        "\n_______________________________________________________";
    cout << "_________________________________________\n" << endl;

    for (stclient Client : VInfo)
    {
        PrintClientRecord(Client);
        cout << endl;
    }

    cout << "\n_______________________________________________________";
    cout << "_________________________________________\n" << endl;

}



bool Mark_For_Add(vector<stclient> &Vclients, string accountnumber){

    

    for(stclient &C: Vclients ){

        if(C.account_number==accountnumber){
             cout<<"The Account_Number is already exsists! "<<endl;
        return false;
        }
    }

    cout<<"\nComplete the Following Procedures\n";
    return true;
}



// Add Clients
void Add_Clients_to_file(vector<stclient> &Vclients, string filename,string accountnumber){

    if( Mark_For_Add(Vclients,accountnumber) ){

        stclient New_Client=Add_New_client();
        New_Client.account_number=accountnumber;
        Vclients.push_back(New_Client);
           Save_To_file(Vclients, filename);

    }

}


bool Find_By_Acount_Number(string accountnumber , vector <stclient> &Vclients, stclient  &client){

    for(stclient &C: Vclients){
    
        if(C.account_number==accountnumber){
            client=C;
            return true;

        }
    }

    return false;
}


bool Mark_For_Delete(string accountnumber , vector <stclient> &Vclients){

        for (stclient& C : Vclients)
    {
        if (C.account_number == accountnumber)
        {
            C.MarkForDelete = true;
            return true;
        }
    }
    return false;
}


void Delete_Account(string accountnumber, vector<stclient> &Vclient){

    stclient Client;
    char Answer='n';

    if(Find_By_Acount_Number(accountnumber, Vclient, Client)){

        print_Card(Client);

        cout<<"\n Are you sure You Want to delete this Account? [Y,N]\n";
        cin>>Answer;

        if(Answer=='Y'|| Answer=='y'){

            if(Mark_For_Delete(accountnumber, Vclient)){

                Save_To_file(Vclient, file);
               Vclient= Save_To_Vector(file);
                cout<<"\nAccount Deleted Successfuly!\n";
            }
        }

    }
}


void Search_Acount(vector<stclient> &Vclients, string accountnumber){


    stclient Client;
    if(Find_By_Acount_Number(accountnumber, Vclients, Client)){

        cout<<"\nClient with this acount_Number: "<<Client.account_number<<" (is founded)! \n";

        print_Card(Client);
        return;

    }

      cout<<"Client with this account number: "<<accountnumber<<" (Not founded!)";
}


bool Mark_For_Update(string accountnumber , vector <stclient> &Vclients){

    for (stclient &C : Vclients) {
        if (C.account_number == accountnumber) {
            cout << "\n--- Enter New Details ---\n";
            cout << "Enter New Pincode: ";
           getline( cin>> ws, C.pincode);
            
            cout << "Enter New Name: ";
            getline(cin , C.name);
            
            cout << "Enter New Phone: ";
            getline(cin , C.phone);
            
            cout << "Enter New Balance: ";
            cin >> C.account_balance;
            
            return true;
        }
    }
    return false;

}


void Update_Client(string accountnumber, vector<stclient> &Vclient){

    stclient Client;
    char Answer = 'n';

    if (Find_By_Acount_Number(accountnumber, Vclient, Client)) {
        
        print_Card(Client);
        cout << "\nAre you sure You Want to Update this Account? [Y,N]: ";
        cin >> Answer;

        if (Answer == 'Y' || Answer == 'y') {
            
       
            if (Mark_For_Update(accountnumber, Vclient)) {
                
           
                Save_To_file(Vclient, file);
                cout << "\nAccount Updated Successfully!\n";
            }
        
        }
    
    } 
    
    else {
        cout << "\nClient with Account Number (" << accountnumber << ") is Not Found!\n";
    
    }

}


void Show_Transsction(){
    
    cout<<"\n===========================================================================================================\n";
    cout<<"                                             Transaction Menue Screen                                        \n";
    cout<<"\n===========================================================================================================\n";
    cout<<"                                           [1] Deposit.                                                     \n";
    cout<<"                                           [2] WithDraw.                                                    \n";
    cout<<"                                           [3] Total Balances.                                              \n";
    cout<<"                                           [4] Main Menue.                                                  \n";

}

void Back_to_Transaction(){
    cout<<"\nPlease press any Key to back to the Transction_Menue\n";
    system("pause");
    Show_Transsction();
}



bool Mark_And_Execute_Deposit(string accountnumber, vector<stclient> &Vclients, double deposit) {
    
    for (stclient &C : Vclients) {
        if (C.account_number == accountnumber) {
            C.account_balance += deposit; 
            return true;
        }
    }
    return false;
}



void Deposite(string accountnumber, vector <stclient> &Vclients){

    stclient Client;
    double deposit = 0;
    char answer = 'n';

    if(Find_By_Acount_Number(accountnumber, Vclients, Client)){

        print_Card(Client);

        cout << "\nEnter Deposit Amount: ";
        cin >> deposit;

        cout << "Are you Sure you want to Add Deposit to this Account? [Y,N]: ";
        cin >> answer;

        if(tolower(answer) == 'y'){
            if(Mark_And_Execute_Deposit(accountnumber, Vclients, deposit)){
                cout << "\nDeposit Added to your Account Successfully!\n";
                Save_To_file(Vclients, file);
            }
        }

        else{
            cout << "\nOperation Cancelled. No Problem!\n";
        }

    }

    else{
        cout << "\nClient With this Account Number Not Found! \n";
    }

    Back_to_Transaction();
}



bool Mark_And_Execute_WithDraw(string accountnumber, vector<stclient> &Vclients, double withdraw) {

    for (stclient &C : Vclients) {
        
        if (C.account_number == accountnumber) {
            
            if (withdraw <= C.account_balance) {

                C.account_balance -= withdraw; 
                return true; 
            }

            else {
                cout << "\nYou cannot Complete Withdrawing. Amount exceeds your balance!\n";
                cout << "Your Current Balance is: " << C.account_balance << endl;
                return false; 
            }
        }
    }

    cout << "\nClient With this Account Number Not Found!\n";
    return false;
}


void WithDraw(string accountnumber, vector <stclient> &Vclients){

    stclient Client;
    double withdraw = 0;
    char answer = 'n';

    if(Find_By_Acount_Number(accountnumber, Vclients, Client)){

        print_Card(Client);

        cout << "\nEnter withdraw Amount: ";
        cin >> withdraw;

        cout << "Are you Sure you want to withdraw from this Account? [Y,N]: ";
        cin >> answer;

        if(tolower(answer) == 'y'){

            if(Mark_And_Execute_WithDraw(accountnumber, Vclients, withdraw)){
                cout << "\nAmount withdrawn Successfully!\n";
                Save_To_file(Vclients, file);
            }

        }

        else{
            cout << "\nOperation Cancelled. No Problem!\n";
        }


    }
    else{
        cout << "\nClient With this Account Number Not Found! \n";
    }


    Back_to_Transaction();
}


void Print_Total_Balances(vector<stclient> VClient){

    system("cls");
        double totalBalance=0;
      cout << "\n\t\t\t\t\tClient List (" << VClient.size() << ")Client(s).";

    cout << "\n_______________________________________________________";
    cout << "_________________________________________\n" << endl;
    cout << "| " << left << setw(15) << "Accout Number";
    cout << "| " << left << setw(40) << "Client Name";
    cout << "| " << left << setw(12) << "Balance"<<endl;

    for(stclient &Client: VClient){


        cout << "| " << setw(15) << left << Client.account_number;
        cout << "| " << setw(40) << left << Client.name;
        cout << "| " << setw(12) << left << Client.account_balance<<endl;
        totalBalance+=Client.account_balance;
    }
    cout << "_______________________________________________________"<<endl;
    cout << "_________________________________________\n" << endl;
    
    cout << "\t\t\t\t\tTotal Balances = " << totalBalance << endl;

        Back_to_Transaction();


}

int Choose_Operation_Transaction(){

    cout<<"\nForm Main Menue Enter the number of Operation [1,4]\n";
    int num;
    cin>>num;
    return num;
}

void Back_To_Menue(){
    cout<<"\nPlease press any Key to back to the Main_Menue\n";
    system("pause");
   
}



void All_Transaction( vector<stclient> &Vclients){

    system("cls");
    Show_Transsction();
    int choice=Choose_Operation_Transaction();
    
    if(choice>0 && choice<5){

        switch (choice)
        {
        case 1:
            Deposite(Get_Account_Client(), Vclients);
        break;


        case 2:
        WithDraw(Get_Account_Client(), Vclients);

        break;

        case 3:
        Print_Total_Balances(Vclients);

        break;

        
        default:
        Back_To_Menue();
        break;
        }
    }

    else{
        cout<<"Choice: "<<choice<<" is not an operator \n";
    }

}




void Show_Menue(){

    system("cls");
    cout << "===========================================\n";
    cout << "\t\tMain Menue Screen\n";
    cout << "===========================================\n";
    cout << "\t[1] Show Client List.\n";
    cout << "\t[2] Add New Client.\n";
    cout << "\t[3] Delete Client.\n";
    cout << "\t[4] Update Client Info.\n";
    cout << "\t[5] Find Client.\n";
    cout<< " \t[6] Transction.\n";
    cout << "\t[7] Exit.\n";
    cout << "===========================================\n";
}



void Start(){

   int choice;
       vector<stclient> Vclients=Save_To_Vector(file);
       string accountnumber="";
    do {

        Show_Menue();
       choice=Choose_Operation();
        
    switch(choice){

        case 1:
        Print_All_Clients(Vclients);
        Back_To_Menue();
        break;

        case 2:
        accountnumber=Get_Account_Client();
        Add_Clients_to_file(Vclients, file,accountnumber);
        Back_To_Menue();
        break;

        case 3:
         accountnumber=Get_Account_Client();
        Delete_Account(accountnumber, Vclients);
        Back_To_Menue();
        break;

        case 4:
        accountnumber=Get_Account_Client();
        Update_Client(accountnumber, Vclients);
        Back_To_Menue();
        break;

        case 5:
         accountnumber=Get_Account_Client();
        Search_Acount(Vclients, accountnumber);
        Back_To_Menue();
        break;

        case 6:
        All_Transaction(Vclients);
        break;

        case 7:
                system("cls");
    cout<<"\n\n_______________________________The Progaram Ended (Thank you!)_______________________________\n\n";

    }
  
}while(choice!=7);

}


int main(){

    Start();
    return 0;
}