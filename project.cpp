#include<iostream>
#include<fstream>
#include<iomanip>
#include<string>
using namespace std;

/*
identify the weakest-performing components of the vehicle; 
highlight components that require repair or replacement;

*/

void title();

float inspectionScore(); 
void scorePerimeter(float &a); // for inspection report , we need value 0<x<10 

void basicInfo( int & , int & , float & , char &, string & , string & , int & , char & ,char & , bool & , bool  & ); // price , year bought , mileage , type , manufacturer, model , engine capacity , tarnsmission type , engine type

void repairing( bool &needRepairing ,int &brokenParts , int &repairCost);

// demand out of 10 (one function for each body type)
double hatchbackDemand(int year, int engCapacity, char engineType, char transType, bool local, float score);
double sedanDemand(int engCapacity, char engineType, char transType, float score);
double suvDemand(int engCapacity, char engineType, bool local);

// price before repairs (one function for each body type)
double hatchbackValue(int price, int year, float mileage, float score, bool local, double demand);
double sedanValue(int price, int year, float mileage, float score, double demand);
double suvValue(int price, int year, float mileage, bool local, double demand);

// writes the car details and the final price in a text file
void saveToFile(string manufacturer, string model, int year, char Cartype, int EngCapacity, char engineType, char transType,
                bool local, bool inProduction, int price, float mileage, float score, double demand, int repairCost, double value, double finalPrice);


int main(){

    title();

    int year,price, EngCapacity=0;
    float mileage;
    char Cartype , engineType, transType;
    bool inProduction,local;
    string model , manufacturer; 
    basicInfo(price,year,mileage,Cartype, manufacturer, model,EngCapacity ,engineType, transType ,inProduction,local);

    // only hatchback, sedan and SUV are supported
    if (Cartype!='H' && Cartype!='h' && Cartype!='S' && Cartype!='s' && Cartype!='U' && Cartype!='u'){
        cout << "\nOnly Hatchback, Sedan and SUV are supported.\n";
        return 0;
    }


    float score=inspectionScore();

    int brokenParts,repairCost;
    bool repairingBool;
    repairing(repairingBool, brokenParts ,  repairCost);

    double demand, value;
    if (Cartype=='H' || Cartype=='h')
        demand=hatchbackDemand(year,EngCapacity,engineType,transType,local,score);
    else if (Cartype=='S' || Cartype=='s')
        demand=sedanDemand(EngCapacity,engineType,transType,score);
    else
        demand=suvDemand(EngCapacity,engineType,local);

    if (!inProduction) demand=demand-0.5;
    if (demand>10) demand=10;
    if (demand<1) demand=1;

    // the price also depends on the demand (higher demand = higher price)
    if (Cartype=='H' || Cartype=='h')
        value=hatchbackValue(price,year,mileage,score,local,demand);
    else if (Cartype=='S' || Cartype=='s')
        value=sedanValue(price,year,mileage,score,demand);
    else
        value=suvValue(price,year,mileage,local,demand);

    double finalPrice=value-repairCost;
    if (finalPrice<0) finalPrice=0;

    cout << "\n===========================================================\n"
        << "                 FINAL INSPECTION REPORT\n"
        << "===========================================================\n\n";
    cout << fixed << setprecision(2);
    cout << "Manufacturer: " << manufacturer << endl;
    cout << "Model: " << model << endl;
    cout << "Year: " << year << endl;

    cout << "Body type: ";
    if (Cartype=='s' || Cartype=='S') cout << "Sedan";
    else if (Cartype=='h' || Cartype=='H') cout << "Hatchback";
    else cout << "SUV";
    cout << endl;

    cout << "Engine type: ";
    if (engineType=='p' || engineType=='P') cout << "Petrol";
    else if (engineType=='e' || engineType=='E') cout << "Electric";
    else cout << "Hybrid";
    cout << endl;

    cout << "Engine capacity: " << EngCapacity << endl;

    cout << "Transmission: ";
    if (transType=='a' || transType=='A') cout << "Automatic";
    else cout << "Manual";
    cout << endl;

    cout << "Locally produced: " << (local ? "Yes" : "No") << endl;
    cout << "Still in production: " << (inProduction ? "Yes" : "No") << endl;
    cout << "Price when bought: " << price << endl;
    cout << "Mileage (km): " << mileage << endl;
    cout << "Inspection score: " << score << " / 10" << endl;
    cout << "Demand: " << demand << " / 10" << endl;
    cout << "Price before repairs: " << value << endl;
    cout << "Repair cost: " << repairCost << endl;
    cout << "FINAL PRICE: " << finalPrice << endl;
    cout << endl<< endl;

    

    saveToFile(manufacturer,model,year,Cartype,EngCapacity,engineType,transType,local,inProduction,price,mileage,score,demand,repairCost,value,finalPrice);

    return 0;
}

void title(){
    cout << "\n===========================================================\n"
        << "            USED CAR'S PRICE ESTIMATION MODEL\n\n";

}

