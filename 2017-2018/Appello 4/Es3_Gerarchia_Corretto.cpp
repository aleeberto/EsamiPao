/* 
Definire un'unica gerarchia di classi che includa:

1) una classe base polimorfa A alla radice della gerarchia
2) una classe derivata astratta B
3) una sottoclasse C di B che sia concreta
4) una classe D che non permetta la costruzione pubblica
dei suoi oggetti, ma solamente la costruzione di oggetti di D
che siano sottooggetti
5)una classe E derivata direttamente da D e con l'assegnazione ridefinita
pubblicamente con comportamento identico a quello dell'assegnazione standard di E.*/
#include <iostream>

class A{
    public:
    virtual ~A();
};

class B: public A{
	virtual void method=0;
};

class C: public B{
    public:
    virtual void method(){
        std::cout<<"Hello";
    }
};

class D{
    private:
    int num;
    protected:
    D(int n): num(n) {}
};

class E: virtual public D{
    private:
    int number;
    public:
    E& operator=(const E& e){
        if(this != &e){
            D::operator=(e);
            number=e.number;
        }
        return *this;
    }
};