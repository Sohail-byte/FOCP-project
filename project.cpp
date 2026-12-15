#include<iostream>
#include<string>
#include<iomanip>
using namespace std;

/*
identify the weakest-performing components of the vehicle; 
highlight components that require repair or replacement;

*/


float inspectionScore(); 
void scorePerimeter(float &a); // for inspection report , we need value 0<x<10 

void basicInfo( int & , int & , float & , char &, string & , string & , int & , char & ,char & , bool & , bool  & ); // price , year bought , mileage , type , manufacturer, model , engine capacity , tarnsmission type , engine type

// ---------- demand (out of 10) : one function per body type, constants fitted on the Excel dataset ----------
double hatchbackDemand(int year, int engCapacity, char engineType, char transType, bool local, bool inProduction, float score);
double sedanDemand(int year, int engCapacity, char engineType, char transType, bool local, bool inProduction, float score);
double suvDemand(int year, int engCapacity, char engineType, char transType, bool local, bool inProduction, float score);
double calculateDemand(char Cartype, int year, int engCapacity, char engineType, char transType, bool local, bool inProduction, float score);

// ---------- price before repairs : one function per body type ----------
double hatchbackValue(int boughtPrice, int year, float mileage, float score, bool local);
double sedanValue(int boughtPrice, int year, float mileage, float score, bool local);
double suvValue(int boughtPrice, int year, float mileage, float score, bool local);
double priceAfterRepairs(double value, int repairCost);   // value minus repair bill
double clampDouble(double x, double low, double high);

void repairing( bool &needRepairing ,int &brokenParts , int &repairCost);


int main(){

    int year,price, EngCapacity=0;
    float mileage;
    char Cartype , engineType, transType;
    bool inProduction,local;
    string model , manufacturer; 
    basicInfo(price,year,mileage,Cartype, manufacturer, model,EngCapacity ,engineType, transType ,inProduction,local);

    // only hatchback, sedan and SUV are supported (these are the body types in the dataset)
    if (Cartype!='H' && Cartype!='h' && Cartype!='S' && Cartype!='s' && Cartype!='U' && Cartype!='u'){
        cout << "\nSorry, price and demand estimation is only available for Hatchback, Sedan and SUV.\n";
        return 0;
    }

    float score=inspectionScore();

    int brokenParts,repairCost;
    bool repairingBool;
    repairing(repairingBool, brokenParts ,  repairCost);

    double demand=calculateDemand(Cartype,year,EngCapacity,engineType,transType,local,inProduction,score);

    double value;      // estimated price before repairs
    if (Cartype=='H' || Cartype=='h')
        value=hatchbackValue(price,year,mileage,score,local);
    else if (Cartype=='S' || Cartype=='s')
        value=sedanValue(price,year,mileage,score,local);
    else
        value=suvValue(price,year,mileage,score,local);

    double finalPrice=priceAfterRepairs(value,repairCost);

    cout << fixed << setprecision(2);
    cout << "\n=======================================================\n"
         << "EVALUATION RESULT: " << manufacturer << " " << model << " (" << year << ")\n"
         << "=======================================================\n"
         << "Inspection score          : " << score << " / 10\n"
         << "Demand in today's market  : " << demand << " / 10\n"
         << "Estimated price (no repairs): " << value << "\n"
         << "Repair cost (" << brokenParts << " parts)      : " << repairCost << "\n"
         << "Estimated price after repairs: " << finalPrice << "\n";

    return 0;
}

