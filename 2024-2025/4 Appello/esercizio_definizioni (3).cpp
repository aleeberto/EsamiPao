class Z {
private:
    int z;
};

class A {
private:
    Z az;
};

class C : virtual public A {
    Z cz;
};

class D : public C {
};

class E : virtual public A {
public:
    Z ez;
    // ridefinizione assegnazione standard di E
};

class F : public D, public E {
private:
    Z* fz;
public:
    // ridefinizione del costruttore di copia profonda di F
    F(const F& other) : A(other), D(other), E(other), fz(new Z(*(other.fz))) {} 
    // ridefinizione del distruttore profondo di F
 	~F() {delete fz}
    // definizione del metodo di clonazione di F
    F* clone() const { return new F(*this);}
};
