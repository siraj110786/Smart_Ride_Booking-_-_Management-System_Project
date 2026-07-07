#include<iostream>
#include<fstream>
#include<string>
#include<conio.h>
using namespace std;
class  SmartRideSystem;
// ---------------------------------------------
//              CONSTANTS
// ---------------------------------------------
#define MAX_USERS 50
#define MAX_DRIVERS 20
#define MAX_HISTORY 30
#define USERS_FILE "users.dat"
#define DRIVERS_FILE "drivers.dat"
#define RIDES_FILE "rides.dat"

// ---------------------------------------------
//                  ENUMS
// ---------------------------------------------
enum RideStatus{ PENDING, ACCEPTED, COMPLETED, CANCELLED };
enum VehicleType{ BIKE, CAR, RICKSHAW };

// ---------------------------------------------
//               UI HELPERS
// ---------------------------------------------
void clearScreen(){
    cout<<"\033[2J\033[H";
}

void waitKey(){
    cout<<"\n  Press ENTER to continue...";
    cin.ignore();
    cin.get();
}

void printLine(char c='-', int len=52){
    cout<<"  ";
    for(int i=0; i<len; i++) 
	cout<<c;
    cout<<endl;
}

void printHeader(string title){
    clearScreen();
    printLine('=');
    cout<<"  |";
    int pad=(50-(int)title.length())/2;
    for(int i=0; i < pad; i++) 
	 cout<<" ";
	 
     cout<<title;
    for(int i=0; i<50-pad-(int)title.length(); i++) 
	 cout<<" ";
	 
    cout<<"|\n";
    printLine('=');
    cout<<endl;
}

void printLogo(){
    clearScreen();
    cout<<"\n\n";
    printLine('=');

    cout<<"  |                                                   |\n";
    cout<<"  |     SSSSS   M     M    AAAAA   RRRRR   TTTTTTT    |\n";
    cout<<"  |    SS       MM   MM   AA   AA  RR   RR    T       |\n";
    cout<<"  |     SSSSS   M M M M   AAAAAAA  RRRRRR     T       |\n";
    cout<<"  |         SS  M  M  M   AA   AA  RR  RR     T       |\n";
    cout<<"  |    SSSSSS   M     M   AA   AA  RR   RR    T       |\n";
    cout<<"  |                                                   |\n";
    cout<<"  |    RRRRR    IIIII   DDDDD    EEEEE                |\n";
    cout<<"  |    RR  RR     I     DD  DD   EE                   |\n";
    cout<<"  |    RRRRR      I     DD   DD  EEEE                 |\n";
    cout<<"  |    RR  RR     I     DD  DD   EE                   |\n";
    cout<<"  |    RR   RR  IIIII   DDDDD    EEEEE                |\n";
    cout<<"  |                                                   |\n";
    cout<<"  |         B O O K I N G   &   M A N A G E M E N T   |\n";
    cout<<"  |                                                   |\n";
    cout<<"  |                     S Y S T E M                   |\n";
    cout<<"  |                                                   |\n";
    cout<<"  |          Your City  •  Your Ride  •  Your Choice  |\n";
    cout<<"  |                                                   |\n";

    printLine('=');
    cout<<"\n";
    cout<<"         Version 2.0  |  Powered by SmartRide Technologies\n\n";
}

string vehicleStr(VehicleType v){
    if(v==BIKE) return "Bike";
    if(v==CAR) return "Car";
    if(v==RICKSHAW) return "Rickshaw";
    return "Unknown";
}

// ---------------------------------------------
//  SECURITY  Password Hashing
// ---------------------------------------------
class Security{
	public:
    static long long hashPassword(string pass){
        long long h=5381;
        for(int i=0; i<(int)pass.length(); i++)
            h=((h<<5)+h)+(int)pass[i];
        return h;
    }

    static bool validateName(string name){
        if(name.length()<2 || name.length()>50) 
		 return false;
        for(int i=0; i<(int)name.length(); i++){
            char c=name[i];
            if(!((c>='A' && c<='Z') ||(c>='a' && c<='z') || c==' '))
                return false;
        }
        return true;
    }

    static bool validateEmail(string email){
    string allowedDomains[5]={"@gmail.com","@pucit.edu.pk","@lums.edu.pk",
	"@pwr.nu.edu.pk","uop@gmail.com"};

    int atPos=-1;
    bool hasLetter=false;

    for(int i=0; i<(int)email.length(); i++){
        if(email[i]==' ')
            return false;

        if(email[i]=='@'){
            atPos=i;
            break;
        }

        if((email[i]>='A' && email[i]<='Z') ||
            (email[i]>='a' && email[i]<='z')){
            hasLetter=true;
        }
    }

    if(atPos<1 || !hasLetter)
        return false;

    if(atPos>30)
        return false;

    int len=email.length();

    for(int i=0; i<5; i++){
        string dom=allowedDomains[i];

        if(len>=(int)dom.length()){
            bool match=true;
            int start=len-dom.length();
            for(int j=0; j<(int)dom.length(); j++){
                if(email[start+j]!=dom[j]){
                    match=false;
                    break;
                }
            }

            if(match)
                return true;
        }
    }

    return false;
}
    
