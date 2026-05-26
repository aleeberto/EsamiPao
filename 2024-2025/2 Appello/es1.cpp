#include <iostream>
#include <typeinfo>

using namespace std;

class A {
public:
    virtual ~A() = default;
};

class B : virtual public A {
public:
    B() = default;
};

class C : public B {};

class D : virtual public A {
public:
    D() = default;
};

class E : public C, public D {};

char F(const A& x, B* y) {

    B* p = const_cast<B*>(dynamic_cast<const B*>(&x));
    auto q = dynamic_cast<const C*>(&x);

    if (dynamic_cast<E*>(y)) {
        if (p || q) return '1';
        else return '2';
    }

    if (dynamic_cast<C*>(y)) return '3';
    if (q) return '4';
    if (p && typeid(*p) != typeid(D)) return '5';
    return '6';
}

int main() {
    B b;
    C c;
    D d;
    E e;

    cout << F(d,&b); // 6
    cout << F(b,&b); // 5
    cout << F(c,&b); // 4
    cout << F(e,&b); // 4
    // cout << F(a,&b); // 3
    cout << " "; // Errore mio
    cout << F(c,&c); // 3
    cout << F(d,&c); // 3
    cout << F(d,&e); // 2
    cout << F(b,&e); // 1
    cout << F(c,&e); // 1


    return 0;
}