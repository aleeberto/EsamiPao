#include <iostream>
#include <vector>
#include <list>
#include <sstream>
#include <fstream>
#include <typeinfo>

using namespace std;

template <class T, class U>
list<istream*> Fun(vector<istream*>& v, vector<const T*>& w, const U& u) {
    if (v.size() != w.size()) throw std::string("invalid input");

    std::list<istream*> result;
    for(unsigned int i=v.size()-1; i>=0; --i) {
        if(typeid(T) == typeid(U)) w[i] = &u;

        auto pw = dynamic_cast<iostream*>(const_cast<T*>(w[i]));
        if(pw && !(pw->eof()) && typeid(w[i]) != typeid(const T*)) result.push_back(pw);

        if(dynamic_cast<ifstream*>(v[i]) && v[i]->good() && w[i] != nullptr && typeid(*w[i]) == typeid(U)){
            result.push_back(v[i]);
            v.erase(v.begin() + i); w.erase(w.begin() + i);
        }
    }
    return result;
}