    static bool validateCity(string city){
    for(int i=0; i<(int)city.length(); i++){
        if(city[i]==' ')
            continue;

        if(!((city[i]>='A' && city[i]<='Z') ||
              (city[i]>='a' && city[i]<='z')))
            return false;
    }
    return true;
}
    
    static bool validatePhone(string phone){
    if(phone.length()!=13)
        return false;

    if(phone[0]!='+' || phone[1]!='9' || phone[2]!='2')
        return false;
    if(phone[3]!='3')
        return false;

    for(int i=3; i<13; i++){
        if(phone[i]<'0' || phone[i]>'9')
            return false;
    }

    return true;
}
};

// ---------------------------------------------
//              RIDE
// ---------------------------------------------
class Ride{
public:
    int rideId;
    int userId;
    int driverId;
    string pickup;
    string dropoff;
    double distance;
    double userOffer;
    double finalFare;
    RideStatus status;
    VehicleType vehicle;
    string date;

    Ride(){
        rideId=driverId=userId=0;
        distance=userOffer=finalFare=0;
        status=PENDING;
        vehicle=CAR;
    }

    void saveToFile(){
        ofstream f(RIDES_FILE, ios::app);
        
        f<<rideId<<" " <<userId<<" " <<driverId<<" "
          <<pickup<<" " <<dropoff<<" " <<distance<<" "
          <<userOffer<<" " <<finalFare<<" " <<(int)status
          <<" " <<(int)vehicle<<" " <<date<<"\n";
        f.close();
    }

    void display(){
        printLine();
        cout<<"  Ride ID   : #" <<rideId<<"\n";
        cout<<"  From      : " <<pickup<<"\n";
        cout<<"  To        : " <<dropoff<<"\n";
        cout<<"  Distance  : " <<distance<<" km\n";
        cout<<"  Vehicle   : " <<vehicleStr(vehicle)<<"\n";
        cout<<"  Your Offer: Rs. " <<userOffer<<"\n";
        cout<<"  Final Fare: Rs. " <<finalFare<<"\n";
        cout<<"  Date      : " <<date<<"\n";
        string s =(status==COMPLETED) ? "Completed" :
                   (status==CANCELLED) ? "Cancelled" : "Active";
        cout<<"  Status    : " <<s<<"\n";
        printLine();
    }
};

// ---------------------------------------------
//  PERSON  (Base Class - Inheritance)
// ---------------------------------------------
class Person{
protected:
    string name;
    string phone;
    string city;
    long long passwordHash;
	
	public:
    Person():passwordHash(0){}

    string getName(){ return name; }
    string getPhone(){ return phone; }
    string getCity(){ return city; }

    virtual void showProfile()=0;

    virtual ~Person() {}
};

// ---------------------------------------------
//         USER  (Derived from Person)
// ---------------------------------------------
class User:public Person{
    int userId;
    string email;
    int rideHistory[MAX_HISTORY];
    int historyCount;
    double totalSpent;
    bool isLoggedIn;
	
    public:
    User(){
        userId=0;
        Person::passwordHash=0;
        historyCount=0;
        totalSpent=0;
        isLoggedIn=false;
    }

	 int getId(){ 
	 return userId; }
       string getEmail(){ 
	 return email; }
       bool loggedIn(){ 
	 return isLoggedIn; }
       double getSpent(){ 
	 return totalSpent; }

