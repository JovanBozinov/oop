#include <iostream>
#include <cstring>
using namespace std;
struct SkiLift{
private:
    char ime[15];
    int maks;
    bool func; 
    void _cpy(const SkiLift& orig){
        strcpy(this->ime, orig.ime);
        this->maks=orig.maks;
        this->func=orig.func;
    }
public:
    SkiLift(const char *ime="", const int maks=0, const bool func=0){
        strcpy(this->ime, ime);
        this->maks=maks;
        this->func=func;
    }
    SkiLift(const SkiLift& orig){
        _cpy(orig);
    }
    ~SkiLift(){}
    SkiLift& operator=(const SkiLift& orig){
        if(this!=&orig)
            _cpy(orig);
        return *this;
    }
    friend istream& operator>>(istream& in, SkiLift& lift){
        in >> lift.ime >> lift.maks >> lift.func;
        return in;
    }
    bool getFunc(){
        return this->func;
    }
    int getMaks(){
        return this->maks;
    }
};
struct SkiCentar{
private:
    char ime[20];
    char drzava[20];
    SkiLift lifts[20];
    int num;
    void _cpy(const SkiCentar& orig){
        strcpy(this->ime, orig.ime);
        strcpy(this->drzava, orig.drzava);
        for(int i=0; i<orig.num; i++)
            this->lifts[i]=orig.lifts[i];
        this->num=orig.num;
    }
public:
    SkiCentar(const char *ime="", const char *drzava=""){
        strcpy(this->ime, ime);
        strcpy(this->drzava, drzava);
        num=0;
    }
    SkiCentar(const SkiCentar& orig){
        _cpy(orig);
    }
    ~SkiCentar(){}
    SkiCentar& operator=(const SkiCentar& orig){
        if(this!=&orig)
            _cpy(orig);
        return *this;
    }
    void addLift(const SkiLift& lift){
        this->lifts[num]=lift;
        num++;
    }
    bool istKap(SkiCentar& centar){
        if(this->Kapacitet()==centar.Kapacitet())
            return true;
        else
            return false;
    }
    friend istream& operator>>(istream& in, SkiCentar& centar){
        in >> centar.ime >> centar.drzava;
        return in;
    }
    friend ostream& operator<<(ostream& out, SkiCentar& centar){
        out << centar.ime << '\n' << centar.drzava << '\n' << centar.Kapacitet();
        return out;
    }
    int Kapacitet(){
        int maks=0;
        for(int i=0; i<num; i++){
            if(lifts[i].getFunc())
                maks+=lifts[i].getMaks();
        }
        return maks;
    }
    int getNum(){
        return this->num;
    }
    char* getIme(){
        return this->ime;
    }
    char* getDrzava(){
        return this->drzava;
    }
};
void najgolemKapacitet(SkiCentar *sc, int n){
    SkiCentar maks;
    for(int i=0; i<n; i++){
        if(sc[i].istKap(maks) && sc[i].getNum()>maks.getNum()){
            maks=sc[i];
        }
        if(sc[i].Kapacitet()>maks.Kapacitet()){
            maks=sc[i];
        }
    }
    cout << maks;
}
int main(){
    int brojnaSkiCentri;
    cin >> brojnaSkiCentri;
    SkiCentar centri[brojnaSkiCentri];
    for(int i=0; i<brojnaSkiCentri; i++){
        cin >> centri[i];
        int brojnaSkiLifta;
        cin >> brojnaSkiLifta;
        for(int j=0; j<brojnaSkiLifta; j++){
            SkiLift lift;
            cin >> lift;
            centri[i].addLift(lift);
        }
    }
    najgolemKapacitet(centri, brojnaSkiCentri);

    return 0;
}