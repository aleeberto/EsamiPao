class B {
public:
    virtual void f() const { cout << "B::f() "; }
};

class C : virtual public B {
public:
    virtual void f() const { cout << "C::f() "; }
};

class D : virtual public B {
public:
    virtual void g() const { cout << "D::g() "; }
    virtual void h() const { cout << "D::h() "; }
};

class E : public D {
public:
    virtual void f() const { cout << "E::f() "; }
    virtual void h() const { cout << "E::h() "; }
};

class F : public C, public E {
public:
    virtual void g() const { cout << "F::g() "; }
    virtual void f() const { cout << "F::f() "; }
}

void fun(const vector<const B*>& v) {
    auto it = v.begin(); decltype(it) it2; D* p;
    for (int i = 1; it != v.end(); ++i, ++it) {
        (*it)->f(); 
		it2 = it + 1;
        if (it2!= v.end && typeid(**it) != typeid(**it2) (*it2)->f();
        p = const_cast<E*> (dynamic_cast<const E*>(*it));
        if(p) (static_cast<E*>(p)->g(); p->h();)
        std::cout << " ** " << i << endl;
    }
  }
};

int main() {
B* pb = new D; C* pc = new C; D* pd = new F;E* pe = new E; F* pf = new F;
vector <const B*> v = {pd, pc, pc, pe, pd, pb, pf, pf, pe, pd, pe, pb, pe};
fun(v);
}

//OUTPUT COMPLETO 
/* 
F::f() C::f() F::g() E::h()  
C::f()  
C::f() E::f()  
E::f() F::f() D::g() E::h()  
F::f() B::f() F::g() E::h()  
B::f() F::f()  
F::f() F::g() E::h()  
F::f() E::f() F::g() E::h()  
E::f() F::f() D::g() E::h()  
F::f() E::f() F::g() E::h()  
E::f() B::f() D::g() E::h()  
B::f() E::f()  
E::f() D::g() E::h()  */