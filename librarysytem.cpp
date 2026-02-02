#include <iostream>
#include <vector>
#include <fstream>
#include <unordered_map>
#include <sstream>
using namespace std;

struct books{
    int id;
    string genre;
    string author;
    string title;
    bool Isissued;
};

void Input(vector<books> &collection){
    ifstream fp;
    fp.open("collection.txt");
    string line;
    while(getline(fp, line)){
        stringstream ss(line);
        books bk;
       string token;
       getline(ss, token, '|');
       bk.id = stoi(token);
       getline(ss, bk.title, '|');  
       getline(ss, bk.genre, '|');
       getline(ss, bk.author, '|');
       getline(ss, token, '|'); 
       bk.Isissued = stoi(token);
        collection.push_back(bk);
    }
}

// displaying the books
void displaycollection(vector<books> &collection){
    cout<<"Book Id  |"<<"  "<<"Title  |"<<"  "<<"Author  |"<<"  "<<"Genre"<<endl;
    for(int i = 0; i<collection.size(); i++){
        cout<<collection[i].id<<"|  "<<collection[i].title<<" | "<<collection[i].author<<"  |"<<collection[i].genre<<endl;
    }
}
void bookbyId(vector<books> &collection, int Id){
    unordered_map<int, int> searchBook;
    for(int i = 0; i<collection.size(); i++){
      int key = collection[i].id;
      int value = i;
        searchBook[key] = value;
    }
    if(searchBook[Id]){
        cout<<"BOOK ID IS"<<Id<<endl;
        cout<<"BOOK TITLE IS"<<collection[searchBook[Id]].title<<endl;
        cout<<"BOOK GENRE IS"<<collection[searchBook[Id]].genre<<endl;
        cout<<"BOOK AUTHOR IS"<<collection[searchBook[Id]].author<<endl;
        if(collection[searchBook[Id]].Isissued){
            cout<<"Book is not available"<<endl;
        }
        else{
            cout<<"Book is available"<<endl;
        }
    }
    else cout<<"wrong input/id"<<endl;
}

// to Issue book
void IssueBook(vector<books> &collection, int Id){
     unordered_map<int, int> searchBook;
    for(int i = 0; i<collection.size(); i++){
      int key = collection[i].id;
      int value = i;
        searchBook[key] = value;
    }
    if(!collection[searchBook[Id]].Isissued){
    collection[searchBook[Id]].Isissued = 1;
    cout<<"Book issued";
    }
    else{
    cout<<"Sorry Book is not available";
    }
}

// RECOMMENDING BOOKS

void recommendation(vector<books> &collection, string genre,unordered_map<string, vector<int>> &genreRec ){
    cout<<"Here are book Id of the same genre if you are interested"<<endl;
    for(auto &pair : genreRec[genre]){
        cout<<pair<<"  ";
    }
}

void returnBook(vector<books> &collection, int Id, unordered_map<string, vector<int>> &genreRec){
        unordered_map<int, int> searchBook;
    for(int i = 0; i<collection.size(); i++){
      int key = collection[i].id;
      int value = i;
        searchBook[key] = value;
    }
    collection[searchBook[Id]].Isissued = 0;
    cout<<"Book returned succesfully"<<endl;
    recommendation(collection, collection[searchBook[Id]].genre, genreRec);
}
int main(){
vector<books> collection;
int choice, flag = 1;
Input(collection);
unordered_map<string, vector<int>> genreRec;
for(int i = 0; i<collection.size(); i++){
    string Genrename = collection[i].genre;
    int BookId = collection[i].id;
    genreRec[Genrename].push_back(BookId);
}
cout<<"hello student what would you like to do?"<<endl;
cout<<"enter 1 for searching up the book by book id and see if it is currently available"<<endl;
cout<<"enter 2 to see all books"<<endl;
cout<<"enter 3 to get a book issued"<<endl;
cout<<"enter 5 to return the book"<<endl;
while(flag){
cin>>choice;
switch(choice){
    case 1:
    {
        int Id;
        cout<<"enter id"<<endl;
        cin>>Id;
    bookbyId(collection, Id);
    break;
    }
    case 2:
    displaycollection(collection);
    break;
   
    case 3:{
         int Id;
        cout<<"enter id"<<endl;
         cin>>Id;
    IssueBook(collection, Id);
    break;
    }
    case 5:{
     int Id;
        cout<<"enter id"<<endl;
         cin>>Id;
    returnBook(collection, Id, genreRec);
    break;
    }


    default:
    cout<<"We dont have that function"<<endl;
}
cout<<"Press 0 to exit or 1 to continue"<<endl;
cin>>flag;
}
}