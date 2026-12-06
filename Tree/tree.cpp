#include <iostream>

struct BST {
    int data;
    BST* left;
    BST* right;
    BST(int v):data(v), left(nullptr), right(nullptr){}
};
BST* root=nullptr;

// Activity 1
void insertIter(int a){
    BST* curr = new BST(a);
    if(root== nullptr){
        root=curr;
    return;
   }
    BST *p=root, *q=nullptr;
    while(p!=nullptr){
        q=p;
        if(a>q->data)
        p=p->right;
        else
            p = p->left;
    }
    if(a>q->data)
      q->right=curr;
    else
        q->left=curr;
}

// Activity 3
BST* insertRec(BST* node,int a){
    if(node == nullptr)
        return new BST(a);
    if(a>node->data)
    node->right=insertRec(node->right,a);
    else
    node->left=insertRec(node->left,a);

    return node;
}

//Activity 2
void Inorder(BST* n){
     if(n){
       Inorder(n->left);
       std::cout<<n->data <<" > ";
       Inorder(n->right);
      }
    }
void Preorder(BST* n){
    if(n){
      std::cout << n->data<<" > ";
      Preorder(n->left);
      Preorder(n->right);
    }
  }
void Postorder(BST* n){
    if(n){
      Postorder(n->left);
    Postorder(n->right);
    std::cout << n->data <<" > ";
   }
  }

//Activity 4
BST* search(int key){
    BST* p = root;
    while(p!= nullptr && p->data!=key){
        if(key>p->data)
         p = p->right;
        else
            p = p->left;
    }
    return p;
}
int searchComparisons(int key){
    int c=0;
    BST* p =root;
    while(p!=nullptr){
        c++;
        if(key==p->data)
            return c;
        p=(key > p->data)?p->right:p->left;
    }
    return -c;
}

//Activity 5
BST* findMin(){
    if(root==nullptr) return nullptr;
    BST* p = root;
    while(p->left != nullptr)
        p=p->left;
    return p;
}
BST* findMax(){
    if(root==nullptr)
     return nullptr;
    BST* p = root;
    while(p->right != nullptr)
        p = p->right;
    return p;
}

//Activity 6
int countNodes=0, addNodes=0;
void sumCount(BST* s){
    if(s != nullptr){
        countNodes++;
        addNodes += s->data;
        sumCount(s->left);
        sumCount(s->right);
    }
}

//Lab Task 1
void PreorderNRL(BST* n){
    if(n){
      std::cout<<n->data<<" > ";
      PreorderNRL(n->right);
      PreorderNRL(n->left);
    }
   }

void PostorderRLN(BST* n){
    if(n){
      PostorderRLN(n->right);
      PostorderRLN(n->left);
      std::cout << n->data<<" > ";
    }
  }
void InorderRNL(BST* n){
    if(n){
      InorderRNL(n->right);
      std::cout << n->data << " > ";
      InorderRNL(n->left);
    }
  }

//Lab Task 2
int leaves(BST* n){
    if(n==nullptr)
        return 0;
    if(n->left==nullptr && n->right==nullptr){
        std::cout<<n->data<<" ";
        return 1;
    }
    return leaves(n->left)+leaves(n->right);
}


 //Lab Task 3
BST* bstDeletion(BST* node, int key){
    if(node==nullptr)
        return nullptr;

    if(key<node->data){
        node->left=bstDeletion(node->left,key);
    }
    else if(key>node->data){
        node->right=bstDeletion(node->right,key);
    }
    else{
        if(node->left==nullptr && node->right==nullptr){
            delete node;
            return nullptr;
        }
        if(node->left==nullptr){
            BST* temp=node->right;
            delete node;
            return temp;
        }
        if(node->right==nullptr){
            BST* temp=node->left;
            delete node;
            return temp;
        }
        BST* successor=node->right;
        while(successor->left!=nullptr){
            successor=successor->left;
        }
        node->data=successor->data;
        node->right=bstDeletion(node->right,successor->data);
    }
    return node;
}

void destroy(BST* n){
     if(n){
        destroy(n->left);
     destroy(n->right);
     delete n;
    }
 }

int main(){
    int vals[]={50,30,70,20,40,60,80,65};
    for(int v : vals)
        insertIter(v);
    BST* r2=nullptr;

    for(int v:vals)
    r2=insertRec(r2,v);

    std::cout <<"Inorder   : ";
    Inorder(root);
    std::cout << "\n";

    std::cout <<"Preorder  : ";
    Preorder(root);
    std::cout << "\n";

    std::cout <<"Postorder : ";
    Postorder(root);
    std::cout << "\n";

    std::cout <<"Recursive-built inorder: ";
    Inorder(r2);
    std::cout << "\n\n";

    std::cout <<"search(60) found? "<<(search(60)!= nullptr)<<", comparisons=" <<searchComparisons(60)<<"\n";
    std::cout <<"search(99) found? "<<(search(99)!= nullptr)<<", comparisons=" <<searchComparisons(99)<<"\n";
    std::cout <<"min=" << findMin()->data << " max=" << findMax()->data << "\n";
    sumCount(root);
    std::cout << "count="<<countNodes<<" sum="<<addNodes<<"\n\n";

    std::cout << "Pre Order : ";
    PreorderNRL(root);
    std::cout << "\n";

    std::cout << "Post Order: ";
    PostorderRLN(root);
    std::cout << "\n";

    std::cout << "In Order  : ";
    InorderRNL(root);
    std::cout << "\n";

    std::cout << "Leaves: ";
    int l = leaves(root);
    std::cout << "-> count=" << l << "\n\n";

  // Lab Task 3: BST Deletion

   std::cout << "\nBefore Deletion: ";
   Inorder(root);

   root = bstDeletion(root, 70);
   std::cout << "\nAfter deleting 70: ";
   Inorder(root);

   std::cout << "\n";

    destroy(root); destroy(r2);
    return 0;
}

