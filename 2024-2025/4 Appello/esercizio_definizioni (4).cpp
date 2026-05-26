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
    E& operator=(const E& e){
        if(this != &e){
            A::operator=(e);
            ez = e.ez;
        }
        return *this;
    }
};

class F : public D, public E {
private:
    Z* fz;
public:
    // ridefinizione del costruttore di copia profonda di F
    F(const F& f) : A(f), D(f), E(f), fz(f.fz == nullptr ? nullptr : new Z (*(f.fz))) {}
    // ridefinizione del distruttore profondo di F
    ~F() {delete fz;}
    // definizione del metodo di clonazione di F
    F* clone() const {
        return new F(*this);
    }
};
