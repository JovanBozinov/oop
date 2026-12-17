#include <iostream>
#include <cstring>
using namespace std;

class Laptop{
private:
    char firma[100];
    float inch;
    bool touch;
    int cena;
    void _cpy(const Laptop& orig){
        strcpy(this->firma, orig.firma);
        this->inch=orig.inch;
        this->touch=orig.touch;
        this->cena=orig.cena;
    }
public:
    Laptop(){}
    Laptop(const char *firma, float inch, bool touch, int cena){
        strcpy(this->firma, firma);
        this->inch=inch;
        this->touch=touch;
        this->cena=cena;
    }
    ~Laptop(){}
    Laptop(const Laptop& orig){
        _cpy(orig);
    }
    Laptop& operator=(const Laptop& orig){
        if(this!=&orig)
            _cpy(orig);
        return *this;
    }
    bool getTouch(){
        return touch;
    }
    int getCena(){
        return cena;
    }
    void print(){
        int i=0;
        while(firma[i]){
            cout << firma[i];
            i++;
        }
        cout << " " << inch << " " << cena << '\n';
    }
    friend istream& operator>>(istream& in, Laptop& orig){
        in >> orig.firma >> orig.inch >> orig.touch >> orig.cena;
        return in;
    }
};
class ITStore{
private:
    char ime[100];
    char lokacija[100];
    Laptop* arr=nullptr;
    int num=0;
    void _cpy(const ITStore& orig){
        strcpy(this->ime, orig.ime);
        strcpy(this->lokacija, orig.lokacija);
        delete [] this->arr;
        this->arr=orig.arr;
        this->num=orig.num;
    }
public:
    ITStore(){}
    ITStore(const char *ime, const char *lokacija){
        strcpy(this->ime, ime);
        strcpy(this->lokacija, lokacija);
        arr=nullptr;
        num=0;
    }
    ~ITStore(){
        delete [] arr;
    }
    ITStore(const ITStore& orig){
        _cpy(orig);
    }
    ITStore& operator=(const ITStore& orig){
        if (this!=&orig)
            _cpy(orig);
        return *this;
    }
    int getNum(){
        return num;
    }
    Laptop* getArr(){
        return arr;
    }
    char* getIme(){
        return ime;
    }
    char* getLokacija(){
        return lokacija;
    }
    void addLaptop(const Laptop& l){
        Laptop* tmp= new Laptop[num+1];
        for(int i=0; i<num; i++){
            tmp[i]=arr[i];
        }
        tmp[num]=l;
        delete [] arr;
        arr=tmp;
        num++;
    }
    void print(){
        int i=0;
        while(ime[i]){
            cout << ime[i];
            i++;
        }
        cout << " ";
        i=0;
        while(lokacija[i]){
            cout << lokacija[i];
            i++;
        }
        cout << '\n';
        for(i=0; i<num; i++){
            arr[i].print();
        }
    }
    friend istream& operator>>(istream& in, ITStore& orig){
        in >> orig.ime >> orig.lokacija;
        return in;
    };
};
void najeftina_ponuda(ITStore* store, int n){
    char ime[100];
    char lokacija[100];
    int cena=999999999;
    for(int i=0; i<n; i++){
        for(int j=0; j<store[i].getNum(); j++){
            if(store[i].getArr()[j].getTouch()){
                if(store[i].getArr()[j].getCena()<cena){
                    cena=store[i].getArr()[j].getCena();
                    strcpy(ime, store[i].getIme());
                    strcpy(lokacija, store[i].getLokacija());
                }
            }
        }
    }
    cout << "Najeftina ponuda ima vo prodavnicata:\n";
    int i=0;
    while(ime[i]){
        cout << ime[i];
        i++;
    }
    cout << " ";
    i=0;
    while(lokacija[i]){
        cout << lokacija[i];
        i++;
    }
    cout << '\n';
    cout << "Najniskata cena iznesuva: " << cena;
}

int main(){
    int n;
    cin >> n;
    ITStore* store = new ITStore[n];
    for(int i=0; i<n; i++){
        cin >> store[i];
        int br;
        cin >> br;
        for(int j=0; j<br; j++){
            Laptop l;
            cin >> l;
            store[i].addLaptop(l);
        }
    }
    for(int i=0; i<n; i++){
        store[i].print();
    }
    najeftina_ponuda(store, n);
    delete [] store;

    return 0;
}