    bool registerUser(User users[], int count){
        printHeader("CREATE YOUR ACCOUNT");

        cout<<"  Full Name    : ";
        cin>>ws; 
		getline(cin, name);
        if(!Security::validateName(name)){
            cout<<"\n  [!] Invalid name. Use letters only.\n";
            waitKey(); return false;
        }

        cout<<"  Email        : ";
        cin>>email;
        if(!Security::validateEmail(email)){
            cout<<"\n  [!] Invalid email format.\n";
            waitKey(); 
			return false;
        }
        for(int i=0; i<count; i++){
            if(users[i].getEmail()==email){
                cout<<"\n  [!] Email already registered.\n";
                waitKey(); 
				return false;
            }
        }

        cout<<"  Phone (+92..): ";
        cin>>phone;
        if(!Security::validatePhone(phone)){
            cout<<"\n  [!] Invalid phone number.\n";
            waitKey(); 
			return false;
        }

        cout<<"  City         : ";
        cin>>city;
        if(!Security::validateCity(city)){
        	cout<<"\n  [!] Invalid city. Use only letters.\n";
            waitKey(); 
			return false;
		}
        
        
         string pass, confirm;
         char ch;
         cout<<"\nPassword will contain at least one special character,\n"
             <<"one capital letter and one digit (min 8 length)\n\n";

        cout<<"  Password : ";
        pass="";

        while(true){
            ch=getch();

            if(ch==13){
                break;
            }
            else if(ch==8){
                if(pass.length()>0){
                    pass.erase(pass.length()-1);
                    cout<<"\b \b";
                }
            }
            else{
                pass+=ch;
                cout<<"*";
            }
        }
        cout<<endl;

        if(pass.length()<8){
            cout<<"\n  [!] Password too short (min 8 chars).\n";
            waitKey();
            return false;
        }

        bool hasDigit=false, hasCapital=false, hasSpecial=false;
        for(int i=0; i<(int)pass.length(); i++){
            if(pass[i]>='0' && pass[i]<='9')
                hasDigit=true;

            else if(pass[i]>='A' && pass[i]<='Z')
                hasCapital=true;

            else if(!((pass[i]>='a' && pass[i]<='z') ||
                    (pass[i]>='A' && pass[i]<='Z') ||
                    (pass[i]>='0' && pass[i]<='9')))
                    hasSpecial=true;

        }

        if(!hasDigit){
            cout<<"\n  At least one digit must be present.\n";
            waitKey();
            return false;
        }
        else if(!hasCapital){
            cout<<"\n  At least one capital letter must be present.\n";
            waitKey();
            return false;
        }
        else if(!hasSpecial){
            cout<<"\n  At least one special character must be present.\n";
            waitKey();
            return false;
        }

        cout<<"  Confirm Pass : ";
        confirm="";

        while(true){
            ch=getch();
            if(ch==13){
                break;
            }
            else{
                confirm+=ch;
                cout<<"*";
            }
        }

        cout<<endl;

        if(pass!=confirm){
            cout<<"\n  [!] Passwords do not match.\n";
            waitKey();
            return false;
        }

        cout<<"\n  [+] Password set successfully!\n";
    
        userId=1000+count+1;
        passwordHash=Security::hashPassword(pass);
        historyCount=0;
        totalSpent=0;
        isLoggedIn=false;

        saveToFile();
        cout<<"\n   Account created! Your ID: U-"<<userId<<"\n";
        waitKey();
        return true;
    }

    bool login(string e, string p){
        if(email==e && passwordHash==Security::hashPassword(p)){
            isLoggedIn=true;
            return true;
        }
        return false;
    }

    void logout(){ 
	isLoggedIn=false; }

    void addRide(int rideId, double fare){
        if(historyCount<MAX_HISTORY){
            rideHistory[historyCount++]=rideId;
            totalSpent+=fare;
        }
    }

    void showProfile()override{
        printHeader("MY PROFILE");
        cout<<"  User ID    : U-" <<userId<<"\n";
        cout<<"  Name       : " <<name<<"\n";
        cout<<"  Email      : " <<email<<"\n";
        cout<<"  Phone      : " <<phone<<"\n";
        cout<<"  City       : " <<city<<"\n";
        cout<<"  Total Rides: " <<historyCount<<"\n";
        cout<<"  Total Spent: Rs. " <<totalSpent<<"\n";
        printLine();
        waitKey();
    }

    void showHistory(){
        printHeader("RIDE HISTORY");
        if(historyCount==0) {
            cout<<"  No rides taken yet.\n";
        }else{
            cout<<"  Ride IDs: ";
            for(int i=0; i<historyCount; i++)
                cout<<"#" <<rideHistory[i]<<"  ";
            cout<<"\n\n";
            cout<<"  Total rides : " <<historyCount<<"\n";
            cout<<"  Total spent : Rs. " <<totalSpent<<"\n";
        }
        printLine();
        waitKey();
    }

    void saveToFile(){
        ofstream f(USERS_FILE, ios::app);
        f<<userId<<"   "<<name<<" "<<email<<" "
        <<phone<<" "<<city<<" "<<passwordHash<<"\n";
        f.close();
    }

    bool loadFromStream(ifstream& f){
        string n, e, ph, c;
        long long ph2;
        int id;
        if(f>>id>>n>>e>>ph>>c>>ph2){
            userId=id; 
			name=n; 
			email=e;
            phone=ph; 
			city=c; 
			passwordHash=ph2;
            historyCount=0; 
			totalSpent=0;
            return true;
        }
        return false;
    }
};

// ---------------------------------------------
//  DRIVER  (Derived from Person)
// ---------------------------------------------
class Driver:public Person{
    int driverId;
    VehicleType vehicle;
    string plateNumber;
    static double rating;
    static int totalRides;
    bool available;
    double maxDistance;
    long long passwordHash;
    double totalEarned;
	
	public:
			static int count2;
    Driver(){
        driverId=0;
        rating=5.0;
        totalRides=0;
        available=true;
        maxDistance=30;
        Person::passwordHash=0;
        passwordHash=0;
        totalEarned=0;
    }

    Driver(int id, string n, string ph, string c, VehicleType v, string plate, double maxD, long long phash=0){
        driverId=id; name=n; phone=ph;
        city=c; vehicle=v; plateNumber=plate;
        maxDistance=maxD; rating=5.0;
        totalRides=0; available=true;
        totalEarned=0;
        Person::passwordHash=phash;
        passwordHash=phash;
    }

