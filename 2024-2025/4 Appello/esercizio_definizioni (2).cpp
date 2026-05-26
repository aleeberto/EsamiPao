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
    // ridefinizione del distruttore profondo di F
    // definizione del metodo di clonazione di F
};
