#include <iostream>
#include <cstring>
using namespace std;
class Gitara{
private:
    char srbroj[25];
    int cena;
    int godina;
    char tip[40];
    void _cpy(const Gitara& drgitara){
        this->cena=drgitara.cena;
        this->godina=drgitara.godina;
        strcpy(this->srbroj, drgitara.srbroj);
        strcpy(this->tip, drgitara.tip);
    }
public:
    Gitara(const char *srbroj="", const int cena=0, const int godina=0, const char *tip=""){
        strcpy(this->srbroj, srbroj);
        this->cena=cena;
        this->godina=godina;
        strcpy(this->tip, tip);
    }
    Gitara(const Gitara& drgitara){
        _cpy(drgitara);
    }
    ~Gitara(){}
    Gitara& operator=(const Gitara& drgitara){
        if(this!=&drgitara)
            _cpy(drgitara);
        return *this;
    }
    int getCena(){
        return this->cena;
    }
    int getGodina(){
        return this->godina;
    }
    bool daliIsti(const Gitara& drsrbr){
        if(strcmp(this->srbroj, drsrbr.srbroj)==0)
            return true;
        else
            return false;
    }
    friend ostream& operator<<(ostream& os, const Gitara& drgitara){
        os << drgitara.srbroj << " " << drgitara.tip << " " << drgitara.cena << '\n';
        return os;
    }
    void pecati(){
        cout << *this;
    }
};
class Magacin{
    char ime[30];
    char lokacija[60];
    Gitara *gitari;
    int num;
    int godina;
    void _cpy(const Magacin& mag){
        strcpy(this->ime, mag.ime);
        strcpy(this->lokacija, mag.lokacija);
        delete [] this->gitari;
        this->gitari=new Gitara[mag.num];
        for(int i=0; i<mag.num; i++){
            this->gitari[i]=mag.gitari[i];
        }
        this->num=mag.num;
    }
public:
    Magacin(const char *ime="", const char *lokacija="", const int godina=0){
        strcpy(this->ime, ime);
        strcpy(this->lokacija, lokacija);
        this->godina=godina;
        gitari=nullptr;
        num=0;
    }
    Magacin(const Magacin& mag){
        _cpy(mag);
    }
    ~Magacin(){
        delete [] this->gitari;
    }
    Magacin& operator=(const Magacin& mag){
        if(this!=&mag)
            _cpy(mag);
        return *this;
    }
    double vrednost(){
        double vkupno=0;
        for(int i=0; i<this->num; i++){
            vkupno+=gitari[i].getCena();
        }
        return vkupno;
    }
    void dodadi(const Gitara& gitara){
        Gitara *tmp= new Gitara[num+1];
        for(int i=0; i<num; i++)
            tmp[i]=this->gitari[i];
        tmp[num]=gitara;
        delete [] this->gitari;
        this->gitari=tmp;
    }
    void prodadi(const Gitara& gitara){
        for(int i=0; i<num; i++){
            if(gitari[i].daliIsti(gitara)){
                Gitara *tmp= new Gitara[num-1];
                int k=0;
                for(int j=0; j<num; j++){
                    if(j!=i){
                        tmp[k]=gitari[j];
                        k++;
                    }
                }
                delete [] this->gitari;
                this->gitari=tmp;
                i--;
                this->num--;
            }
        }
    }
    void pecati(bool daliNovi){
        cout << this->ime << " " << this->lokacija << '\n';
        if(daliNovi){
            for(int i=0; i<num; i++){
                if(gitari[i].getGodina()>this->godina)
                    cout << gitari[i] << '\n';
            }
        }
        else{
            for(int i=0; i<num; i++){
                cout << gitari[i] << '\n';
            }
        }
    }
};

int main(){


    return 0;
}