    int getId(){ return driverId; }
    VehicleType getVehicle(){ return vehicle; }
    double getRating(){ return rating; }
    bool isAvailable(){ return available; }
    double getMaxDist() { return maxDistance; }
    int getRides(){ return totalRides; }
    double getEarned(){ return totalEarned; }

    void setAvailable(bool a){ 
	     available=a; 
	}

    // ---- OPERATOR OVERLOADING ----
    bool operator>(const Driver& other) const{
        return this->rating>other.rating;
    }
    bool operator==(const Driver& other)const{
        return this->driverId==other.driverId;
    }
    friend ostream& operator<<(ostream& out, const Driver& d){
        out<<"  [D-" <<d.driverId<<"] " <<d.name
            <<" | " <<(d.vehicle==BIKE?"Bike":d.vehicle==CAR?"Car":"Rickshaw")
            <<" | Rating: " <<d.rating
            <<" | " <<(d.available ? "ONLINE" : "OFFLINE");
        return out;
    }

    // ---- LOGIN CHECK ----
    bool login(int id, string pass){
        if(driverId==id && passwordHash==Security::hashPassword(pass)){
            return true;
        }
        return false;
    }

    double calculateFare(double dist, double userOffer){
        double base;
        if(vehicle==BIKE) base=dist*25+15;
        else if(vehicle==CAR) base=dist*50+30;
        else base=dist*35+20;
        if(userOffer>=base*0.85){
             Driver::count2+=20;
             return userOffer+Driver::count2;
        }else{
             return base+Driver::count2+20;
        }
    }

    void updateRating(double newRating){
        rating=(rating*totalRides+newRating)/(totalRides+1);
    }

    void completeRide(double fare){
        totalRides++;
        totalEarned+=fare;
    }

    void showCard(int index, double dist, double offer){
        double bid=calculateFare(dist, offer);
        cout<<"\n  [" <<index<<"] ";
        printLine('-', 40);
        cout<<"      Driver     : " <<name<<"\n";
        cout<<"      Vehicle    : " <<vehicleStr(vehicle)<<" (" <<plateNumber<<")\n";
        cout<<"      Rating     : ";
        int stars=(int)rating;
        for(int i=0; i<stars; i++) 
		cout<<"*";
        cout<<" (" <<rating<<")\n";
        cout<<"      Max Dist   : " <<maxDistance<<" km\n";
        cout<<"      Live Location       : " <<city<<"\n";
        cout<<"      Counter Bid: Rs. " <<bid<<"\n";
        if(bid<=offer) cout<<"      [ACCEPTED YOUR OFFER!]\n";
        cout<<"  ";
        printLine('-', 40);
    }

    void showProfile()override{
        cout<<"  Driver ID  : D-" <<driverId<<"\n";
        cout<<"  Name       : " <<name<<"\n";
        cout<<"  Phone      : " <<phone<<"\n";
        cout<<"  City       : " <<city<<"\n";
        cout<<"  Vehicle    : " <<vehicleStr(vehicle)<<"\n";
        cout<<"  Plate      : " <<plateNumber<<"\n";
        cout<<"  Rating     : " <<rating<<" / 5\n";
        cout<<"  Total Rides: " <<totalRides<<"\n";
        cout<<"  Total Earned: Rs. " <<totalEarned<<"\n";
        cout<<"  Status     : " <<(available ? "ONLINE" : "OFFLINE")<<"\n";
        printLine();
        waitKey();
    }

    // -------------------------------------------------------
    //  saveToFile  — BUG FIX: space ko '_' mein badlo (sahi direction)
    // -------------------------------------------------------
    void saveToFile(){
        ofstream f(DRIVERS_FILE, ios::app);

        if(!f){
            cout<<"Error opening drivers file!\n";
            return;
        }

        string tempName=name;
        string tempCity=city;

        // FIX: ' ' (space) ko '_' (underscore) mein badlo — pehle galat direction tha
        for(int i=0; i<(int)tempName.length(); i++)
            if(tempName[i]==' ') tempName[i]='_';

        for(int i=0; i<(int)tempCity.length(); i++)
            if(tempCity[i]==' ') tempCity[i]='_';

        f<<driverId<<" "<<tempName<<" "<<phone<<" "
         <<tempCity<<" "<<(int)vehicle<<" "<<plateNumber<<" "
         <<maxDistance<<" "<<rating<<" "<<totalRides
         <<" "<<passwordHash<<"\n";

        f.close();
    }

