#include <iostream>
#include <vector>
using namespace std;

template<class Functor>
vector<unsigned int> find_template(const vector<unsigned int>& v, Functor t) {
    vector<unsigned int> r;
    for(auto it = v.begin(); it != v.end(); ++it) if (t(*it)) r.push_back(*it);
    return r;
}

unsigned int find_1(const vector<unsigned int>& v, unsigned int k) {
    vector<unsigned int> w = find_template(v, [v,k] (unsigned int n) { return n <= k; } );
    return w.size();
}

vector<unsigned int> find_2(const vector<unsigned int>& v) {
    return find_template(v, [v] (unsigned int n) { return n < v.size(); } );
}

int main() {
    vector<unsigned int> v1 = {9,8,1,7,3,5,8};
    vector<unsigned int> v2 = {9,6,4,9,4,2,3,8,8};

    cout << find_1(v1,5) << endl; // Dovrebbe stampare 3
    cout << find_1(v2,5) << endl; // Dovrebbe stampare 4

    for(auto i: find_2(v1)) cout << i << ' '; // Dovrebbe stampare 1 3 5
    cout << endl;

    for(auto i: find_2(v2)) cout << i << ' '; // Dovrebbe stampare 6 4 4 2 3 8 8
    cout << endl;

    return 0;
}