void basicInfo( int & price , int & year , float & mileage, char & Cartype , string &  manufacturer , string & model , int & EngCapacity,
                char &engineType , char & transType , bool & inProduction, bool & local){
    cout << "\n===========================================================\n"
        << "         BASIC DETAILS (TO BE FILLED BY THE OWNER)\n"
        << "===========================================================\n\n";

    cout << "Enter Car Manufacturer: ";
    cin >> manufacturer;

    cout << "Enter Car Model: ";
    getline(cin >> ws, model);

    cout << "Enter engine type (P=Petrol E=Ev H=Hybrid): ";
    cin >> engineType;
    while (engineType!='P' && engineType!='p' && engineType!='E' && engineType!='e' && engineType!='H' && engineType!='h' ){
        cout << "Invalid type. Enter again: ";
        cin >> engineType;
    }

    if (engineType!='E' && engineType!='e'){
        cout << "Enter engine capacity: ";
    cin >> EngCapacity;
    while (EngCapacity<=0){
        cout << "Invalid capacity. Enter again: ";
        cin >> EngCapacity;
    }}

    cout << "Enter tansmission type (A=Automatic M=Manual): ";
    cin >> transType;
    while(transType!='A' && transType!='a' && transType!='M' && transType!='m'){
        cout << "Invalid type. Enter again: ";
        cin >> transType;
    }

    cout << "Is the car still in production(1/0): ";
    cin >> inProduction;

    cout << "Is the car locally produced(1/0): ";
    cin >> local;

    cout << "Enter the manufacturing year: ";
    cin >> year;
    while (year<1800 || year >2026 ){
        cout << "Invalid year. Enter again: ";
        cin >> year;
    }

    cout << "Enter type of car (H=Hatchback S=Sedan U=SUV P=Pickup V=Van C=Coupe F=Sports O=Other): ";
    cin >> Cartype;
    while (Cartype!='H' && Cartype!='h' && Cartype!='S' && Cartype!='s' && Cartype!='U' && Cartype!='u' 
            && Cartype!='P' && Cartype!='p' && Cartype!='V' && Cartype!='v' && Cartype!='C' && Cartype!='c' 
            && Cartype!='F' && Cartype!='f' && Cartype!='O' && Cartype!='o'){
                cout << "Invalid type. Enter again: ";
                cin >> Cartype;
            }
    
    cout << "Enter the price when bought: ";
    cin >> price;
    while (price<=0){
        cout << "Invalid price. Enter again: ";
        cin >> price;
    } 

    cout << "Enter the total mileage(km): ";
    cin >> mileage;
    while (mileage<0){
        cout << "Invalid mileage. Enter again: ";
        cin >> mileage;
    }

    
}

float inspectionScore(){
    float exterior,interior,engine,transmission,tyres,brakes,suspension; 


    cout << "\n===========================================================\n"
        << "  INSPECTION DETAILS (TO BE FILLED BY INSPECTION ENGINEER)\n"
        <<  "===========================================================\n\n";

    cout << "Inspect each part and give it a rationg out of 10.0\n" ;

    cout << "Exterior: " ;
    scorePerimeter(exterior);
    cout << "Interior: ";
    scorePerimeter(interior);
    cout << "Engine: ";
    scorePerimeter(engine);
    cout << "Transmission: ";
    scorePerimeter(transmission);
    cout << "Tyres: ";
    scorePerimeter(tyres);
    cout << "Brakes:";
    scorePerimeter(brakes);
    cout << "Suspension: ";
    scorePerimeter(suspension);

    float finalRating = (exterior+interior+2*engine+transmission+tyres+brakes+suspension)/8.0;  // given twice the importance to the engine

    return finalRating;
}
void scorePerimeter(float &a){
    while (true){
        cin >> a;
        if ( a>=0 && a<=10){
            break;
        }
        else {
            cout << "Invalid rating. Enter rating between 0 and 10: ";
        }
    }
}

void repairing( bool &needRepairing ,int &brokenParts , int &repairCost){

    char repairChar;
    brokenParts=0;
    repairCost=0;

    cout << "Does any part need repairing or replacement(Y/N): ";
    while (true){
    cin >> repairChar;
    if (repairChar=='Y' || repairChar=='N' || repairChar=='y' || repairChar=='n'){
        break;}
    else {
        cout << "Invalid option. Enter again: ";
    }}

    needRepairing=(repairChar=='y'||repairChar=='Y')?true:false;

    if (needRepairing){

        cout << "Enter broken parts that need repairing or replacement: ";
        while (true){
            cin >> brokenParts ;
            if (brokenParts>0){
                break;}
            else {
                cout << "Invalid number of parts. Enter again: ";
            }}
        
        
        cout << "Enter total repair cost: ";
        while (true){
            cin >> repairCost;
            if (repairCost>0){
                break;}
            else {
                cout << "Invalid cost. Enter again: ";
            }}
    }
    


}

// ---------- demand (numbers fitted on the excel dataset) ----------