    bool loadFromStream(ifstream& f){
        int id, vt;
        string n, ph, c, plate;
        double maxD, r;
        int tr;
        long long phash;

        if(f>>id>>n>>ph>>c>>vt>>plate>>maxD>>r>>tr>>phash){
            // '_' ko wapas ' ' (space) mein badlo
            for(int i=0; i<(int)n.length(); i++)
                if(n[i]=='_') n[i]=' ';

            for(int i=0; i<(int)c.length(); i++)
                if(c[i]=='_') c[i]=' ';

            driverId=id;
            name=n;
            phone=ph;
            city=c;
            vehicle=(VehicleType)vt;
            plateNumber=plate;
            maxDistance=maxD;
            rating=r;
            totalRides=tr;
            passwordHash=phash;
            Person::passwordHash=phash;
            available=true;
            totalEarned=0;

            return true;
        }

        return false;
    }
};

// ---------------------------------------------
//  ADMIN
// ---------------------------------------------
class Admin{
    string username;
    string password;
    int accessLevel;
	
	public:
    Admin():username("Owner"),password("Owner110"),accessLevel(3){}
    Admin(string u, string p, int lvl):username(u),password(p),accessLevel(lvl){}

    string getUsername(){ return username; }
    int getLevel(){ return accessLevel; }

    bool authenticate(string pass){
        return pass==password;
    }

    bool operator>(const Admin& other)const{
        return this->accessLevel>other.accessLevel;
    }
    bool operator==(const Admin& other)const{
        return this->accessLevel==other.accessLevel;
    }
    friend ostream& operator<<(ostream& out, const Admin& a){
        out<<"  Admin [" <<a.username<<"] | Access Level: " <<a.accessLevel;
        return out;
    }
};

class SmartRideSystem{
    User users[MAX_USERS];
    Driver drivers[MAX_DRIVERS];
    Ride rides[MAX_USERS * 5];

    static int uCount;
    static int dCount;
    static int rideCount;
    static int rideIdCounter;

    User* loggedUser;
    Driver* loggedDriver;
    string sessionDate;

    void seedDrivers(){
        ifstream f(DRIVERS_FILE);
        if(f.peek()==ifstream::traits_type::eof()){
            f.close();

            Driver d1(101, "Zubair Khan",   "+923001234567", "Shimali Market",          CAR,      "LEA-789", 60, Security::hashPassword("driver@101"));
            Driver d2(102, "Saad Ali",      "+923011112233", "Sadar Bazar",             BIKE,     "LHR-456", 25, Security::hashPassword("driver@102"));
            Driver d3(103, "Ahmed Raza",    "+923321234567", "University Of Peshawar",  CAR,      "KHI-321", 80, Security::hashPassword("driver@103"));
            Driver d4(104, "Bilal Mehmood", "+923451234567", "Karkhano Market",         RICKSHAW, "ISB-654", 20, Security::hashPassword("driver@104"));
            Driver d5(105, "Faisal Noor",   "+923561234567", "Lahore Ada",              CAR,      "RWP-111", 50, Security::hashPassword("driver@105"));
            Driver d6(106, "Zulfiqar Ali",  "+923091234567", "Peshawar",                BIKE,     "LHR-999", 30, Security::hashPassword("driver@106"));

            drivers[0]=d1; 
			drivers[1]=d2;
            drivers[2]=d3; 
			drivers[3]=d4;
            drivers[4]=d5; 
			drivers[5]=d6;
            dCount=6;

            for(int i=0; i<dCount; i++) 
			  drivers[i].saveToFile();
        }else{
            f.close();
            loadDriversFromFile();
        }
    }

    void loadUsersFromFile(){
        ifstream f(USERS_FILE);
        while(users[uCount].loadFromStream(f) && uCount < MAX_USERS)
            uCount++;
        f.close();
    }

    void loadDriversFromFile(){
        ifstream f(DRIVERS_FILE);
        while(drivers[dCount].loadFromStream(f) && dCount<MAX_DRIVERS)
            dCount++;
        f.close();
    }

    string getDate(){
        return sessionDate;
    }

    void userRegister(){
        if(users[uCount].registerUser(users, uCount)){
            loggedUser=&users[uCount];
            uCount++;
        }
    }

    void userLogin(){
        printHeader("PASSENGER LOGIN");
       string email, pass;
       char ch;
	 cout<<"  Email    : ";
	 cin>>email;
	 cout<<"  Password : ";
	 pass="";

      while(true){
        ch=getch();
       if(ch==13){
        break;
    }
          else if(ch==8){ 
        if(!pass.empty()){
            pass.erase(pass.length()-1);
            cout<<"\b \b";
        }
     }else 
	{
        pass+=ch;
        cout<<"*";
    }
}
        for(int i=0; i<uCount; i++){
            if(users[i].login(email, pass)){
                loggedUser=&users[i];
                cout<<"\n\n    Welcome back, "<<loggedUser->getName()<<"!\n";
                waitKey();
                userDashboard();
                return;
            }
        }
        cout<<"\n  [!] Invalid email or password.\n";
        waitKey();
    }

