#include <iostream>
#include <vector>

struct node{
    int data;
    int ht;
    node* left;
    node* right;
};

//Activity 1
int height(node* T){
    int lh,rh;
    if(T==NULL)
        return 0;
    if(T->left==NULL)
        lh=0;
    else
        lh=1+T->left->ht;
    if(T->right==NULL)
        rh=0;
    else
        rh=1+T->right->ht;
    return (lh>rh)?lh:rh;
}

//Activity 2
node* rotateRight(node* x){
    node* y=x->left;
    x->left=y->right;
    y->right=x;
    x->ht=height(x);
    y->ht=height(y);
    return y;
}

node* rotateLeft(node* x){
    node* y=x->right;
    x->right=y->left;
    y->left=x;
    x->ht=height(x);
    y->ht=height(y);
    return y;
}

//Lab Task 1
node* LL(node* T){
    return rotateRight(T);
}

node* RR(node* T){
    return rotateLeft(T);
}

//Activity 3
node* LR(node* T){
    T->left=rotateLeft(T->left);
    T=rotateRight(T);
    return T;
}

node* RL(node* T){
    T->right=rotateRight(T->right);
    T=rotateLeft(T);
    return T;
}

//Activity 4
int BF(node* T){
    int lh,rh;
    if(T==NULL)
        return 0;
    if(T->left==NULL)
        lh=0;
    else
        lh=1+T->left->ht;
    if(T->right==NULL)
        rh=0;
    else
        rh=1+T->right->ht;
    return lh-rh;
}

//Activity 5
node* insert(node* T,int x){
    if(T==NULL){
        T=new node;
        T->data=x;
        T->left=NULL;
        T->right=NULL;
        T->ht=0;
    }
    else if(x>T->data){
        T->right=insert(T->right,x);
        if(BF(T)==-2){
            if(x>T->right->data)
                T=RR(T);
            else
                T=RL(T);
        }
    }
    else if(x<T->data){
        T->left=insert(T->left,x);
        if(BF(T)==2){
            if(x<T->left->data)
                T=LL(T);
            else
                T=LR(T);
        }
    }
    T->ht=height(T);
    return T;
}

//Activity 6
node* Delete(node* T,int x){
    node* p;
    if(T==NULL)
        return NULL;

    if(x>T->data){
        T->right=Delete(T->right,x);
    }
    else if(x<T->data){
        T->left=Delete(T->left,x);
    }
    else{
        if(T->right!=NULL){
            p=T->right;
            while(p->left!=NULL)
                p=p->left;
            T->data=p->data;
            T->right=Delete(T->right,p->data);
        }
        else{
            p=T->left;
            delete T;
            return p;
        }
    }

    if(BF(T)==2){
        if(BF(T->left)>=0)
            T=LL(T);
        else
            T=LR(T);
    }
    else if(BF(T)==-2){
        if(BF(T->right)<=0)
            T=RR(T);
        else
            T=RL(T);
    }

    T->ht=height(T);
    return T;
}

//Lab Task 2
void levelOrder(node* T){
    if(T==NULL)
        return;

    std::vector<node*> q;
    q.push_back(T);

    int i=0;
    while(i<q.size()){
        node* p=q[i++];
        std::cout<<p->data<<" ";

        if(p->left!=NULL)
            q.push_back(p->left);

        if(p->right!=NULL)
            q.push_back(p->right);
    }
    std::cout<<std::endl;
}

int main(){
    node* root=NULL;
    int n,x;

    std::cout<<"Enter number of nodes: ";
    std::cin>>n;

    std::cout<<"Enter values: ";
    for(int i=0;i<n;i++){
        std::cin>>x;
        root=insert(root,x);
    }

    std::cout<<"Level Order Traversal: ";
    levelOrder(root);

    std::cout<<"Enter value to delete: ";
    std::cin>>x;

    root=Delete(root,x);

    std::cout<<"After Deletion: ";
    levelOrder(root);

    return 0;
}