void basicInfo( int & price , int & year , float & mileage, char & Cartype , string &  manufacturer , string & model , int & EngCapacity,
                char &engineType , char & transType , bool & inProduction, bool & local){
    cout << "\n=======================================================\n"
        << "BASIC DETAILS (TO BE FILLED BY THE OWNER)\n"
        << "=======================================================\n\n";

    cout << "Enter Car Manufacturer: ";
    cin >> manufacturer;

    cout << "Enter Car Model: ";
    cin >> model;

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


    cout << "\n=======================================================\n"
        << "INSPECTION DETAILS (TO BE FILLED BY INSPECTION ENGINEER)\n"
        <<  "=======================================================\n\n";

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

// ======================= DEMAND =======================
// Demand is out of 10. Each body type has its own formula, fitted on the Excel dataset
// (base value + small adjustments). Hybrid/EV and imported cars were found to have lower demand.

double clampDouble(double x, double low, double high){
    if (x<low) return low;
    if (x>high) return high;
    return x;
}

// engine capacity in litres; an EV has no capacity so a typical value for the body type is used
double litres(int engCapacity, double typical){
    if (engCapacity<=0) return typical;
    return engCapacity/1000.0;
}

double hatchbackDemand(int year, int engCapacity, char engineType, char transType, bool local, bool inProduction, float score){
    double age=2026-year;
    if (age<0) age=0;
    double d=10.74;
    d-=2.3*litres(engCapacity,0.9);                 // small engines sell best
    if (transType=='A' || transType=='a') d+=0.5;
    if (!local) d-=0.65;
    if (engineType!='P' && engineType!='p') d-=0.5;  // hybrid / EV
    d-=0.3*age;
    d+=0.1*(score-8.5);
    if (!inProduction) d-=0.5;                      // not from the dataset, simple assumption
    return clampDouble(d,1,10);
}

double sedanDemand(int year, int engCapacity, char engineType, char transType, bool local, bool inProduction, float score){
    double d=6.0;
    d+=1.25*litres(engCapacity,1.5);                // bigger sedans are in more demand
    if (transType=='A' || transType=='a') d+=0.4;
    if (engineType!='P' && engineType!='p') d-=2.35; // hybrid / EV sedans sell slowly
    d+=0.35*(score-8.5);
    if (!inProduction) d-=0.5;
    return clampDouble(d,1,10);
}

double suvDemand(int year, int engCapacity, char engineType, char transType, bool local, bool inProduction, float score){
    double d=6.7;
    d+=0.75*litres(engCapacity,2.0);
    if (!local) d-=1.2;                             // imported SUVs
    if (engineType!='P' && engineType!='p') d-=0.9; // hybrid / PHEV / EV
    if (!inProduction) d-=0.5;
    return clampDouble(d,1,10);
}

double calculateDemand(char Cartype, int year, int engCapacity, char engineType, char transType, bool local, bool inProduction, float score){
    if (Cartype=='H' || Cartype=='h')
        return hatchbackDemand(year,engCapacity,engineType,transType,local,inProduction,score);
    else if (Cartype=='S' || Cartype=='s')
        return sedanDemand(year,engCapacity,engineType,transType,local,inProduction,score);
    else
        return suvDemand(year,engCapacity,engineType,transType,local,inProduction,score);
}

// ======================= PRICE =======================
// current price = bought price x ratio, where
//   ratio = base + marketGrowth*age(max 4 years) - mileagePenalty*(mileage/10000) + scoreBonus*(score-8.5) + importBonus
// The five numbers differ for every body type and were fitted on the Excel dataset
// (2022-2026 cars). In Pakistan new-car prices rose a lot in these years, so cars up to 4 years old
// hold their value (marketGrowth is positive). Beyond 4 years, 4% of value is lost per extra year.

double valueRatio(double base, double growth, double kmPenalty, double scoreBonus, double importBonus,
                  int year, float mileage, float score, bool local){
    double age=2026-year;
    if (age<0) age=0;

    double ageUsed=(age>4)?4:age;
    double ratio=base+growth*ageUsed;
    if (age>4) ratio-=0.04*(age-4);

    ratio-=kmPenalty*(mileage/10000.0);
    ratio+=scoreBonus*(score-8.5);
    if (!local) ratio+=importBonus;

    return clampDouble(ratio,0.2,2.5);
}

double hatchbackValue(int boughtPrice, int year, float mileage, float score, bool local){
    return boughtPrice*valueRatio(0.965,0.08,0.007,0.009,0.01,year,mileage,score,local);
}

double sedanValue(int boughtPrice, int year, float mileage, float score, bool local){
    return boughtPrice*valueRatio(0.844,0.061,0.005,0.087,0.0,year,mileage,score,local);
}

double suvValue(int boughtPrice, int year, float mileage, float score, bool local){
    return boughtPrice*valueRatio(0.929,0.065,0.041,0.0,-0.034,year,mileage,score,local);
}

double priceAfterRepairs(double value, int repairCost){
    double result=value-repairCost;
    if (result<0) result=0;
    return result;
}