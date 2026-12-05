#include<iostream>
using namespace std;

/*
identify the weakest-performing components of the vehicle; 
highlight components that require repair or replacement;

*/


float inspectionScore(); 
void scorePerimeter(float &a); // for inspection report , we need value 0<x<10 

void basicInfo( int & , int & , float & , char &); // price , year bought , mileage

int checkDemand();

void repairing( bool &needRepairing ,int &brokenParts , int &repairCost);


int main(){

    int year,price;
    float mileage;
    char type;
    basicInfo(price,year,mileage,type);

    /*float score=inspectionScore();

    int brokenParts,repairCost;
    bool repairingBool;
    repairing(repairingBool, brokenParts ,  repairCost);

    short int demand=checkDemand();*/





    return 0;
}

void basicInfo( int & price , int & year , float & mileage, char & type){
    cout << "\n=======================================================\n"
        << "BASIC DETAILS (TO BE FILLED BY THE OWNER)\n"
        << "=======================================================\n\n";
    
    cout << "Enter the price when bought: ";
    cin >> price;
    while (price<=0){
        cout << "Invalid price. Enter again: ";
        cin >> price;
    } 

    cout << "Enter the manufacturing year: ";
    cin >> year;
    while (year<1800 || year >2026 ){
        cout << "Invalid year. Enter again: ";
        cin >> year;
    }

    cout << "Enter the total mileage(km): ";
    cin >> mileage;
    while (mileage<0){
        cout << "Invalid mileage. Enter again: ";
        cin >> mileage;
    }

    cout << "Enter type of car (H=Hatchback S=Sedan U=SUV P=Pickup V=Van C=Coupe F=Sports O=Other): ";
    cin >> type;
    while (type!='H' && type!='h' && type!='S' && type!='s' && type!='U' && type!='u' 
            && type!='P' && type!='p' && type!='V' && type!='v' && type!='C' && type!='c' 
            && type!='F' && type!='f' && type!='O' && type!='o'){
                cout << "Invalid type. Enter again: ";
                cin >> type;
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