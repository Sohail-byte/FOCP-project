#include<iostream>
#include<string>
using namespace std;

/*
identify the weakest-performing components of the vehicle; 
highlight components that require repair or replacement;

*/


float inspectionScore(); 
void scorePerimeter(float &a); // for inspection report , we need value 0<x<10 

void basicInfo( int & , int & , float & , char &, string & , string & , int & , char & ,char & , bool & , bool  & ); // price , year bought , mileage , type , manufacturer, model , engine capacity , tarnsmission type , engine type

int checkDemand();

void repairing( bool &needRepairing ,int &brokenParts , int &repairCost);


int main(){

    int year,price, EngCapacity;
    float mileage;
    char Cartype , engineType, transType;
    bool discontinued,local;
    string model , manufacturer; 
    basicInfo(price,year,mileage,Cartype, manufacturer, model,EngCapacity ,engineType, transType ,discontinued,local);

    float score=inspectionScore();

    int brokenParts,repairCost;
    bool repairingBool;
    repairing(repairingBool, brokenParts ,  repairCost);

    short int demand=checkDemand();





    return 0;
}

void basicInfo( int & price , int & year , float & mileage, char & Cartype , string &  manufacturer , string & model , int & EngCapacity,
                char &engineType , char & transType , bool & discontinued, bool & local){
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
    cin >> discontinued;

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

int checkDemand(){
    int x;
    cout << "Enter the vehicle's demand in today's market(0-10 , 10 = very high demand): ";
    while (true){
        cin >> x;
        if ( x>=1 && x<=10){
            break;
        }
        else {
            cout << "Invalid value. Enter again: ";
        }
    }
}