#include <iostream>
#include <vector>
using namespace std;


class Node{

    public :
    int data;
    Node* left=nullptr;
    Node* right=nullptr;

    Node(int d){
        data=d;
        left=right=nullptr;

    }

};
class Tree{
    public:
    Node* root = nullptr;

    Tree(Node* r){
        root = r;
    }


    Node * addNode(int n , Node* root){
        if(root == nullptr){
            return new Node(n);
        }

        if(n  > root->data){
            root -> right = addNode(n , root-> right);
        }

         else if(n < root->data){
            root -> left = addNode(n , root-> left);
        }

        return root;
    }

    Node*  predecssor(Node* n){
        
        while(n->right != nullptr){
            n = n->right;
        }

        return n;
    }

     Node * removeNode(int n , Node* root){

        if(root == nullptr){
            return nullptr;
        }
        if(n  > root->data){
            root -> right = removeNode(n , root-> right);
        }

        else if(n < root->data){
            root -> left = removeNode(n , root-> left);
        }
        else{
            if(root->left == nullptr && root->right == nullptr ){
                delete root;
                return nullptr;

            }
            else if(root->right == nullptr){
                Node *temp = root->left;
                delete root; 
                return temp;

            }else if(root->left == nullptr){
                Node *temp = root->right;
                delete root; 
                return temp;
            }else{
                Node* temp = predecssor(root-> left);
                root->data = temp->data;
                root->left =removeNode(temp->data, root->left);

            }
            

        }
        return root;
     }
    

};

class Queue {
private:
    Node* arr[100];
    int frontIndex;
    int rear;
    int count;

    Queue(const Queue&) = delete;
    Queue& operator=(const Queue&) = delete;

public:

    Queue() {
        frontIndex = 0;
        rear = 0;
        count = 0;
    }

    void enqueue(Node* node) {

        if (count == 100)
            throw runtime_error("Queue is full");

        arr[rear] = node;

        rear = (rear + 1) % 100;

        count++;
    }

    
    Node* dequeue() {

        if (empty())
            throw runtime_error("Queue is empty");

        Node* temp = arr[frontIndex];

        frontIndex = (frontIndex + 1) % 100;

        count--;

        return temp;
    }
    Node* front() {

        if (empty())
            throw runtime_error("Queue is empty");

        return arr[frontIndex];
    }

    bool empty() {
        return count == 0;
    }

    int size() {
        return count;
    }

    void clear() {
        frontIndex = 0;
        rear = 0;
        count = 0;
    }
};


int Bfs(Tree t){
    int height=0;
    Queue q;

    if(t.root == nullptr){
        return 0;
    }
    q.enqueue(t.root);

    while(!q.empty()){
       
        int levelSize = q.size();
        for (int i = 0; i < levelSize; i++) {

            Node* current = q.dequeue();

            if (current->left != nullptr)
                q.enqueue(current->left);

            if (current->right != nullptr)
                q.enqueue(current->right);
        }

        height++;
    }

    return height;

    
}

int Dfs(Node* n){
    if (n == nullptr){
        return 0;

    }


    int leftHeight = Dfs(n->left);
    int rightHeight = Dfs(n->right);

    if(leftHeight > rightHeight){

        return 1+leftHeight;
    }else{
        return 1+rightHeight;
    }
    

}



int main(){

    Node root(3);

    Tree t1(&root);
    t1.addNode(10,&root);
    t1.addNode(-2,&root);
    t1.addNode(5,&root);
    t1.addNode(0,&root);
    t1.addNode(77,&root);
    t1.addNode(12,&root);
    t1.addNode(-5,&root);
     t1.addNode(-7,&root);

    cout<<"height of tree is "<<Bfs(t1)<<endl;
    cout<<"height of tree is "<<Dfs(t1.root);


    return 0;
}