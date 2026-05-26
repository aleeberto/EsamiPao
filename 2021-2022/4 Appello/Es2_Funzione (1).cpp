using namespace std;
#include <iostream>
#include <fstream>
#include <vector>

vector<fstream*> Fun (const vector<const ios*>& v){
    vector<fstream*> result;
    for(vector<const ios*>::const_iterator cit=v.begin(); cit!=v.end(); cit++){
        if(dynamic_cast<const iostream*>(*cit)){
            iostream* ios= static_cast<iostream*>(const_cast<ios*>(*cit));
            if(ios->tellg() > ios->tellp()){
                ios->setstate(2);
            }
        }
        if(dynamic_cast<const fstream*>(*cit)){
            fstream* f = static_cast<fstream*>(const_cast<ios*>(*cit));
            if(f->rdstate() == 0 && f->is_open()){
                f->close();
                result.push_back(f);
            }
        }
    }
    if(result.size()== 0){
        throw std::exception;
    }
    return result;
}

int main(){

}