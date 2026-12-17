#include <iostream>
#include <cstring>
using namespace std;
enum Tip {LINUX=1, UNIX, WINDOWS};

class OperativenSistem{
private:
    char *ime;
    float verzija;
    Tip type;
    float golemina;
    void _cpy(const OperativenSistem& orig){
        delete [] this->ime;
        this->ime=new char[strlen(orig.ime)+1];
        strcpy(this->ime, orig.ime);
        this->verzija=orig.verzija;
        this->type=orig.type;
        this->golemina=orig.golemina;
    }
public:
    OperativenSistem(const char *ime="", float verzija=0.f, Tip type=Tip::LINUX, float golemina=0.f){
        this->ime=new char[strlen(ime)+1];
        strcpy(this->ime, ime);
        this->verzija=verzija;
        this->type=type;
        this->golemina=golemina;
    }
    OperativenSistem(const OperativenSistem& orig){
        this->ime=nullptr;
        _cpy(orig);
    }
    ~OperativenSistem(){
        delete [] ime;
    }
    OperativenSistem& operator=(const OperativenSistem& orig){
        if(this!=&orig)
            _cpy(orig);
        return *this;
    }
    bool operator==(const OperativenSistem& orig){
        if(strcmp(this->ime, orig.ime)==0 && this->verzija==orig.verzija && this->type==orig.type && this->golemina==orig.golemina)
            return true;
        else
            return false;
    }
    friend ostream& operator<<(ostream& out, const OperativenSistem& orig){
        out << "Ime: " << orig.ime << " Verzija: " << orig.verzija <<  " Tip: " << orig.type << " Golemina: " << orig.golemina << "GB\n";
        return out;
    }
    bool ednakviSe(const OperativenSistem& orig){
        return (*this==orig);
    }
    int sporediVerzija(const OperativenSistem& orig){
        if(this->verzija==orig.verzija)
            return 0;
        else if(this->verzija<orig.verzija)
            return -1;
        else 
            return 1;
    }
    bool istaFamilija(const OperativenSistem& orig){
        if(strcmp(this->ime, orig.ime)==0 && this->type==orig.type)
            return true;
        else
            return false;
    }
    void pecati(){
        cout << *this;
    }
};

class Repozitorium{
private:
    char ime[20];
    OperativenSistem* arr=nullptr;
    int num=0;
    void _cpy(const Repozitorium& orig){
        strcpy(this->ime, orig.ime);
        delete [] this->arr;
        this->arr= new OperativenSistem[orig.num];
        for(int i=0; i<orig.num; i++){
            this->arr[i]=orig.arr[i];
        }
        this->num=orig.num;
    }
public:
    Repozitorium(const char *ime){
        strcpy(this->ime, ime);
        this->arr=nullptr;
        this->num=0;
    }
    Repozitorium(const Repozitorium& orig){
        this->arr=nullptr;
        _cpy(orig);
    }
    ~Repozitorium(){
        delete [] this->arr;
    }
    Repozitorium& operator=(const Repozitorium& orig){
        if(this!=&orig)
            _cpy(orig);
        return *this;
    }
    void pecatiOperativniSistemi(){
        cout << "Repozitorium: " << this->ime <<'\n';
        for(int i=0; i<num; i++){
            cout << arr[i];
        }
    }
    void dodadi(const OperativenSistem& nov){
        for(int i=0; i<num; i++){
            if(this->arr[i].istaFamilija(nov) && this->arr[i].sporediVerzija(nov)==-1){
                this->arr[i]=nov;
                return;
            }
        }
        OperativenSistem* tmp= new OperativenSistem[num+1];
        for(int i=0; i<num; i++)
            tmp[i]=this->arr[i];
        tmp[num]=nov;
        delete [] this->arr;
        this->arr=tmp;
        num++;
    }
    void izbrishi(const OperativenSistem& os){
        for(int i=0; i<num; i++){
            if(arr[i].ednakviSe(os)){
                OperativenSistem* tmp= new OperativenSistem[num-1];
                int k=0;
                for(int j=0; j<num; j++){
                    if(j!=i){
                        tmp[k]=arr[j];
                        k++;
                    }
                }
                delete [] this->arr;
                this->arr=tmp;
                num--;
                return;
            }
        }
    }
};

int main() {
    char repoName[20];
    cin>>repoName;
    Repozitorium repozitorium=Repozitorium(repoName);
    int brojOperativniSistemi = 0;
    cin>>brojOperativniSistemi;
    char ime[20];
    float verzija;
    int tip;
    float golemina;
    for (int i = 0; i<brojOperativniSistemi; i++){
        cin>>ime;
        cin>>verzija;
        cin>>tip;
        cin>>golemina;
        OperativenSistem os = OperativenSistem(ime, verzija, (Tip)tip, golemina);
        repozitorium.dodadi(os);
    }

    repozitorium.pecatiOperativniSistemi();
    cin>>ime;
    cin>>verzija;
    cin>>tip;
    cin>>golemina;
    OperativenSistem os = OperativenSistem(ime, verzija, (Tip)tip, golemina);
    cout<<"=====Brishenje na operativen sistem====="<<endl;
    repozitorium.izbrishi(os);
    repozitorium.pecatiOperativniSistemi();
    return 0;
}