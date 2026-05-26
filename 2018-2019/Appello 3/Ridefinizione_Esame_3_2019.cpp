    class Z {
    public:
    Z(int x = 0) {}
    };


    class B {
    private:
    Z bz;
    };

    class C: virtual public B {
    private:
    Z cz;
    };

    class D: public C {

    };

    class E: virtual public B { 
    public: Z ez;
    };

    class F: public D, public E {
    private:
    Z* pz;
    public:
    // ridefinizione del costruttore di copia di F che di comporta come quello implicito standard
    F(const F& f): B(f), D(f), E(f), pz(f.pz) {}
    };

    // La versione precedente è sbagliata in quanto manca l'invocazione a B che è la classe base virtuale.
    // Per lo standard, la responsabilità della costruzione di una base virtuale,
    // sia di copia che normale, ricade sulla classe più derivata che in questo caso è proprio F
    // Mancando questa invocazione, lo standard che se si è ridefinito un costruttore di copia 
    // ma non si è sono invocati tutti i costruttori di copia dei sottooggetti le invocazioni 
    // ai costruttori dei sottooggetti mancanti saranno di DEFAULT e non di copia.
    // In questo caso dunque viene fatta una chiamata al costruttore di default, ma questo 
    // non è il comportamento standard, quindi la risposta è sbagliata