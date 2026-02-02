#include <iostream>
#include <vector>
#include <string>
#include <fstream>
using namespace std;

// declaring a struct called expenses
 struct expenses{
    int amount;
    string category;
    string description;
 };

void addexpense(vector<expenses> &data, int amount, string cate, string desp){
    data.push_back({amount, cate, desp});
}
void displayvec(vector<expenses> &data){
    for(int i = 0; i< data.size(); i++){
        cout<<data[i].amount<<" "<< data[i].category<<" "<<data[i].description<<endl;
    }
}

// file saving
void filesav(vector<expenses> &data){
    ofstream fp;
    fp.open("random.txt");
    for(expenses e: data){
        fp<<e.amount<<" "<<e.category<<" "<<e.description<<endl;
    }
    fp.close();
}

// file loading
void disfile(vector<expenses> &data){
    ifstream fp;
    data.clear();
    fp.open("random.txt");
    expenses e;
    while(fp>>e.amount>>e.category){
        fp.ignore();
        getline(fp, e.description);
        data.push_back(e);
    }
    displayvec(data);
    fp.close();
}
void delexpense(vector<expenses> &data, int h) {
    data.erase(data.begin() + h);
}

 int main(){
   
    vector<expenses> data;
    int flag = 0;
    int a;
    cout<<"enter 1 to add a expense"<<endl;
    cout<<"enter 2 to delete a expense"<<endl;
    cout<<"enter 3 to save to file"<<endl;
    cout<<"enter 4 to display file content"<<endl;
    cout<<"enter 5 to display the expenses"<<endl;
    while(!flag){
        cin>>a;
        switch(a){
            case 1:{ 
            int amount; string cat; string des;
            cout<<"enter amount, cat, des";
            cin>>amount>>cat;
            cin.ignore();
            getline(cin,des);
            addexpense(data,amount, cat, des);
            break;
            }
            case 2:{
            int h;
            cout<<"which amunt to be deleted"<<endl;
            cin>>h;
            delexpense(data, h);
            break;
            }
            case 3:
            filesav(data);
            break;
            case 4:
            disfile(data);
            break;
            case 5:
            displayvec(data);
            break;
            default: 
            cout<<"we dont have that here sir"<<endl;
        }
        cout<<"want to exit? press 1 else 0";
        cin>>flag;
    }
    return 0;
 }


 