#include <iostream>

using namespace std;

class Q {
    public:
        Q() { cout << " Q "; }
        virtual ~Q() { cout << " ~Q "; }
        Q(const Q&) { cout << " Qc "; }
        virtual Q* a() { cout << " Q::a "; return this; }
        void b() { cout << " Q::b "; a(); }
};

class R : public virtual Q {
    public:
        R() { cout << " R "; }
        ~R() { cout << " ~R "; }
        virtual R* a() { cout << " R::a "; c(); return this; }
        virtual void c() { cout << " R::c "; }
        void d() { cout << " R::d "; b(); }
};

class T : public virtual R {
    public:
        T() { cout << " T "; }
        ~T() { cout << " ~T "; }
        virtual void c() { cout << " T::c "; }
        R* a() { cout << " T::a "; return this; }
        void d() const { cout << " T::d "; d(); }
};

class S : public virtual R {
    public:
        S() { cout << " S "; }
        ~S() { cout << " ~S "; }
        void c() const { cout << " S::c "; }
        void d() { cout << " S::d "; a(); c(); }
        virtual Q* e() { cout << " S::e "; return this; }
};

class U : public S, public T {
    public:
        U() { cout << " U() "; }
        ~U() { cout << " ~U "; }
        U(const U&) { cout << " Uc "; }
        void c() override { cout << " U::c "; }
        U* a() { cout << " U::a "; return this; }
        void d() { cout << " U::d "; c(); a(); }
        T* e() final { cout << " U::e "; return this; }
};

Q* p1 = new U(); R* p2 = new S(); Q* p3 = new T();
R* p4 = new U(); const Q* p5 = new T();
const R* p6 = new U(); const U* p7 = new U();

main(){
    cout << "\nSTAMPE\n" << endl;
    cout << "1) (p1->a())->b(); --> ";
    (p1->a())->b();
    cout << "" << endl;
    cout << "2)(dynamic_cast<U*>(p1->a()))->c(); --> ";
    (dynamic_cast<U*>(p1->a()))->c();
    cout << "" << endl;
    cout << "3)p2->d(); --> ";
    p2->d();
    cout << "" << endl;
    cout << "4)(p2->a())->c(); --> ";
    (p2->a())->c();
    cout << "" << endl;
    cout << "5)p3->b(); --> ";
    p3->b();
    cout << "" << endl;
    cout << "6)p4->b(); --> ";
    p4->b();
    cout << "" << endl;
    cout << "7)((dynamic_cast<T*>(p4))->a())->d(); --> ";
    ((dynamic_cast<T*>(p4))->a())->d();
    cout << "" << endl;
    cout << "8)(dynamic_cast<const U*>(p5))->a(); --> NON COMPILA" << endl;
    //(dynamic_cast<const U*>(p5))->a();
    cout << "9)dynamic_cast<R*>(const_cast<Q*>(p5))->d(); --> ";
    dynamic_cast<R*>(const_cast<Q*>(p5))->d();
    cout << "" << endl;
    cout << "10)(dynamic_cast<U*>(const_cast<R*>(p6)))->d(); --> ";
    (dynamic_cast<U*>(const_cast<R*>(p6)))->d();
    cout << "" << endl;
    cout << "11)new U(*p7); --> ";
    new U(*p7);
    cout << "" << endl;
    cout << "12)delete p5; --> ";
    delete p5;
    cout << "" << endl;
    cout << "13)delete p4; --> ";
    delete p4;
    cout << "" << endl;
}