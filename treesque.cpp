#include <iostream>
#include <vector>
#include <queue>
using namespace std;
// constructing a file
struct file{
    string filename;
    string filetype;
    string data;
    bool readonly;
};
// constructing a folder
struct Directory{
    string name;
    vector<file> files;
    vector<Directory*> subDirs;
};
Directory* createSampleTree() {
    Directory* root = new Directory{"Root"};

    Directory* docs = new Directory{"Documents"};
    Directory* pics = new Directory{"Pictures"};
    Directory* music = new Directory{"Music"};

    // Files in Documents
    docs->files.push_back({"resume", "txt", "My Resume Content", false});
    docs->files.push_back({"notes", "txt", "Study Notes", true});

    // Files in Pictures
    pics->files.push_back({"trip", "jpg", "binarydata", true});

    // Files in Music
    music->files.push_back({"song", "mp3", "la la la", false});
    Directory* post = new Directory{"Post"};

    post->files.push_back({"random","txt","shitooooooo", false});
    // Attach subdirectories to root
    root->subDirs.push_back(docs);
    root->subDirs.push_back(pics);
    root->subDirs.push_back(music);
    docs->subDirs.push_back(post);

    return root;
}


// Printing the whole tree
void printing(Directory* root){
   queue<Directory*> q;
   q.push(root);
   while(!q.empty()){
    Directory* subD = q.front();
    q.pop();
    cout<<"Directory Name:-"<<subD->name<<endl;

    for(auto &f: subD->files){
        cout<<f.filename<<"  ";
    }
    cout<<"\n";
    for(auto *d: subD->subDirs){
        q.push(d);
    }
   }
}
// creating a file/directory
void creatingFile(Directory* root, string name, string directoryName, string type){
    if(root == NULL){
        cout<<"no directory found to store this"<<endl;
    }
        for(auto *subD: root->subDirs){
            if(directoryName == subD->name){
                subD->files.push_back({name, type});
                cout<<"Successfully created\n";
                printing(subD);
            }
        }
}

void creatingDirectory(Directory* root, string name, string directoryName){
       if(root == NULL){
        Directory* newDir = new Directory{name};
        cout<<"Successfully created\n";
        printing(newDir);
    }
    else{
         for(auto *subD: root->subDirs){
             if(directoryName == subD->name){
                Directory* newDir = new Directory{name};
                subD->subDirs.push_back(newDir);
                cout<<"Successfully created\n";
                printing(subD);
             }
         }

    }
}
// searchFile function
file* searchFile(Directory* root, string &name){
    if(root == NULL)
    return NULL;

  for(auto &f : root->files){
    if(f.filename == name){
        cout<<"File found at "<<root->name<<endl;
        return &f;
    }
  }
  for(auto *subD : root->subDirs){
    file* result = searchFile(subD,name);
    if(result!=NULL)
    return result;
  }
  return NULL;

}

// delete a file
void deleteFile(Directory* root, string name){
   if(root ==  NULL) return;
     for (auto it = root->files.begin(); it != root->files.end(); ++it) {
        if ((*it)->filename == name) {
            delete *it;
            root->files.erase(it);     
            return;                    
        }
    }
   for( auto * subD: root->subDirs){
        deleteFile(subD,name);
   }

}


int main(){
   Directory* root = createSampleTree();
    cout<<"__________Program Starting__________"<<endl;
    cout<<"Press 1 to create a file"<<endl;
    cout<<"Press 2 to create a directory"<<endl;
    cout<<"Press 3 to search a file"<<endl;
    cout<<"Press 5 to delete a file"<<endl;
    cout<<"Press 6 to "<<endl;
    cout<<"Press 7 to "<<endl;
    cout<<"Press 8 to "<<endl;
    cout<<"Press 9 to"<<endl;
    cout<<"Press 10 to print the whole directory"<<endl;
    int flag = 1;
    while(flag){
        int choice;
        cin>>choice;
        switch(choice){
            case 1:{
                 string name, directoryName, type;
                cout<<"Enter the name and type"<<endl;
                cin>>name>>type;
                cout<<"Enter what directory you want to create this in\n";
                cin>>directoryName;
                creatingFile(root,name,directoryName, type);
                break;
            }
            case 2:{
                 string name, directoryName;
                cout<<"Enter the name"<<endl;
                cin>>name;
                cout<<"Enter what directory you want to create this in\n";
                cin>>directoryName;
                creatingDirectory(root,name,directoryName);
                break;
            }
            case 3: {
                    string name;
                    cin>>name;
                   file* f = searchFile(root, name);
                    if(f == NULL){
                        cout<<"sorry file not found\n";
                    }
                    else
                    {
                        cout<<f->data<<endl;
                    }
                    break;
            }
            case 10:
                printing(root);
                break;
            default:
            cout<<"wrong choice\n";
        }
        cout<<"press 0 to exit or any other number to continue"<<endl;
        cin>>flag;
    }
}

