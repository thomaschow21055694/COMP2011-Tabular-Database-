/* TODO: Implement the functions for the class BST */
/* Write your code below */




template <typename K, typename V>
vector<V> BST<K, V>::getInorder(Node* node) const{
    vector<V> a= {};
    if(node == nullptr)
    {
        return a;
    }
    if(node->left != nullptr)
    {
        vector<V> left= getInorder(node->left);
        a.insert(a.begin(),left.begin(),left.end());
    }
    a.push_back(node->value);
    if( node->right != nullptr)
    {
        vector<V> right= getInorder(node->right);
        a.insert(a.end(),right.begin(),right.end());
    }

    return a;
    
}

template <typename K, typename V>
vector<V> BST<K, V>::getInorderWithUpperBound(Node* node, const K& upper_bound) const{
    vector <V> a={};
    if(node ==nullptr)
    {
        return a;
    }
    if(node->key >= upper_bound)
    {
        if(node->left != nullptr)
        {
        vector<V> left=getInorderWithUpperBound(node->left,upper_bound);
        a.insert(a.begin(),left.begin(),left.end());
        }
    }
    else
    {
        if(node->left != nullptr)
        {
            vector<V> left=getInorder(node->left);
            a.insert(a.begin(),left.begin(),left.end());
        }
        a.push_back(node->value);
        if(node->right != nullptr)
        {
            vector<V> right=getInorderWithUpperBound(node->right,upper_bound);
            a.insert(a.end(),right.begin(),right.end());
        }
    }
    return a;

}


template <typename K, typename V>
vector<V> BST<K, V>::getInorderWithLowerBound(Node* node, const K& lower_bound) const
{
    vector<V> a={};
    if(node == nullptr)
    {
        return a;
    }
    if(node->key <= lower_bound)
    {
        if(node->right != nullptr)
        {
            vector<V> right= getInorderWithLowerBound(node->right,lower_bound);
            a.insert(a.end(),right.begin(),right.end());
        }
    }
    else
    {
        if(node->left != nullptr)
        {
            vector<V> left = getInorderWithLowerBound(node->left,lower_bound);
            a.insert(a.begin(),left.begin(),left.end());

        }
        a.push_back(node->value);
        if(node->right != nullptr)
        {
            vector<V> right = getInorder(node->right);
            a.insert(a.end(),right.begin(),right.end());
        }
    }
    return a;
}