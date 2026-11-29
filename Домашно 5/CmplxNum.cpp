#include <iostream>
#include <cmath>
using namespace std;

struct CmplxNum{
private:
    float Re;
    float Im;
public:
    CmplxNum(float Re=0, float Im=0): Re(Re), Im(Im) {}

    float getRe(){
        return this->Re;
    }
    float getIm(){
        return this->Im;
    }
    void setRe(float Re){
        this->Re=Re;
    }
    void setIm(float Im){
        this->Im=Im;
    }

    CmplxNum operator+(const CmplxNum& other){
        CmplxNum res;
        res.Re=this->Re+other.Re;
        res.Im=this->Im+other.Im;
        return res;
    }
    CmplxNum operator-(const CmplxNum& other){
        CmplxNum res;
        res.Re=this->Re-other.Re;
        res.Im=this->Im-other.Im;
        return res;
    }
    CmplxNum operator*(const CmplxNum& other){
        CmplxNum res;
        res.Re=(this->Re*other.Re)-(this->Im*other.Im);
        res.Im=(this->Re*other.Im)+(this->Im*other.Re);
        return res;
    }
    CmplxNum operator/(const CmplxNum& other){
        CmplxNum res;
        res.Re=((this->Re*other.Re)+(this->Im*other.Im))/((other.Re*other.Re)+(other.Im*other.Im));
        res.Im=((this->Im*other.Re)-(this->Re*other.Im))/((other.Re*other.Re)+(other.Im*other.Im));
        return res;
    }
    float operator~(){
        return sqrt(this->Re*this->Re+this->Im*this->Im);
    }
    CmplxNum operator+=(const CmplxNum& other){
        *this=*this+other;
        return *this;
    }
    CmplxNum operator-=(const CmplxNum& other){
        *this=*this-other;
        return *this;
    }
    CmplxNum operator*=(const CmplxNum& other){
        *this=*this*other;
        return *this;
    }
    CmplxNum operator/=(const CmplxNum& other){
        *this=*this/other;
        return *this;
    }
    bool operator==(const CmplxNum& other){
        if(this->Re==other.Re && this->Im==other.Im)
            return true;
        else
            return false;
    }
    bool operator!=(const CmplxNum& other){
        if(this->Re!=other.Re || this->Im!=other.Im)
            return true;
        else
            return false;
    }
    CmplxNum operator++(){
        this->Re++;
        return *this;
    }
    CmplxNum operator++(int){
        CmplxNum t=*this;
        this->Re++;
        return t;
    }
    CmplxNum operator--(){
        this->Re--;
        return *this;
    }
    CmplxNum operator--(int){
        CmplxNum t=*this;
        this->Re--;
        return t;
    }

    void print(){
        if(this->Im>=0)
            std::cout << this->Re << '+' << this->Im << "i\n";
        else
            std::cout << this->Re << this->Im << "i\n";
    }
};
ostream& operator<<(ostream& out, CmplxNum& z){
    out << z.getRe() << (z.getIm()>=0 ? "+" : "") << z.getIm() << 'i';  
    return out;
}
istream& operator>>(istream& in, CmplxNum& z){
    float Re, Im;
    in >> Re >> Im;
    z.setRe(Re);
    z.setIm(Im);
    return in;
}

int main(){
    CmplxNum z1(2, 3), z2(1, 5), z3, z;
    z3=z1+z2;
    z3.print();
    z3=z1-z2;
    z3.print();
    z3=z1*z2;
    z3.print();
    z3=z1/z2;
    z3.print();
    std::cout << ~z1 << '\n';
    cout << z1 << '\n';
    cin >> z;
    if(z==z1)
        cout << "ISTI";
    else
        cout << "RAZLICNI";
    cout << '\n';
    if(z!=z1)
        cout << "RAZLICNI";
    else
        cout << "ISTI";
    cout << '\n' << z << '\n';
    z+=z1;
    z1-=z2;
    cout << z << " " << z1 << '\n';
    z*=z1;
    z1/=z2;
    cout << z << " " << z1 << '\n';
    z1=z++;
    cout << z1 << '\n';
    z1=++z;
    cout << z1 << '\n';
    z1=z--;
    cout << z1 << '\n';
    z1=--z;
    cout << z1 << '\n';

    return 0;
}