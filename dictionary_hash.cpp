#include <iostream>

using namespace std;

class Node{
    public:
    string key;
    string value;
    Node* next;

    Node(string k , string v){
        key=k;
        value=v;
        next=nullptr;
    }
      

};


class Dictioanry{
    Node* arr[10];

    public:

    Dictioanry(){
        for(int i = 0 ; i <10 ; i++){
            arr[i]=nullptr;


        }


    }

    int hashfucntion(string k){
        int sum=0;
        for(char c:k ){
            sum=sum+c*31;
        }
        return sum%10;

    }

    void insertPair(string key , string value){

        int index = hashfucntion(key);
        Node* current = arr[index];

        if(current == nullptr){
            arr[index] = new Node(key, value);
            return;
        }


        while(current != nullptr){
        if(current->key == key){ 
            current->value = value;
             return; }
        current = current->next;
    }

    Node* newNode = new Node(key, value);
    newNode->next = arr[index];
    arr[index] = newNode;
    }



    string search(string key){
        int index = hashfucntion(key);
        Node* current = arr[index];

        while(current-> next != nullptr && current->key != key){
            current=current-> next;
        }

        if(current -> key != key){

            return "not found";
        }

        return current-> value;


    }

    void removeKey(string key){
        int index = hashfucntion(key);
        Node* current = arr[index];
        Node* prev = nullptr;

        while(current-> next != nullptr && current->key != key){
            prev= current;
            current=current->next;
           
        }

          if(current -> key != key|| current == nullptr){
            cout<< "not found";
            return ;
        }

        prev->next=current->next;
        delete current;
        

    }



};

int main(){

    Dictioanry d;
    d.insertPair("Eyad","123");
    d.insertPair("Eya","1239");
    d.insertPair("dayE","1");


    cout<<d.search("Eyad")<<endl;
    d.removeKey("Eyad");
    cout<<d.search("Eyad");






    return 0;
}