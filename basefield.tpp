/* TODO: Implement the functions for the subclasses of BaseField */
/* Write your code below */

// MY IMPLEMENTATION
template <typename T>
void PrimitiveField<T>::handleAddEntryToIndexTree(BaseBST* index_tree, Entry* entry) const
{
    BST<T, HashTable<Entry*>>* BST_cast =dynamic_cast <BST<T, HashTable<Entry*>>*>(index_tree);

    //check if the hash table exist
    HashTable<Entry*>* ht=BST_cast->get(value);
    if(ht == nullptr)
    {
        HashTable<Entry*> new_ht;
        new_ht.insert(entry);
        BST_cast->insert(value,new_ht);
    }
    else
    {
        ht->insert(entry);
    }
}

template <typename T>
void ListField<T>::handleAddEntryToIndexTree(BaseBST* index_tree, Entry* entry) const
{
    BST<T, HashTable<Entry*>>* BST_cast =dynamic_cast <BST<T, HashTable<Entry*>>*>(index_tree);

    //check if the list are empty
    if(values.empty() == true)
    {
        return;
    }

    //iterate through the vector
    for( int i=0;i<values.size();i++)
    {
        //check if the table exist
        HashTable<Entry*>* ht=BST_cast->get(values[i]);
        if(ht == nullptr)
        {
            HashTable<Entry*> new_ht;
            new_ht.insert(entry);
            BST_cast->insert(values[i],new_ht);
        }
        else
        {
            ht->insert(entry);
        }
    }
}