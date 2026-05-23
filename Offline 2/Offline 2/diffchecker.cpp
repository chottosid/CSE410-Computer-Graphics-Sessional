#include<bits/stdc++.h>

using namespace std;

int main()
{

    vector<double> vals1;
    vector<double> vals2;
    ifstream fin("z_buffer.txt");
    ifstream fin1("Test Cases\\3\\z_buffer.txt");
    double x;
    while(fin >> x) {
        vals1.push_back(x);
    }
    while(fin1 >> x) {
        vals2.push_back(x);
    }
    cout<<"Size of vals1: " << vals1.size() << endl;
    cout<<"Size of vals2: " << vals2.size() << endl;
}