    void userDashboard(){
        int ch;
        while(loggedUser!=NULL && loggedUser->loggedIn()){
            printHeader("PASSENGER DASHBOARD - "+loggedUser->getName());
            cout<<"  [1]  Book a Ride\n";
            cout<<"  [2]  My Ride History\n";
            cout<<"  [3]  My Profile\n";
            cout<<"  [0]  Logout\n";
            printLine();
            cout<<"  >> ";
            cin>>ch;
        if(cin.fail()){
              cin.clear();
              cin.ignore(10000, '\n');
              cout<<"Invalid input. Please enter a number.\n";
              system("pause");
              continue;
}
            if(ch==1) 
			 bookRide();
            else if(ch==2) 
			 loggedUser->showHistory();
            else if(ch==3) 
			 loggedUser->showProfile();
            else if(ch==0){
                loggedUser->logout();
                loggedUser=NULL;
                cout<<"\n  Logged out successfully.\n";
                waitKey();
            }else{
                cout<<"\n  [!] Invalid choice.\n"; 
				waitKey();
            }
        }
    }

    void bookRide(){
        printHeader("BOOK A RIDE");

        string pickup, dropoff;
        cout<<"  Pickup Location  : ";
        cin>>ws; 
		getline(cin, pickup);
        cout<<"  Dropoff Location : ";
        getline(cin, dropoff);

        double dist;
        cout<<"  Estimated Distance (km): ";
        cin>>dist;
        if(dist<=0 || dist>200){
            cout<<"\n  [!] Invalid distance.\n"; 
			waitKey(); 
			return;
        }
        
        int vChoice;
        cout<<"\n  Select Vehicle Type:\n";
        cout<<"  [1] Bike\n  [2] Car\n  [3] Rickshaw\n  >> ";
        cin>>vChoice;
      
        if(vChoice<1 || vChoice>3){
            cout<<"\n  [!] Invalid vehicle.\n"; 
			waitKey(); 
			return;
        }
        VehicleType selectedVehicle=(VehicleType)(vChoice - 1);
        double suggested;
        if(selectedVehicle==BIKE) 
		 suggested=dist*40+15;
        else if(selectedVehicle==CAR) 
		 suggested=dist*60+30;
        else 
		 suggested=dist*30+20;

        cout<<"\n  Suggested Fare: Rs. "<<suggested<<"\n";
        double offer;
        cout<<"  Your Offer (Rs.): ";
        cin>>offer;
        if(offer<=0){
            cout<<"\n  [!] Invalid offer.\n"; 
			waitKey(); 
			return;
        }

        printHeader("AVAILABLE DRIVERS");
        int available[MAX_DRIVERS];
        double bids[MAX_DRIVERS];
        int found=0;

        for(int i=0; i<dCount; i++){
            if(drivers[i].isAvailable() &&
              drivers[i].getVehicle()==selectedVehicle && dist<=drivers[i].getMaxDist()){
                available[found]=i;
                bids[found]=drivers[i].calculateFare(dist, offer);
                drivers[i].showCard(found + 1, dist, offer);
                found++;
            }
        }

        if(found==0){
            cout<<"\n  [!] No drivers available for your route/vehicle.\n";
            waitKey(); 
			return;
        }

        int pick;
        cout<<"\n  Select Driver (1-" <<found<<", 0 = Cancel): ";
        cin>>pick;
        if(pick==0){ 
		cout<<"  Ride cancelled.\n"; 
		waitKey(); 
		return; 
		}
        if(pick<1 || pick>found){
            cout<<"\n  [!] Invalid choice.\n"; 
			waitKey(); 
			return;
        }

        Driver& chosenDriver=drivers[available[pick-1]];
        double finalFare=bids[pick-1];

        printHeader("RIDE CONFIRMATION");
        cout<<"  Driver  : " <<chosenDriver.getName()<<"\n";
        cout<<"  Phone   : " <<chosenDriver.getPhone()<<"\n";
        cout<<"  Vehicle : " <<vehicleStr(chosenDriver.getVehicle())<<"\n";
        cout<<"  From    : " <<pickup<<"\n";
        cout<<"  To      : " <<dropoff<<"\n";
        cout<<"  Distance: " <<dist<<" km\n";
        cout<<"  Fare    : Rs. " <<finalFare<<"\n";
        printLine();
        cout<<"  Confirm? (1=Yes, 0=No): ";
        int conf; cin>>conf;
        if(conf!=1){ 
		cout<<"  Ride cancelled.\n"; 
		waitKey(); 
		return; 
		
	}

        Ride r;
        r.rideId=5000+rideCount+1;
        r.userId=loggedUser->getId();
        r.driverId=chosenDriver.getId();
        r.pickup=pickup;
        r.dropoff=dropoff;
        r.distance=dist;
        r.userOffer=offer;
        r.finalFare=finalFare;
        r.status=COMPLETED;
        r.vehicle=selectedVehicle;
        r.date=getDate();

        rides[rideCount++]=r;
        r.saveToFile();

        chosenDriver.setAvailable(false);
        chosenDriver.completeRide(finalFare);
        loggedUser->addRide(r.rideId, finalFare);

        cout<<"\n  Connecting to driver";
        for(int i=0; i<3; i++){ 
		cout<<"."; 
		}
        cout<<"\n  Driver is on the way!\n";
        cout<<"\n  >> RIDE IN PROGRESS...\n";
        cout<<"\n  Ride Completed!\n";
        cout<<"  Total Paid: Rs. " <<finalFare<<"\n\n";

        double ratingVal;
        cout<<"  Rate your driver (1.0 - 5.0): ";
        cin>>ratingVal;
        if(ratingVal<1) ratingVal = 1;
        if(ratingVal>5) ratingVal = 5;
        chosenDriver.updateRating(ratingVal);
        chosenDriver.setAvailable(true);

        cout<<"\n   Thank you for riding with SmartRide!\n";
        waitKey();
    }

