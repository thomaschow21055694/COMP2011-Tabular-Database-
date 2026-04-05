/* TODO: Implement the functions for the class Table and Table::Filter */
/* Write your code below */

//my implementation

template <typename T>
void Table::addPrimitiveColumn(string name, const T& default_value)
{
    // add the defalut value to the tree first
    PrimitiveField<T>* m_defaultField = new PrimitiveField<T>(name, default_value);
    default_fields.insert(name,m_defaultField);

    //insert new index tree
    index_trees.insert(name,new BST<T, HashTable<Entry*>>);

}

template <typename T>
void Table::addListColumn(string name, const vector<T>& default_value)
{
    // add the defalut value to the tree first
    ListField<T>* m_defaultField = new ListField<T>(name, default_value);
    default_fields.insert(name,m_defaultField);

    // INSERT NEW index tree
    index_trees.insert(name,new BST<T, HashTable<Entry*>>);

}


void Table::addEntry(const Entry& entry)
{
    Entry* temp=new Entry(entry);
    entries.insert(temp);

    // add each field data of the entry to the index_tree
    BST<string, BaseField*> acessor=temp->getFields();
    vector<BaseField*> defaultFieldVal = default_fields.getInorder();
    for(int i=0;i<defaultFieldVal.size();i++)
    {
        string fieldName= defaultFieldVal[i]->getName();
        BaseField** fieldData= acessor.get(fieldName);
        if(fieldData == nullptr)
        {
            // this entry doesn't have the value of this field
            continue;
        }

        BaseBST** indexTree=index_trees.get(fieldName);
        BaseField* der_fieldData=*fieldData;
        der_fieldData->handleAddEntryToIndexTree(*indexTree,temp);

    }

}

Table& Table::operator=(const Table& other)
{
    if(this != &other)
    {
    //delete
    vector<Entry*> entries_vec=entries.to_vector();
    for(int i=0;i<entries_vec.size();i++)
    {
        delete entries_vec[i];
    }
    vector<BaseField*> defF_v= default_fields.getInorder();
    for( int i=0;i<defF_v.size();i++)
    {
        delete defF_v[i];
    }
    vector<BaseBST*> IT_v=index_trees.getInorder();
    for(int i=0;i<IT_v.size();i++)
    {
        delete IT_v[i];
    } 


    //perform deep copy
    vector<Entry*> otherEntrVec=other.entries.to_vector();
    for(int i=0;i<otherEntrVec.size();i++)
    {
        entries.insert(new Entry(*otherEntrVec[i]));
    }

    
    vector<BaseField*> otherFields = other.default_fields.getInorder();
    for(int i=0;i<otherFields.size();i++)
    {
        BaseField* cloneField = otherFields[i]->clone();
        default_fields.insert(cloneField->getName(),cloneField);

        string key=otherFields[i]->getName();
        BaseBST** bstOtherPtr = other.index_trees.get(key);
        if (bstOtherPtr && *bstOtherPtr) 
        {
            BaseBST* clonedBST = (*bstOtherPtr)->clone();
            index_trees.insert(key, clonedBST);
        }
    }
    }
    return *this;

}


Table::Table(const Table& other):Table()
{
    *this=other;
}

Table::~Table()
{
    vector<Entry*> entries_vec=entries.to_vector();
    for(int i=0;i<entries_vec.size();i++)
    {
        delete entries_vec[i];
    }
    
    vector<BaseField*> defF_v= default_fields.getInorder();
    for( int i=0;i<defF_v.size();i++)
    {
        delete defF_v[i];
    }
    vector<BaseBST*> IT_v=index_trees.getInorder();
    for(int i=0;i<IT_v.size();i++)
    {
        delete IT_v[i];
    } 
}

template <typename T>
Table Table::Filter<T>::operator==(const T& value) const
{
    Table result;

    //copy the default fields 
    vector<BaseField*> defFields = table->default_fields.getInorder();
    for (int i=0;i<defFields.size();i++) {
        
        result.default_fields.insert(defFields[i]->getName(), defFields[i]->clone());
        
    }
    

    BaseBST** bst_ptr = table->index_trees.get(field_name);
    if(bst_ptr and *bst_ptr)
    {
        BST<T, HashTable<Entry*>>* btree = dynamic_cast<BST<T, HashTable<Entry*>>*>(*bst_ptr);
    
        if(btree)
        {
            HashTable<Entry*>* ht = btree->get(value);
        
            if (ht) 
            {         
                vector<Entry*> filteredEntries = ht->to_vector();         
                for (int i=0;i<filteredEntries.size();i++)
                {
                    Entry deep_copy_entry = *filteredEntries[i];
                    result.addEntry(deep_copy_entry);
                }
            }
        }
    }


return  result;

}