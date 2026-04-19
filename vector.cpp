#include<bits/stdc++.h>
using namespace std;
int main()
{
    vector<int> a = {1,2,3,4,5};
    a.push_back(777);
    vector<int>::iterator it = a.begin();
    it+=2;
    a.erase(it);
    for(int i : a){
        cout<< i << " ";
    }
    cout << endl;
    vector<int>::iterator it2 = a.begin();
    it2++;
    a.insert(it2,8);
    for(int i : a){
        cout<< i << " ";
    }
    cout << endl;
    return 0;
}