    // ================================================================
    //  DRIVER LOGIN 
    // ================================================================
    void driverLogin(){
        printHeader("DRIVER LOGIN");
        int dId;
        string pass;
        char ch;

        cout<<"  Driver ID (e.g. 101-106): ";
        cin>>dId;

        cout<<"  Password              : ";
        pass="";

        while(true){
            ch=getch();
            if(ch==13) break;
            else if(ch==8){
                if(pass.length()>0){
                    pass.erase(pass.length()-1);
                    cout<<"\b \b";
                }
            }
            else{
                pass+=ch;
                cout<<"*";
            }
        }
        cout<<endl;

        bool idFound=false;
        for(int i=0; i<dCount; i++){
            if(drivers[i].getId()==dId){
                idFound=true;
                if(drivers[i].login(dId, pass)){
                    loggedDriver=&drivers[i];
                    cout<<"\n\n  Welcome, "<<loggedDriver->getName()<<"!\n";
                    waitKey();
                    driverDashboard();
                    loggedDriver=NULL;
                    return;
                }else{
                    cout<<"\n\n  [!] Incorrect password.\n";
                    waitKey();
                    return;
                }
            }
        }

        if(!idFound){
            cout<<"\n\n  [!] Driver ID not found. Please check your ID.\n";
            waitKey();
        }
    }

    void driverDashboard(){
        int ch;
        while(true){
            printHeader("DRIVER DASHBOARD - "+loggedDriver->getName());
            cout<<*loggedDriver<<"\n";
            printLine();
            cout<<"  Rides  : " <<loggedDriver->getRides()<<"\n";
            cout<<"  Earned : Rs. " <<loggedDriver->getEarned()<<"\n";
            printLine();
            cout<<"  [1]  Toggle Online/Offline\n";
            cout<<"  [2]  My Profile\n";
            cout<<"  [3]  Earnings Summary\n";
            cout<<"  [4]  Compare My Rating (operator> demo)\n";
            cout<<"  [0]  Logout\n";
            printLine();
            cout<<"  >> ";
            cin>>ch;

            if(ch==1){
                loggedDriver->setAvailable(!loggedDriver->isAvailable());
                cout<<"\n  Status: " <<(loggedDriver->isAvailable() ? "ONLINE" : "OFFLINE")<<"\n";
                waitKey();
            }else if(ch==2){
                loggedDriver->showProfile();
            }else if(ch==3){
                printHeader("EARNINGS SUMMARY");
                cout<<"  Total Rides : " <<loggedDriver->getRides()<<"\n";
                cout<<"  Total Earned: Rs. " <<loggedDriver->getEarned()<<"\n";
                cout<<"  Rating      : " <<loggedDriver->getRating()<<" / 5\n";
                printLine(); 
				waitKey();
            }else if(ch==4){
                printHeader("RATING COMPARISON");
                int betterCount=0;
                for(int i=0; i<dCount; i++){
                    if(!(drivers[i]==*loggedDriver)){
                        if(*loggedDriver>drivers[i])
                            betterCount++;
                    }
                }
                cout<<"  Your Rating  : " <<loggedDriver->getRating()<<" / 5\n";
                cout<<"  You rank higher than " <<betterCount
                     <<" out of " <<(dCount - 1)<<" other driver(s).\n";
                printLine(); 
				waitKey();
            }else if(ch==0){
                cout<<"\n  Logged out.\n"; 
				waitKey(); 
				break;
            }else{
                cout<<"\n  [!] Invalid.\n"; 
				waitKey();
            }
        }
    }

