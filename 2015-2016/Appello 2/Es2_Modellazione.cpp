#include <iostream>
#include <vector>
#include <string>

using namespace std;

class Empty{
    private:
    string msg;
    public:
    Empty(string s = "Empty") : msg(s) {}
};

template <class T>
class Array{
    private:
        int dim;
        int cap;
        T* arr;
    public:
        Array(int k = 0, const T& t = T()) : dim(k), cap(k*2), arr(new T[k*2]){
            for(int i = 0; i < k; i++){
                arr[i] = t;
            }
        }

        Array(const Array& a) : dim(a.dim), cap(a.cap), arr(new T[a.cap]){
            for(int i = 0; i < dim; i++){
                arr[i] = a.arr[i];
            }
        }

        Array& operator=(const Array& a){
            if(this != &a){
                if(cap != a.cap){
                    delete[] arr;
                    arr = new T[a.cap];
                    cap = a.cap;
                }
                dim = a.dim;
                for(int i = 0; i < dim; i++){
                    arr[i] = a.arr[i];
                }
            }
            return *this;
        }

        ~Array(){
            delete[] arr;
        }

        void pushBack(const T& t){
            if(dim == cap){
                T* tmp = new T[cap*2];
                for(int i = 0; i < dim; i++){
                    tmp[i] = arr[i];
                }
                delete[] arr;
                arr = tmp;
                cap *= 2;
            }
            arr[dim] = t;
            dim++;
        }

        T popBack(){
            if(dim == 0){
                throw Empty("Error: array is empty");
            }
            dim--;
            return arr[dim];
        }

        friend ostream& operator<<(ostream& os, const Array& a){
            for(int i = 0; i < a.dim; i++){
                os << a.arr[i] << " ";
            }
            return os;
        }
};