double hatchbackDemand(int year, int engCapacity, char engineType, char transType, bool local, float score){
    double litres=engCapacity/1000.0;
    if (engCapacity<=0) litres=0.9;         // EV has no engine capacity
    double age=2026-year;
    if (age<0) age=0;

    double d=10.74-2.3*litres-0.3*age+0.1*(score-8.5);
    if (transType=='A' || transType=='a') d=d+0.5;
    if (!local) d=d-0.65;
    if (engineType!='P' && engineType!='p') d=d-0.5;     // hybrid or EV
    return d;
}

double sedanDemand(int engCapacity, char engineType, char transType, float score){
    double litres=engCapacity/1000.0;
    if (engCapacity<=0) litres=1.5;

    double d=6.0+1.25*litres+0.35*(score-8.5);
    if (transType=='A' || transType=='a') d=d+0.4;
    if (engineType!='P' && engineType!='p') d=d-2.35;    // hybrid or EV
    return d;
}

double suvDemand(int engCapacity, char engineType, bool local){
    double litres=engCapacity/1000.0;
    if (engCapacity<=0) litres=2.0;

    double d=6.7+0.75*litres;
    if (!local) d=d-1.2;
    if (engineType!='P' && engineType!='p') d=d-0.9;     // hybrid or EV
    return d;
}

// ---------- price ----------
// price = bought price x ratio
// ratio = base + growth x age (max 4 years) - mileage penalty per 10000 km + score bonus x (score-8.5) + demand bonus x (demand-8) (+ import bonus)
// demand bonus = 0.03 : every demand point above 8 adds 3% to the price, every point below 8 takes 3% off
// after 4 years the car loses 4% of its value every extra year

double hatchbackValue(int price, int year, float mileage, float score, bool local, double demand){
    double age=2026-year;
    if (age<0) age=0;

    double ratio;
    if (age>4) ratio=0.936+0.091*4-0.04*(age-4);
    else ratio=0.936+0.091*age;

    ratio=ratio-0.008*(mileage/10000)+0.008*(score-8.5)+0.03*(demand-8);
    if (!local) ratio=ratio+0.024;
    if (ratio<0.2) ratio=0.2;
    return price*ratio;
}

double sedanValue(int price, int year, float mileage, float score, double demand){
    double age=2026-year;
    if (age<0) age=0;

    double ratio;
    if (age>4) ratio=0.856+0.056*4-0.04*(age-4);
    else ratio=0.856+0.056*age;

    ratio=ratio-0.005*(mileage/10000)+0.077*(score-8.5)+0.03*(demand-8);
    if (ratio<0.2) ratio=0.2;
    return price*ratio;
}

double suvValue(int price, int year, float mileage, bool local, double demand){
    double age=2026-year;
    if (age<0) age=0;

    double ratio;
    if (age>4) ratio=0.942+0.075*4-0.04*(age-4);
    else ratio=0.942+0.075*age;

    ratio=ratio-0.049*(mileage/10000)+0.03*(demand-8);
    if (!local) ratio=ratio+0.02;
    if (ratio<0.2) ratio=0.2;
    return price*ratio;
}

// ---------- text file ----------

void saveToFile(string manufacturer, string model, int year, char Cartype, int EngCapacity, char engineType, char transType,
                bool local, bool inProduction, int price, float mileage, float score, double demand, int repairCost, double value, double finalPrice){

    ofstream file("car_report.txt", ios::app);     // app = every car is added at the end of the file
    if (!file){
        cout << "Could not open car_report.txt\n";
        return;
    }

    file << fixed << setprecision(2);
    file << "=================================================\n";
    file << "Manufacturer: " << manufacturer << endl;
    file << "Model: " << model << endl;
    file << "Year: " << year << endl;

    file << "Body type: ";
    if (Cartype=='s' || Cartype=='S') file << "Sedan";
    else if (Cartype=='h' || Cartype=='H') file << "Hatchback";
    else file << "SUV";
    file << endl;

    file << "Engine type: ";
    if (engineType=='p' || engineType=='P') file << "Petrol";
    else if (engineType=='e' || engineType=='E') file << "Electric";
    else file << "Hybrid";
    file << endl;

    file << "Engine capacity: " << EngCapacity << endl;

    file << "Transmission: ";
    if (transType=='a' || transType=='A') file << "Automatic";
    else file << "Manual";
    file << endl;

    file << "Locally produced: " << (local ? "Yes" : "No") << endl;
    file << "Still in production: " << (inProduction ? "Yes" : "No") << endl;
    file << "Price when bought: " << price << endl;
    file << "Mileage (km): " << mileage << endl;
    file << "Inspection score: " << score << " / 10" << endl;
    file << "Demand: " << demand << " / 10" << endl;
    file << "Price before repairs: " << value << endl;
    file << "Repair cost: " << repairCost << endl;
    file << "FINAL PRICE: " << finalPrice << endl;
    file << endl;

    file.close();
    cout << "Details saved in car_report.txt\n";
}