    void adminPanel(){
        printHeader("ADMIN LOGIN");
        string pass;
        cout<<"  Admin Password: "; 
		cin>>pass;

        Admin superAdmin;
        Admin viewerAdmin("viewer", "view123", 1);

        if(!superAdmin.authenticate(pass)) {
            cout<<"\n  [!] Wrong password.\n"; waitKey(); return;
        }

        cout<<"\n  Logged in as: " <<superAdmin<<"\n";

        if(superAdmin>viewerAdmin)
            cout<<"  [INFO] Super Admin has higher privileges than Viewer.\n";

        if(!(superAdmin==viewerAdmin))
            cout<<"  [INFO] Access levels are different.\n";

        waitKey();

        int ch;
        while(true){
            printHeader("ADMIN PANEL");
            cout<<"  Logged in as: " <<superAdmin<<"\n";
            printLine();
            cout<<"  [1]  View All Users  (" <<uCount<<")\n";
            cout<<"  [2]  View All Drivers (" <<dCount<<")\n";
            cout<<"  [3]  System Statistics\n";
            cout<<"  [4]  Top Rated Driver (operator> demo)\n";
            cout<<"  [0]  Exit Admin Panel\n";
            printLine();
            cout<<"  >> ";
            cin>>ch;

            if(ch==1){
                printHeader("ALL REGISTERED USERS");
                if(uCount==0){ 
				cout<<"  No users yet.\n"; 
				}
                for(int i=0; i<uCount; i++){
                    cout<<"  [U-" <<users[i].getId()<<"] "
                         <<users[i].getName()<<" | "
                         <<users[i].getEmail()<<" | "
                         <<users[i].getCity()<<"\n";
                }
                printLine(); 
				waitKey();
            }else if(ch==2){
                printHeader("ALL REGISTERED DRIVERS");
                for(int i=0; i<dCount; i++){
                    cout<<drivers[i]<<"\n";
                }
                printLine(); 
				waitKey();
            }else if(ch==3){
                printHeader("SYSTEM STATISTICS");
                int totalRides=rideCount;
                double totalRevenue=0;
                for(int i=0; i<rideCount; i++)
                    totalRevenue+=rides[i].finalFare;
                cout<<"  Registered Users   : " <<uCount<<"\n";
                cout<<"  Registered Drivers : " <<dCount<<"\n";
                cout<<"  Total Rides        : " <<totalRides<<"\n";
                cout<<"  Total Revenue      : Rs. " <<totalRevenue<<"\n";
                cout<<"  SmartRide Earnings : Rs. " <<totalRevenue * 0.15<<" (15%)\n";
                printLine(); 
				waitKey();
            }else if(ch==4){
                printHeader("TOP RATED DRIVER");
                if(dCount==0){ 
				cout<<"  No drivers available.\n"; 
				waitKey(); 
				continue; 
				}
                int best=0;
                for(int i=1; i<dCount; i++){
                    if(drivers[i]>drivers[best])
                        best=i;
                }
                cout<<"  Best Driver Found (using operator>):\n\n";
                cout<<drivers[best]<<"\n";
                cout<<"\n  Rating: " <<drivers[best].getRating()<<" / 5\n";
                printLine(); 
				waitKey();
            }else if(ch==0){
                break;
            }else{
                cout<<"\n  [!] Invalid.\n"; 
				waitKey();
            }
        }
    }

public:
    SmartRideSystem() {
        uCount=dCount=rideCount=rideIdCounter=0;
        loggedUser=NULL; 
		loggedDriver=NULL;
        sessionDate="01-01-2025";
        loadUsersFromFile();
        seedDrivers();
    }

    void askSessionDate(){
        cout<<"  Enter today's date (DD-MM-YYYY): ";
        cin>>sessionDate;
    }

    void run(){
        int ch;
        while(true){
            printLogo();
            cout<<"  +-------------------------------------+\n";
            cout<<"  |           MAIN MENU                 |\n";
            cout<<"  +-------------------------------------|\n";
            cout<<"  |  [1]  Passenger - Register          |\n";
            cout<<"  |  [2]  Passenger - Login             |\n";
            cout<<"  |  [3]  Driver   - Login              |\n";
            cout<<"  |  [4]  Admin Panel                   |\n";
            cout<<"  |  [0]  Exit                          |\n";
            cout<<"  +-------------------------------------+\n";
            cout<<"\n  Choice: ";
            cin>>ch;
            
             if(cin.fail()){
              cin.clear();
              cin.ignore(10000, '\n');
              cout<<"Invalid input. Please enter a number.\n";
              system("pause");
              continue;
      }
             Driver::count2=0;
            if(ch==1) 
			userRegister();
            else if(ch==2) 
			userLogin();
            else if(ch==3) 
			driverLogin();
            else if(ch==4) 
			adminPanel();
            else if(ch==0){
                printHeader("GOODBYE");
                cout<<"  Thank you for using SmartRide!\n\n";
                break;
            }else{
                cout<<"\n  [!] Invalid choice.\n"; 
				waitKey();
            }
        }
    }
};

//----------------------------------------------
//               STATIC DATA MEMBER
//----------------------------------------------
int SmartRideSystem::uCount=0;
int SmartRideSystem::dCount=0;
int SmartRideSystem::rideCount=0;
int SmartRideSystem::rideIdCounter=0;
int Driver::count2=0;
double Driver::rating=0;
int Driver::totalRides=0;
// ---------------------------------------------
//              MAIN
// ---------------------------------------------
int main(){
    SmartRideSystem app;
    app.run();
    return 0;
}
