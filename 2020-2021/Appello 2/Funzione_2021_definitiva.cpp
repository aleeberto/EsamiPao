/*
La precedente versione proposta sul Mega ha il seguente errore per quanto riguarda il punto 2.
Il codice è:

  QFrame* f = dynamic_cast<QFrame*>(*it);
        if(f && !dynamic_cast<QSplitter*>(f) && f->heightDefault()<10) 
            ret.push_back(f);

Il problema è che QFrame potrebbe non essere un classe polimorfa e quindi il codice non compila. 
E' obbligatorio effettuare il dynamic_cast su QWidget, la classe base che siamo sicuri sia polimorfa.
E' sufficiente sostituire f con  (*it), quindi: dynamic_cast<QSplitter*>(*it).
Qui propongo un'altra versione.
*/


#include <iostream>
#include <vector>
#include <list>

class QWidget{
public:
    virtual ~QWidget();
    virtual int heightDefault() const;
};

class QFrame : public QWidget{
};

class QLabel : public QFrame{
public:
    void setLineWidth(int);
    void setWordWrap(bool);
};

class QLCDNumber : public QFrame{
public:
    void setDigitCount(int);
};

class QSplitter : public QFrame{
};


using namespace std;



list<QFrame*> fun(vector<QWidget*>& w){
    list<QFrame*> result;
    for(unsigned int i=0; i<w.size(); ++i){
        QLabel* l_ptr= dynamic_cast<QLabel*>(w[i]);
        QLCDNumber* lcd_ptr= dynamic_cast<QLCDNumber*>(w[i]);
        QFrame* f_ptr= dynamic_cast<QFrame*>(w[i]);
        if(l_ptr){ 
            l_ptr->setLineWidth(8); 
            l_ptr->setWordWrap(false);}
        if(lcd_ptr) lcd_ptr->setDigitCount(3);
        if(f_ptr && !dynamic_cast<QSplitter*>(w[i]) && f_ptr->heightDefault()<10) result.push_back(f_ptr);
    }
    return result;
}
